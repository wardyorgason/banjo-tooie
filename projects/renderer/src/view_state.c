/*
 * view_state: the RDP state the game sets before it draws a model, for the
 * model viewer. See include/view_state.h. C99.
 */
#include "view_state.h"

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
