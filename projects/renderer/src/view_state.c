/*
 * view_state: the RDP state the game sets before it draws a model, for the
 * model viewer. See include/view_state.h. C99.
 */
#include "view_state.h"

#include <stdlib.h>
#include <string.h>

/* The default render mode, for a display list that never calls segment 3:
 * Z_CMP|Z_UPD with ALPHA_CVG_SEL, the 0x10 entry of the game's normal
 * z-buffered render-mode block (D_8011C830)
 * (DEC-118: no CVG_X_ALPHA, so GLideN64 does not discard). */
#define VS_SEED_OM_L 0x0C192078u

static void put_be32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

size_t vs_seed_dl(uint8_t *out, size_t cap)
{
    static const uint32_t words[] = {
        0xFA000000u, 0xFFFFFFFFu,   /* G_SETPRIMCOLOR (1EB5E70.c:1244) */
        0xFB000000u, 0xFFFFFFFFu,   /* G_SETENVCOLOR: env alpha 0xFF, no fade */
        0xF9000000u, 0x00000080u,   /* G_SETBLENDCOLOR: alpha threshold 0x80 */
        /* G_SETOTHERMODE_H cycle type (sft 20, len 2) = G_CYC_2CYCLE, as
         * 1EB5E70.c:1242 does: len-1 = 1, 32-sft-len = 10. */
        0xE300010Au, 0x00100000u,
        /* G_SETOTHERMODE_L, 29-bit render-mode field: len-1 = 28, sft 0 */
        0xE200001Cu, VS_SEED_OM_L,
        /* DEC-129: G_SETOTHERMODE_H texture filter (sft 12, len 2) =
         * G_TF_BILERP: len-1 = 1, 32-sft-len = 18. The game's RDP state cache
         * sets it before models draw (func_800E7A4C -> func_800E78C8,
         * 1EC0F10.c:108-150) and no model display list does, so a zero
         * othermode H meant G_TF_POINT: every texture in the viewer was
         * sampled nearest (blocky texels on models 1724 and 1768). */
        0xE3001201u, 0x00002000u,
        /* DEC-129: gSPSetGeometryMode(G_ZBUFFER). func_800DE498 emits it
         * before a model whenever D_8012CA28 != 0 (0xD9FFFFFF, 0x00000001 at
         * 800DEB28-800DEB50, func_800DE498.s), and index 1 is the normal z-buffered draw. The model
         * DLs clear and set other geometry bits (0xD9C0FFFB keeps bit 0) but
         * never this one, so without it material.c's depth rule (G_ZBUFFER
         * and Z_CMP, as GLideN64) turned the depth test off and the viewer
         * drew in DL order: back parts covered front ones (1745's torso). */
        0xD9FFFFFFu, 0x00000001u,
        0xDF000000u, 0x00000000u,   /* G_ENDDL */
    };
    size_t n = sizeof(words) / sizeof(words[0]);
    size_t i;

    if (out == NULL || cap < n * 4) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        put_be32(out + i * 4, words[i]);
    }
    return n * 4;
}

size_t vs_render_modes(const uint8_t *rom, size_t romSize,
                       uint8_t *out, size_t cap)
{
    size_t off = (size_t)(VS_RM_BLOCK - VS_ROM_BASE);

    if (rom == NULL || out == NULL || cap < VS_RM_BLOCK_SIZE ||
        romSize < off + VS_RM_BLOCK_SIZE) {
        return 0;
    }
    /* First entry: E2 00 00 1C, the 29-bit render-mode G_SETOTHERMODE_L. */
    if (rom[off] != 0xE2 || rom[off + 1] != 0x00 || rom[off + 2] != 0x00 ||
        rom[off + 3] != 0x1C) {
        return 0;
    }
    memcpy(out, rom + off, VS_RM_BLOCK_SIZE);
    return VS_RM_BLOCK_SIZE;
}

void vs_mesh_vertex(const GbiVtx *gv, int lit, BtVertex *out)
{
    memset(out, 0, sizeof(*out));
    out->pos[0] = gv->pos[0];
    out->pos[1] = gv->pos[1];
    out->pos[2] = gv->pos[2];
    out->uv[0] = gv->st[0];
    out->uv[1] = gv->st[1];
    if (lit) {
        out->rgbaOrNormal[0] = 255;
        out->rgbaOrNormal[1] = 255;
        out->rgbaOrNormal[2] = 255;
    } else {
        out->rgbaOrNormal[0] = gv->rgba[0];
        out->rgbaOrNormal[1] = gv->rgba[1];
        out->rgbaOrNormal[2] = gv->rgba[2];
    }
    /* It was forced to 255, so 1859's and 1860's light beams (shade alpha
     * 0x00 at the tips, 0x99 at the lamp; combiner alpha TEX0 * SHADE * ENV)
     * drew as solid white blades in the viewer while the frame path faded
     * them as GLideN64 does. */
    out->rgbaOrNormal[3] = gv->rgba[3];
}

int vs_draw_runs(const int *group, int n, int *runFirst, int *runGroup,
                 int cap)
{
    int i, count = 0;

    if (n < 0 || cap < 0 || (n > 0 && (!group || !runFirst || !runGroup))) {
        return -1;
    }
    for (i = 0; i < n; i++) {
        if (i > 0 && group[i] == group[i - 1]) {
            continue;
        }
        if (count >= cap) {
            return -1;
        }
        runFirst[count] = i;
        runGroup[count] = group[i];
        count++;
    }
    if (runFirst != NULL) {
        runFirst[count] = n;
    }
    return count;
}

/* A triangle's three corners, sorted, so the same face in another vertex
 * order or winding gives the same key. */
static void tri_key(const int16_t *p, int16_t key[9])
{
    int a, b, c, k;
    int o[3] = { 0, 1, 2 };

    for (a = 0; a < 3; a++) {
        for (b = a + 1; b < 3; b++) {
            int less = 0;
            for (k = 0; k < 3; k++) {
                if (p[o[b] * 3 + k] != p[o[a] * 3 + k]) {
                    less = p[o[b] * 3 + k] < p[o[a] * 3 + k];
                    break;
                }
            }
            if (less) {
                c = o[a]; o[a] = o[b]; o[b] = c;
            }
        }
    }
    for (a = 0; a < 3; a++) {
        for (k = 0; k < 3; k++) {
            key[a * 3 + k] = p[o[a] * 3 + k];
        }
    }
}

static uint32_t key_hash(const int16_t key[9])
{
    uint32_t h = 2166136261u;
    int k;

    for (k = 0; k < 9; k++) {
        h ^= (uint16_t)key[k];
        h *= 16777619u;
    }
    return h;
}

int vs_run_rule(uint32_t othermodeL, int drawnBefore)
{
    switch ((othermodeL >> 10) & 3u) {
    case 2u: return VS_RUN_BEHIND;   /* ZMODE_XLU */
    case 3u: return VS_RUN_SAME;     /* ZMODE_DEC */
    default:                         /* ZMODE_OPA, ZMODE_INTER */
        return drawnBefore ? VS_RUN_NEARER : VS_RUN_BEHIND;
    }
}

/* The first-drawn triangle with the same corners as triangle i, or -1. With
 * insert set, a miss stores i and returns -1. */
static int tri_find(const int16_t *pos, int *slot, int mask, int i,
                    int insert)
{
    int16_t key[9], other[9];
    uint32_t h;

    tri_key(pos + (size_t)i * 9, key);
    for (h = key_hash(key) & (uint32_t)mask; slot[h] != 0;
         h = (h + 1u) & (uint32_t)mask) {
        tri_key(pos + (size_t)(slot[h] - 1) * 9, other);
        if (memcmp(key, other, sizeof(key)) == 0) {
            return slot[h] - 1;
        }
    }
    if (insert) {
        slot[h] = i + 1;
    }
    return -1;
}

int vs_run_levels(const int16_t *pos, const int *runFirst, const int *rule,
                  int runCount, float *level)
{
    int n, run, i, mask = 0, size;
    int *slot = NULL;      /* triangle index + 1 of the first draw, 0 = empty */
    float *triLevel = NULL; /* the level each first-drawn triangle was drawn at */
    float top = 0.0f;      /* the nearest level so far */
    int rc = 0;

    if (runCount <= 0) {
        return 0;
    }
    n = runFirst[runCount];
    if (n > 0 && pos != NULL) {
        for (size = 64; size < n * 2; size *= 2) {
        }
        mask = size - 1;
        slot = (int *)calloc((size_t)size, sizeof(int));
        triLevel = (float *)calloc((size_t)n, sizeof(float));
        if (slot == NULL || triLevel == NULL) {
            free(slot);
            free(triLevel);
            slot = NULL;
            triLevel = NULL;
            rc = -1;
        }
    }
    for (run = 0; run < runCount; run++) {
        int allRepeat = slot != NULL && runFirst[run + 1] > runFirst[run];
        float repeatLevel = -1e30f;
        int r = rule ? rule[run] : VS_RUN_NEARER;

        /* Does every triangle repeat one drawn by an earlier run? */
        for (i = runFirst[run]; i < runFirst[run + 1] && allRepeat; i++) {
            int found = tri_find(pos, slot, mask, i, 0);
            if (found < 0 || found >= runFirst[run]) {
                allRepeat = 0;
            } else if (triLevel[found] > repeatLevel) {
                repeatLevel = triLevel[found];
            }
        }
        if (allRepeat) {
            level[run] = repeatLevel;
        } else if (run == 0) {
            level[run] = 0.0f;
        } else if (r == VS_RUN_NEARER) {
            top = (float)(int)(top + 1.0f);   /* past any half level */
            level[run] = top;
        } else if (r == VS_RUN_BEHIND) {
            level[run] = top - 0.5f;
        } else {
            level[run] = top;
        }
        /* Record this run's new triangles at its level. */
        if (slot != NULL) {
            for (i = runFirst[run]; i < runFirst[run + 1]; i++) {
                if (tri_find(pos, slot, mask, i, 1) < 0) {
                    triLevel[i] = level[run];
                }
            }
        }
    }
    free(slot);
    free(triLevel);
    return rc;
}

float vs_run_depth_bias(float level, int count)
{
    float step = VS_RUN_DEPTH_STEP;

    if (count <= 1) {
        return 0.0f;
    }
    if ((float)count * step > VS_RUN_DEPTH_MAX) {
        step = VS_RUN_DEPTH_MAX / (float)count;
    }
    return -level * step;
}

void vs_texgen_view(const GbiState *st, const float *modelMv,
                    const float view[16], const GbiVtx *v, int16_t out[2])
{
    /* The decoder keeps a matrix A (eye = A * object) as m[i*4+j] = A[i][j]
     * (gbi_decode.c: M_row[r][c] = m[c*4+r]); view is GL column-major,
     * V[i][k] = view[k*4+i]. total = V * A in the decoder's layout. */
    float total[16];
    int i, j, k;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            float s = 0.0f;
            for (k = 0; k < 4; k++) {
                float a = modelMv ? modelMv[k * 4 + j] : (k == j ? 1.0f : 0.0f);
                s += view[k * 4 + i] * a;
            }
            total[i * 4 + j] = s;
        }
    }
    gbi_texgen_st(st, total, v, out);
}
