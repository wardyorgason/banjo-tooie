/*
 * frame_geom: frame geometry (task A3). C99.
 *
 * Triangles are drawn through bt_gfx. The decoder stores N64 matrices as
 * float[16] with N64 element M[row][col] = arr[col*4+row], and the N64 uses row
 * vectors, so a vertex's clip position is
 *
 *     clip = v_row . (MV . P)
 *
 * bt_gfx takes a column-vector model matrix, so the per-draw model matrix is
 * the transpose of (MV . P):  model[col*4+row] = sum_k MV[k][col] * P[k][row],
 * with MV[a][b] = mv[b*4+a] and P[a][b] = pj[b*4+a] in the decoder's arrays.
 * The camera/viewProj stays identity (bt_camera is not called); the backend
 * then maps NDC to the full target.
 *
 * Consecutive triangles that share a material, the model matrix and the
 * prim/env colours form one batch. A task's batches become the submeshes of
 * one mesh: bt_mesh_create takes a per-submesh material and bt_draw_mesh takes
 * the model and colours per draw, so a task needs one mesh slot rather than
 * one per batch (bt_gfx keeps only 256 meshes alive).
 *
 * A task's mesh is built and drawn at the start of the next task
 * (frame_geom_begin), and the last one in frame_geom_end, because the task's
 * decoder state and vertices are only complete at the task boundary. The
 * meshes stay alive until the backend has replayed the frame: they are
 * destroyed at the first frame_geom_begin after bt_frame_end_frame, which the
 * caller follows with bt_frame_end (the backend replays draw commands there).
 *
 * The viewport (vscale/vtrans, 1/4 pixel units) is folded into the model
 * matrix: screen = vtrans + ndc * vscale. The target conversion includes the
 * Y sign flip because N64 screen coordinates grow down while GL NDC grows up.
 * If no viewport was received, preserve the previous full-target mapping.
 *
 * Lighting is out of scope: with G_LIGHTING the vertex bytes hold a normal,
 * so the vertices are white.
 */
#include "frame_internal.h"

#include <stdlib.h>
#include <string.h>

#define G_LIGHTING    0x00020000u

#define FG_MAX_VERTS  65532    /* 16-bit indices */
#define FG_MAX_MESHES 256      /* == BT_MAX_MESH in src/gfx_sokol.c */

typedef struct {
    BtMaterial mat;
    float model[16];
    uint8_t prim[4], env[4];
    int first;                 /* first index of this batch */
    int count;                 /* indices in this batch */
} Batch;

static struct {
    FrameCtx *owner;
    int ended;                 /* frame_geom_end ran; next begin starts a frame */
    BtMesh meshes[FG_MAX_MESHES];
    int nMeshes;
    int dropped;               /* batches the backend could not take */

    Batch *batches;
    int nb, capb;

    BtVertex *verts;
    int nv, capv;

    uint16_t *idx;
    int ni, capi;

    int16_t vscale[4], vtrans[4];
    int viewportSet;
} G;

/* ------------------------------------------------------------------ helpers --- */

static void destroy_meshes(void)
{
    int i;

    for (i = 0; i < G.nMeshes; i++) {
        bt_mesh_destroy(G.meshes[i]);
    }
    G.nMeshes = 0;
}

static void reset_task(void)
{
    G.nb = 0;
    G.nv = 0;
    G.ni = 0;
}

static int reserve_verts(int add)
{
    if (G.nv + add > G.capv) {
        int cap = G.capv > 0 ? G.capv : 1024;
        BtVertex *p;

        while (cap < G.nv + add) {
            cap *= 2;
        }
        p = (BtVertex *)realloc(G.verts, (size_t)cap * sizeof(BtVertex));
        if (!p) {
            return -1;
        }
        G.verts = p;
        G.capv = cap;
    }
    return 0;
}

static int reserve_idx(int add)
{
    if (G.ni + add > G.capi) {
        int cap = G.capi > 0 ? G.capi : 1536;
        uint16_t *p;

        while (cap < G.ni + add) {
            cap *= 2;
        }
        p = (uint16_t *)realloc(G.idx, (size_t)cap * sizeof(uint16_t));
        if (!p) {
            return -1;
        }
        G.idx = p;
        G.capi = cap;
    }
    return 0;
}

static int reserve_batch(void)
{
    if (G.nb + 1 > G.capb) {
        int cap = G.capb > 0 ? G.capb : 64;
        Batch *p;

        while (cap < G.nb + 1) {
            cap *= 2;
        }
        p = (Batch *)realloc(G.batches, (size_t)cap * sizeof(Batch));
        if (!p) {
            return -1;
        }
        G.batches = p;
        G.capb = cap;
    }
    return 0;
}

/* DEC-85: F3DEX2 transforms a vertex with the modelview*projection in force
 * when G_VTX loaded it, not at triangle time, so a triangle's matrix comes from
 * its vertices' load-time index (GbiVtx.mtx). If the three vertices disagree,
 * vertex 0 wins and the case is counted in the task's stats (mixedMtxTris,
 * printed by bt_replay).
 * An out-of-range index is a decoder error: fall back to the matrix live at
 * draw time and counted (badMtxTris and the task's errors), except when no
 * G_MTX has run at all: the vertex's index 0 is then the identity, which is
 * what the live matrices hold, so that is correct, not an error.
 * model[col*4+row] = mvp[row*4+col]: the combined MV*P transposed, the
 * column-vector form bt_gfx wants; the N64 stores M[r][c] at m[c*4+r]. */
static void build_model(FrameCtx *f, int mtxIndex, float out[16])
{
    const float *mvp = f->decoder ? gbi_matrix_mvp(f->decoder, mtxIndex) : NULL;
    int c, r, k;

    if (!mvp) {
        const float *mv = f->decoder ? gbi_modelview(f->decoder) : NULL;
        const float *pj = f->decoder ? gbi_projection(f->decoder) : NULL;
        int table = f->decoder ? gbi_matrix_count(f->decoder) : 0;

        /* matrixCount == 0 means no G_MTX has run: the vertex's index 0 is the
         * identity, which is exactly what the live matrices hold, so that is
         * correct behaviour, not an error. A positive index past the table end
         * is a decoder error: use the live matrix and count it. */
        if (table > 0) {
            f->stats.badMtxTris++;
            f->stats.errors++;
        }
        if (!mv || !pj) {
            /* No live matrix either: identity, folded through the viewport
             * below like every other path. */
            memset(out, 0, 16 * sizeof(float));
            out[0] = out[5] = out[10] = out[15] = 1.0f;
        } else {
            /* Live matrix (out-of-range index only): the old combined form. */
            for (c = 0; c < 4; c++) {
                for (r = 0; r < 4; r++) {
                    float s = 0.0f;

                    for (k = 0; k < 4; k++) {
                        s += mv[k * 4 + c] * pj[r * 4 + k];
                    }
                    out[c * 4 + r] = s;
                }
            }
        }
    } else {
        /* mvp holds the combined MV*P in the decoder's element order
         * (M[r][c] = arr[c*4+r]); bt_gfx wants the transpose. */
        for (c = 0; c < 4; c++) {
            for (r = 0; r < 4; r++) {
                out[c * 4 + r] = mvp[r * 4 + c];
            }
        }
    }
    if (G.viewportSet && f->width > 0 && f->height > 0) {
        float sx = (float)G.vscale[0] / (2.0f * (float)f->width);
        float sy = (float)G.vscale[1] / (2.0f * (float)f->height);
        float tx = (float)G.vtrans[0] / (2.0f * (float)f->width) - 1.0f;
        float ty = 1.0f - (float)G.vtrans[1] / (2.0f * (float)f->height);
        float rowX[4], rowY[4];

        /* The N64 viewport's positive y maps toward the top row. */
        for (c = 0; c < 4; c++) {
            rowX[c] = sx * out[c * 4 + 0] + tx * out[c * 4 + 3];
            rowY[c] = sy * out[c * 4 + 1] + ty * out[c * 4 + 3];
        }
        for (c = 0; c < 4; c++) {
            out[c * 4 + 0] = rowX[c];
            out[c * 4 + 1] = rowY[c];
        }
    }
}

/* Build the task's mesh from the batches and draw every submesh. */
static void flush_task(void)
{
    uint16_t *first = NULL;
    BtMaterial *mats = NULL;
    BtMesh mesh;
    int i;

    if (G.nb == 0 || G.ni == 0) {
        reset_task();
        return;
    }
    first = (uint16_t *)malloc(((size_t)G.nb + 1) * sizeof(uint16_t));
    mats = (BtMaterial *)malloc((size_t)G.nb * sizeof(BtMaterial));
    if (!first || !mats) {
        free(first);
        free(mats);
        G.dropped += G.nb;
        reset_task();
        return;
    }
    for (i = 0; i < G.nb; i++) {
        first[i] = (uint16_t)G.batches[i].first;
        mats[i] = G.batches[i].mat;
    }
    first[G.nb] = (uint16_t)G.ni;

    mesh = bt_mesh_create(G.verts, G.nv, G.idx, G.ni, first, mats, G.nb);
    free(first);
    free(mats);
    if (mesh.id == 0) {
        G.dropped += G.nb;
        reset_task();
        return;
    }
    if (G.nMeshes < FG_MAX_MESHES) {
        G.meshes[G.nMeshes++] = mesh;
    } else {
        /* The backend cannot take another mesh this frame; it is destroyed
         * below to keep the handle count bounded. */
        G.dropped += G.nb;
        bt_mesh_destroy(mesh);
        reset_task();
        return;
    }
    for (i = 0; i < G.nb; i++) {
        const Batch *b = &G.batches[i];

        bt_draw_mesh(mesh, i, b->model, NULL, 0, b->prim, b->env);
    }
    reset_task();
}

static int batch_matches(const Batch *b, BtMaterial m, const float model[16],
                         const uint8_t prim[4], const uint8_t env[4])
{
    return b->mat.id == m.id &&
           memcmp(b->model, model, sizeof(b->model)) == 0 &&
           memcmp(b->prim, prim, 4) == 0 &&
           memcmp(b->env, env, 4) == 0;
}

/* ---------------------------------------------------------------------- API --- */

void frame_geom_begin(FrameCtx *f)
{
    if (G.owner != f) {
        /* A different context: the old backend may be gone, so its handles are
         * not touched. */
        G.owner = f;
        G.nMeshes = 0;
        G.dropped = 0;
        reset_task();
        G.ended = 0;
        G.viewportSet = 0;
        return;
    }
    if (G.ended) {
        /* The backend has replayed the previous frame (the caller ends the
         * frame with bt_frame_end before the next frame's first task). */
        destroy_meshes();
        G.ended = 0;
    }
    /* The previous task's geometry is complete now. Viewport state is per-DL. */
    flush_task();
    G.viewportSet = 0;
}

void frame_geom_tri(FrameCtx *f, const GbiVtx v[3], const GbiState *st, BtMaterial m,
                    const int texSize[2])
{
    float model[16];
    uint8_t prim[4], env[4];
    Batch *b;
    int i;

    (void)texSize;
    if (!f || !st) {
        return;
    }
    /* DEC-85: the triangle's matrix is the one its vertices were loaded under.
     * The three can disagree (the game moved the matrix between the loads);
     * vertex 0's matrix is used and the case counted. */
    if (v[0].mtx != v[1].mtx || v[0].mtx != v[2].mtx) {
        f->stats.mixedMtxTris++;
    }
    build_model(f, (int)v[0].mtx, model);
    memcpy(prim, st->prim, 4);
    memcpy(env, st->env, 4);

    if (G.nb == 0 || !batch_matches(&G.batches[G.nb - 1], m, model, prim, env) ||
        G.nv + 3 > FG_MAX_VERTS) {
        if (reserve_batch() != 0) {
            G.dropped++;
            return;
        }
        b = &G.batches[G.nb++];
        b->mat = m;
        memcpy(b->model, model, sizeof(model));
        memcpy(b->prim, prim, 4);
        memcpy(b->env, env, 4);
        b->first = G.ni;
        b->count = 0;
    }
    b = &G.batches[G.nb - 1];
    if (reserve_verts(3) != 0 || reserve_idx(3) != 0) {
        G.dropped++;
        return;
    }
    for (i = 0; i < 3; i++) {
        BtVertex *o = &G.verts[G.nv + i];

        memset(o, 0, sizeof(*o));
        o->pos[0] = v[i].pos[0];
        o->pos[1] = v[i].pos[1];
        o->pos[2] = v[i].pos[2];
        o->uv[0] = v[i].st[0];
        o->uv[1] = v[i].st[1];
        if (st->geometryMode & G_LIGHTING) {
            o->rgbaOrNormal[0] = 255;
            o->rgbaOrNormal[1] = 255;
            o->rgbaOrNormal[2] = 255;
        } else {
            o->rgbaOrNormal[0] = v[i].rgba[0];
            o->rgbaOrNormal[1] = v[i].rgba[1];
            o->rgbaOrNormal[2] = v[i].rgba[2];
        }
        o->rgbaOrNormal[3] = 255;
        G.idx[G.ni++] = (uint16_t)(G.nv + i);
    }
    G.nv += 3;
    b->count += 3;
}

void frame_geom_viewport(FrameCtx *f, const int16_t vscale[4], const int16_t vtrans[4])
{
    (void)f;
    if (!vscale || !vtrans) {
        return;
    }
    memcpy(G.vscale, vscale, sizeof(G.vscale));
    memcpy(G.vtrans, vtrans, sizeof(G.vtrans));
    G.viewportSet = 1;
}

void frame_geom_end(FrameCtx *f)
{
    (void)f;
    flush_task();
    G.ended = 1;
}
