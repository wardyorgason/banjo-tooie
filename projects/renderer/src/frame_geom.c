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
 * F3DEX2 shade/fog is resolved per vertex at draw assembly; fog uses the
 * transformed z/w and the stored MOVEWORD multiplier/offset.
 */
#include "frame_internal.h"

#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "btmesh_cache.h"
#include "btmesh_resident.h"

#define G_LIGHTING    0x00020000u
#define G_FOG         0x00010000u
#define G_TEXTURE_GEN 0x00040000u           /* GLideN64 GBI.h:83 */
#define G_TEXTURE_GEN_LINEAR 0x00080000u    /* GLideN64 GBI.h:84 */

#define FG_MAX_VERTS  65532    /* 16-bit indices */
#define FG_MAX_MESHES 256      /* == BT_MAX_MESH in src/gfx_sokol.c */
/* Phase C (C3b): the resident mesh cache. bt_gfx keeps at most 256 meshes
 * (BT_MAX_MESH), and the frame path's task meshes use some of them, so the
 * resident meshes stay small and are evicted (least recently used) only at the
 * frame boundary, where the task meshes are destroyed too. */
#define FG_RES_MAX 64

typedef struct {
    BtMaterial mat;
    float model[16];
    uint8_t prim[4], env[4];
    int frameFog;
    float fogMul, fogOff;
    uint8_t fogColor[4];
    /* DEC-125: G_SETPRIMDEPTH's z and the othermodeL ZSRCSEL bit (G_ZS_PRIM),
     * carried so the backend's depth uniform names the right fragment depth. */
    float primDepth;
    int zsrc;
    int first;                 /* first index of this batch */
    int count;                 /* indices in this batch */
    int scissorX, scissorY, scissorW, scissorH;
    int scissorRefW, scissorRefH;
    /* DEC-123: the colour image bound when this batch's triangles were decoded.
     * The batch is flushed later (frame_geom_flush before a rectangle), by which
     * time the RDP may have moved to another colour image, and the backend
     * draws whatever target is bound - so flush_task rebinds this one. GLideN64
     * attributes a draw to gDP.colorImage as it decodes (RSP.cpp /
     * GraphicsDrawer::drawScreenSpaceTriangles), never to the image current at
     * flush time. */
    uint32_t colorAddr;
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
    int scissorX, scissorY, scissorW, scissorH, scissorSet;
    int scissorRefW, scissorRefH;

    /* Phase C (C3b): resident meshes by asset id, one shared texture cache.
     * frame_geom_mesh fills it; the eviction runs in frame_geom_begin only. */
    struct {
        BtMeshResident res;
        uint32_t assetId;
        uint32_t used;         /* a serial of the last use, for LRU */
    } res[FG_RES_MAX];
    int nRes;
    uint32_t resSerial;
    BtTexCache resTex;         /* one texture cache for every resident mesh */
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
        /* DEC-123 Fix B: this fold must divide by the FRAME width, not the
         * colour image's. The backend maps NDC through a GL viewport that is
         * exactly f->width (G.viewportW = G.frameW * scale in bt_frame_begin),
         * so ndc' = sx*ndc + tx followed by the viewport lands at
         * px = vscale/8 * (ndc + 1) - GLideN64's vtrans/4 + ndc*vscale/4 for
         * vscale = 608 -> the colour image's columns 0..304 exactly. Folding by
         * the colour image's width instead would map NDC to 320 columns and
         * stretch every triangle 320/304 past the image. (The defect was only
         * in the SCISSOR reference - see frame_rdp_scissor / batch scissorRefW.) */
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

float frame_geom_fog_alpha(float z, float w, int16_t mul, int16_t off)
{
    float a;
    if (fabsf(w) < 0.000001f) return 0.0f;
    a = (z / w) * ((float)mul / 256.0f) + (float)off / 256.0f;
    if (a < 0.0f) a = 0.0f;
    if (a > 1.0f) a = 1.0f;
    return a;
}

void frame_geom_light_rgb(const GbiState *st, const GbiVtx *v, int vertexIndex,
                          const float modelview[16], uint8_t rgb[3])
{
    unsigned i, n;
    float normal[3], sum[3] = { 0.0f, 0.0f, 0.0f };
    if (!st || !v || !rgb) return;
    normal[0] = (int8_t)v->rgba[0] / 127.0f;
    normal[1] = (int8_t)v->rgba[1] / 127.0f;
    normal[2] = (int8_t)v->rgba[2] / 127.0f;
    n = st->numLights < 12u ? st->numLights : 12u;
    if (n < 12u && st->lights[n].valid) {
        const float *ambient = (vertexIndex & 1) ? st->lights[n].color2 : st->lights[n].color;
        sum[0] = ambient[0]; sum[1] = ambient[1]; sum[2] = ambient[2];
    }
    for (i = 0; i < n; i++) {
        float d;
        const float *col;
        if (!st->lights[i].valid) continue;
        {
            const float *src = st->lights[i].dir;
            float dir[3], len;
            /* GLideN64 InverseTransformVectorNormalize: transform a direction
             * by the modelview's upper-left 3x3, then normalize it. The array
             * layout is N64 column-major: element [row][col] is [col*4+row]. */
            if (modelview) {
                dir[0] = modelview[0] * src[0] + modelview[4] * src[1] + modelview[8] * src[2];
                dir[1] = modelview[1] * src[0] + modelview[5] * src[1] + modelview[9] * src[2];
                dir[2] = modelview[2] * src[0] + modelview[6] * src[1] + modelview[10] * src[2];
            } else {
                dir[0] = src[0]; dir[1] = src[1]; dir[2] = src[2];
            }
            len = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
            if (len > 0.000001f) {
                dir[0] /= len; dir[1] /= len; dir[2] /= len;
            }
            d = normal[0] * dir[0] + normal[1] * dir[1] + normal[2] * dir[2];
        }
        if (d <= 0.0f) continue;
        col = (vertexIndex & 1) ? st->lights[i].color2 : st->lights[i].color;
        sum[0] += col[0] * d; sum[1] += col[1] * d; sum[2] += col[2] * d;
    }
    for (i = 0; i < 3; i++) {
        if (sum[i] > 1.0f) sum[i] = 1.0f;
        if (sum[i] < 0.0f) sum[i] = 0.0f;
        rgb[i] = (uint8_t)(sum[i] * 255.0f + 0.5f);
    }
}

/* Build the task's mesh from the batches and draw every submesh. */
static void flush_task(void)
{
    uint16_t *first = NULL;
    BtMaterial *mats = NULL;
    BtMesh mesh;
    int i;

    bt_phase(BT_PHASE_FLUSH_TASK_BEGIN, 0);
    if (G.nb == 0 || G.ni == 0) {
        reset_task();
        bt_phase(BT_PHASE_FLUSH_TASK_END, 0);
        return;
    }
    first = (uint16_t *)malloc(((size_t)G.nb + 1) * sizeof(uint16_t));
    mats = (BtMaterial *)malloc((size_t)G.nb * sizeof(BtMaterial));
    if (!first || !mats) {
        free(first);
        free(mats);
        G.dropped += G.nb;
        reset_task();
        bt_phase(BT_PHASE_FLUSH_TASK_END, 0);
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
        bt_phase(BT_PHASE_FLUSH_TASK_END, 0);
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
        bt_phase(BT_PHASE_FLUSH_TASK_END, 0);
        return;
    }
    for (i = 0; i < G.nb; i++) {
        const Batch *b = &G.batches[i];

        /* DEC-123 (variant A2): draw this batch into the colour image its
         * triangles decoded under, not whatever image the RDP has moved on to
         * by flush time. A mid-task SETCIMG (an offscreen I8 mask buffer)
         * otherwise makes the backend queue these meshes against the wrong
         * target and the frame loses them (A1, measured: A6 matching median
         * 24.72 vs 17.35 with this routing). When no target holds that
         * address, keep the current binding (frame_rdp_bind_color returns 0). */
        frame_rdp_bind_color(G.owner, b->colorAddr);
        bt_scissor_scaled(b->scissorX, b->scissorY, b->scissorW, b->scissorH,
                          b->scissorRefW, b->scissorRefH);
        /* DEC-125: report the viewport z so the draw's gl_Position folds it in
         * the way GLideN64's fragment depth maps it (vscale[2], vtrans[2] /
         * 1024 -> s*ndc + t, glsl_CombinerProgramBuilderCommon.cpp:1146). With
         * no viewport (viewportSet clear) the identity (1,0) is passed and the
         * fold is a no-op, as the x/y fold is in build_model. */
        if (G.viewportSet) {
            bt_depth_uniform(2.0f * (float)G.vscale[2] / 1024.0f,
                             2.0f * (float)G.vtrans[2] / 1024.0f - 1.0f,
                             b->primDepth, b->zsrc);
        } else {
            bt_depth_uniform(1.0f, 0.0f, b->primDepth, b->zsrc);
        }
        bt_draw_mesh_fog(mesh, i, b->model, b->prim, b->env,
                         b->frameFog, b->fogMul, b->fogOff, b->fogColor);
    }
    /* DEC-123: the rebinds above left the last batch's colour image bound, but
     * the rectangle that triggered this flush must draw into the image the RDP
     * is on (the one setcimg selected last). Put it back. */
    frame_rdp_bind_current(G.owner);
    reset_task();
    bt_phase(BT_PHASE_FLUSH_TASK_END, 0);
}

static int batch_matches(const Batch *b, BtMaterial m, const float model[16],
                         const uint8_t prim[4], const uint8_t env[4],
                         int frameFog, float mul, float off, const uint8_t fog[4],
                         float primDepth, int zsrc,
                         int scissorX, int scissorY, int scissorW, int scissorH,
                         uint32_t colorAddr)
{
    return b->mat.id == m.id &&
           b->colorAddr == colorAddr &&
           b->scissorX == scissorX && b->scissorY == scissorY &&
           b->scissorW == scissorW && b->scissorH == scissorH &&
           memcmp(b->model, model, sizeof(b->model)) == 0 &&
           memcmp(b->prim, prim, 4) == 0 &&
           memcmp(b->env, env, 4) == 0 && b->frameFog == frameFog &&
           b->fogMul == mul && b->fogOff == off && memcmp(b->fogColor, fog, 4) == 0 &&
           b->primDepth == primDepth && b->zsrc == zsrc;
}

/* --- phase C (C3b): resident meshes at a mesh marker ---------------------- */

/* The resident cache entry for assetId, building it on a miss. NULL when the
 * cache has no mesh for the id, the cache is full, or the build failed: the
 * caller counts the miss and leaves the G_DL to decode. Building in the middle
 * of a frame only fills a free slot; the LRU eviction waits for the frame
 * boundary (frame_geom_res_evict, called from frame_geom_begin), so a mesh the
 * frame is still drawing never goes away. */
static BtMeshResident *res_get(uint32_t assetId)
{
    const BtMeshFile *file;
    BtMeshResident *slot;
    char err[256];
    int i;

    for (i = 0; i < G.nRes; i++) {
        if (G.res[i].assetId == assetId) {
            G.res[i].used = ++G.resSerial;
            return &G.res[i].res;
        }
    }
    file = btmesh_cache_get(assetId);
    if (!file) {
        return NULL;
    }
    if (G.nRes >= FG_RES_MAX) {
        return NULL;            /* full: no eviction in the middle of a frame */
    }
    slot = &G.res[G.nRes].res;
    memset(slot, 0, sizeof(*slot));
    err[0] = '\0';
    if (btmesh_resident_build(file, &G.resTex, slot, NULL, NULL, NULL,
                              err, sizeof(err)) != 0) {
        btmesh_resident_free(slot);
        return NULL;
    }
    G.res[G.nRes].assetId = assetId;
    G.res[G.nRes].used = ++G.resSerial;
    G.nRes++;
    return slot;
}

/* Phase C (C3b): the only eviction point, at the frame boundary where the task
 * meshes are destroyed too (frame_geom_begin). A full cache drops its least
 * recently used half, so the next frame has room for the meshes it draws. */
static void frame_geom_res_evict(void)
{
    int target = FG_RES_MAX / 2;
    int i;

    if (G.nRes < FG_RES_MAX) {
        return;
    }
    while (G.nRes > target) {
        int lru = 0;

        for (i = 1; i < G.nRes; i++) {
            if (G.res[i].used < G.res[lru].used) {
                lru = i;
            }
        }
        btmesh_resident_free(&G.res[lru].res);
        G.res[lru] = G.res[G.nRes - 1];
        G.nRes--;
    }
}

/* A new backend (bt_frame_init): the resident meshes' GPU handles belong to the
 * old one, so drop every entry. btmesh_resident_free is safe after bt_shutdown
 * too: bt_mesh_destroy ignores a handle when the backend is not initialised, so
 * only the heap arrays are freed. This is not the eviction path; eviction
 * happens only in frame_geom_begin. */
void frame_geom_reset(void)
{
    int i;

    for (i = 0; i < G.nRes; i++) {
        btmesh_resident_free(&G.res[i].res);
        G.res[i].assetId = 0;
        G.res[i].used = 0;
    }
    G.nRes = 0;
    G.resSerial = 0;
    memset(&G.resTex, 0, sizeof(G.resTex));
}

/* Phase C (C3b): draw the submeshes of display list dlIndex of the converted
 * mesh for assetId, with the matrix a G_VTX at this point would use. Returns 1
 * when it drew (the caller then skips the next G_DL), 0 when it did nothing.
 * The per-draw calls mirror flush_task: rebind the colour image, the scissor,
 * the DEC-125 depth uniform, then bt_draw_mesh_fog. */
int frame_geom_mesh(FrameCtx *f, uint32_t assetId, int dlIndex, const GbiState *st)
{
    static int phaseC = -1;
    BtMeshResident *res;
    const BtMeshFile *file;
    float model[16];
    int first = 0, count = 0, i;
    int frameFog;
    float fogMul, fogOff;
    uint8_t fogColor[4];

    if (phaseC < 0) {
        const char *s = getenv("BT_PHASEC");

        phaseC = (s != NULL && strcmp(s, "1") == 0);
    }
    if (!phaseC || !f || !st) {
        return 0;
    }
    file = btmesh_cache_get(assetId);
    if (!file || !btmesh_dl_range(file, dlIndex, &first, &count) || count <= 0) {
        f->stats.meshMisses++;
        return 0;
    }
    res = res_get(assetId);
    if (!res || res->mesh.id == 0) {
        f->stats.meshMisses++;
        return 0;
    }
    if (first < 0 || first + count > res->materialCount) {
        f->stats.meshMisses++;
        return 0;
    }
    frame_geom_flush();
    build_model(f, f->decoder ? gbi_current_matrix_index(f->decoder) : 0, model);
    frameFog = (st->geometryMode & G_FOG) != 0 ||
               ((st->othermodeL >> 30) & 3u) == 3u;
    fogMul = (float)st->fogMul / 256.0f;
    fogOff = (float)st->fogOff / 256.0f;
    memcpy(fogColor, st->fog, 4);
    /* The marker draws into the colour image the RDP is on, as the rectangle
     * that follows a flush does (DEC-123). */
    frame_rdp_bind_color(f, f->colorImageAddr);
    bt_scissor_scaled(G.scissorSet ? G.scissorX : 0,
                      G.scissorSet ? G.scissorY : 0,
                      G.scissorSet ? G.scissorW : f->width,
                      G.scissorSet ? G.scissorH : f->height,
                      f->colorImageWidth > 0 ? f->colorImageWidth : f->width,
                      f->height);
    if (G.viewportSet) {
        bt_depth_uniform(2.0f * (float)G.vscale[2] / 1024.0f,
                         2.0f * (float)G.vtrans[2] / 1024.0f - 1.0f,
                         st->primDepth, (st->othermodeL & 4u) != 0);
    } else {
        bt_depth_uniform(1.0f, 0.0f, st->primDepth, (st->othermodeL & 4u) != 0);
    }
    for (i = first; i < first + count; i++) {
        bt_draw_mesh_fog(res->mesh, i, model, st->prim, st->env,
                         frameFog, fogMul, fogOff, fogColor);
    }
    f->stats.meshDraws++;
    return 1;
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
    /* Phase C (C3b): the frame boundary is the only place a resident mesh is
     * evicted, here where the task meshes are destroyed too. */
    frame_geom_res_evict();
    /* The previous task's geometry is complete now. Viewport state is per-DL. */
    flush_task();
    G.viewportSet = 0;
    G.scissorSet = 0;
}

/* DEC-109: the lowest pixel row a triangle reaches, in target rows from the
 * top. The model matrix already carries the viewport fold (build_model), so
 * clip = model * v with clip.w = w; NDC y is up and the target's row 0 is the
 * top:  row = (1 - clipY/clipW) * height / 2. GLideN64 does the same via
 * renderTriangles' maxY feeding setBufferChanged (GraphicsDrawer.cpp:877,
 * FrameBuffer.cpp:668-680). A vertex behind the clip plane (w <= 0) is
 * dropped; if none survive the whole triangle is assumed to reach the bottom
 * (the conservative over-estimate), and without a viewport the backend maps
 * NDC to the full target, so the triangle may reach any row. */
static int triangle_last_row(FrameCtx *f, const float model[16],
                             const GbiVtx v[3])
{
    int i, row = -1;

    if (f->height <= 0) return 0;
    if (!G.viewportSet) return f->height - 1;
    for (i = 0; i < 3; i++) {
        float px = (float)v[i].pos[0], py = (float)v[i].pos[1];
        float pz = (float)v[i].pos[2];
        float cy = model[1] * px + model[5] * py + model[9] * pz + model[13];
        float cw = model[3] * px + model[7] * py + model[11] * pz + model[15];
        float r;

        if (cw <= 0.0f) continue;
        r = (1.0f - cy / cw) * (float)f->height * 0.5f;
        if (r < 0.0f) r = 0.0f;
        if (r > (float)f->height - 1.0f) r = (float)f->height - 1.0f;
        if ((int)r > row) row = (int)r;
    }
    if (row < 0) row = f->height - 1;
    return row;
}

/* DEC-126: BT_GEOM_GROUP=<n> draws only the triangles whose combiner/tile
 * signature matches bt_view's group n (tools/bt_view.c group_equal/fill_group),
 * so the model oracle can attribute a difference to one group. Absent, or any
 * value outside the table, draws everything. Returns 1 when the triangle is
 * *not* in the selected group and must be skipped. frame.c's cb_tri drops the
 * triangle before it is counted, so a filtered run's tris= is the group's. */
static int have_group_filter = -1;
static int group_filter = -1;

int frame_geom_skip_group(const GbiState *st)
{
    int tile, src, fb;

    if (have_group_filter < 0) {
        const char *s = getenv("BT_GEOM_GROUP");
        have_group_filter = (s != NULL);
        group_filter = have_group_filter ? atoi(s) : -1;
    }
    if (have_group_filter < 1 || group_filter < 0 || !st) {
        return 0;
    }
    if (!material_resolve_tile(st, &tile, &src, &fb)) {
        /* No usable tile: an untextured triangle, i.e. the untextured group
         * (1702 group 0, which also matches on its shade combiner below). */
        return group_filter != 0;
    }
    switch (group_filter) {
    case 0:
        /* 1702 group 0: untextured, shade combiner. */
        return (st->texOn != 0 || st->combine[0] != 0xFC62FE04u ||
                st->combine[1] != 0x3F15F9FFu);
    case 1:
        return (st->texOn != 1 || st->combine[0] != 0xFC1299FFu ||
                st->combine[1] != 0x3F15FE3Fu);
    case 2:
        return !(st->texOn == 1 && st->combine[0] == 0xFC129804u &&
                 st->combine[1] == 0x3F15FFFFu &&
                 material_texel_dim(st->tile[tile].ult, st->tile[tile].lrt) == 32);
    case 3:
        return !(st->texOn == 1 && st->combine[0] == 0xFC129804u &&
                 st->combine[1] == 0x3F15FFFFu &&
                 material_texel_dim(st->tile[tile].ult, st->tile[tile].lrt) == 16);
    default:
        return 1;
    }
}

/* DEC-126: BT_GEOM_COLOR=RRGGBB draws only triangles with at least one vertex
 * carrying that shade colour (the 1702 group-0 classes: the FFFFFF faces and
 * the yellow/orange gradient FFFF00/FF7F00/FFAA00 ones), so each colour class
 * can be rendered and counted alone. Absent or unparsable: draw everything.
 * Returns 1 = skip. */
static int have_color_filter = -1;
static uint32_t color_filter = 0;

int frame_geom_skip_color(const GbiVtx v[3])
{
    int i;

    if (have_color_filter < 0) {
        const char *s = getenv("BT_GEOM_COLOR");
        have_color_filter = (s != NULL && strlen(s) == 6);
        color_filter = have_color_filter ? (uint32_t)strtoul(s, NULL, 16) : 0;
    }
    if (have_color_filter < 1 || !v) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        uint32_t rgb = ((uint32_t)v[i].rgba[0] << 16) |
                       ((uint32_t)v[i].rgba[1] << 8) | v[i].rgba[2];
        if (rgb == color_filter) {
            return 0;
        }
    }
    return 1;
}

void frame_geom_tri(FrameCtx *f, const GbiVtx vin[3], const GbiState *st, BtMaterial m,
                    const int texSize[2])
{
    GbiVtx v[3];
    int corner[3];
    const float *vtxModelview[3];
    float model[16];
    uint8_t prim[4], env[4];
    uint8_t fogColor[4];
    int frameFog;
    float fogMul, fogOff;
    float primDepth;
    int zsrc;
    Batch *b;
    const float *lightModelview;
    int i;
    int sx, sy, sw, sh;

    if (!f || !st || !vin) {
        return;
    }
    /* DEC-129: start the triangle at its lowest vertex (x, then y, then z),
     * keeping the winding. A face drawn twice over the same three vertices in
     * another order (the front and back face of a two-sided billboard, model
     * 1819) then reaches the rasteriser with the same first vertex, so both
     * draws interpolate a bit-identical depth plane and the second one fails
     * GLideN64's GL_LESS test everywhere, as on side A. In any other order the
     * plane setup rounds differently per triangle and the back face won on
     * half the quad. corner[] keeps each vertex's original slot for the
     * per-corner ambient choice in frame_geom_light_rgb. */
    {
        int rot = gbi_tri_first_corner(vin);

        for (i = 0; i < 3; i++) {
            v[i] = vin[(i + rot) % 3];
            corner[i] = (i + rot) % 3;
        }
    }
    /* DEC-126 trace (BT_COLOR_TRACE): the colours this triangle draws with. */
    {
        static int colTrace = -1;
        if (colTrace < 0) colTrace = getenv("BT_COLOR_TRACE") != NULL;
        if (colTrace) {
            fprintf(stderr, "COLTRACE comb=%08X/%08X prim=%02X%02X%02X%02X "
                    "env=%02X%02X%02X%02X texOn=%d geomode=%08X omH=%08X omL=%08X "
                    "vpSet=%d vscale=%d,%d vtrans=%d,%d tgt=%dx%d "
                    "vtx:",
                    (unsigned)st->combine[0], (unsigned)st->combine[1],
                    st->prim[0], st->prim[1], st->prim[2], st->prim[3],
                    st->env[0], st->env[1], st->env[2], st->env[3],
                    st->texOn, (unsigned)st->geometryMode,
                    (unsigned)st->othermodeH, (unsigned)st->othermodeL,
                    G.viewportSet, G.vscale[0], G.vscale[1],
                    G.vtrans[0], G.vtrans[1], f->width, f->height);
            for (i = 0; i < 3; i++) {
                fprintf(stderr, " %02X%02X%02X%02X/%d,%d,%d", v[i].rgba[0],
                        v[i].rgba[1], v[i].rgba[2], v[i].rgba[3],
                        v[i].pos[0], v[i].pos[1], v[i].pos[2]);
            }
            fprintf(stderr, "\n");
        }
    }
    /* DEC-85: the triangle's matrix is the one its vertices were loaded under.
     * DEC-123: the three can disagree - a skinned model (the file-select hand)
     * loads each bone's vertices under that bone's matrix and joins them in
     * one triangle, and GLideN64 transforms every vertex at G_VTX with its own
     * matrix. When the matrices really differ, each vertex's clip position is
     * computed here with its own matrix and the triangle is drawn through a
     * model matrix whose columns are those clip positions, with the vertices
     * at the unit axes: model * (e_i, 1) = clip_i exactly. The case is
     * counted (mixedMtxTris). */
    build_model(f, (int)v[0].mtx, model);
    for (i = 0; i < 3; i++) {
        vtxModelview[i] = f->decoder ?
            gbi_matrix_modelview(f->decoder, (int)v[i].mtx) : NULL;
    }
    if (v[0].mtx != v[1].mtx || v[0].mtx != v[2].mtx) {
        float mi[3][16], clip[3][4];
        int same = 1, c, r;

        for (i = 0; i < 3; i++) {
            if (i == 0) memcpy(mi[0], model, sizeof(model));
            else build_model(f, (int)v[i].mtx, mi[i]);
            if (memcmp(mi[i], model, sizeof(model)) != 0) same = 0;
        }
        if (!same) {
            f->stats.mixedMtxTris++;
            for (i = 0; i < 3; i++) {
                float p[4];

                p[0] = v[i].pos[0]; p[1] = v[i].pos[1]; p[2] = v[i].pos[2];
                p[3] = 1.0f;
                for (r = 0; r < 4; r++) {
                    clip[i][r] = 0.0f;
                    for (c = 0; c < 4; c++) clip[i][r] += mi[i][c * 4 + r] * p[c];
                }
            }
            memset(model, 0, sizeof(model));
            for (i = 0; i < 3; i++) {
                for (r = 0; r < 4; r++) model[i * 4 + r] = clip[i][r];
                v[i].pos[0] = (int16_t)(i == 0);
                v[i].pos[1] = (int16_t)(i == 1);
                v[i].pos[2] = (int16_t)(i == 2);
            }
        }
    }
    frame_rdp_draw_rows(f, triangle_last_row(f, model, v));   /* DEC-109 */
    lightModelview = f->decoder ? gbi_matrix_modelview(f->decoder, (int)v[0].mtx) : NULL;
    memcpy(prim, st->prim, 4);
    memcpy(env, st->env, 4);
    frameFog = (st->geometryMode & G_FOG) != 0 ||
               ((st->othermodeL >> 30) & 3u) == 3u;
    fogMul = (float)st->fogMul / 256.0f;
    fogOff = (float)st->fogOff / 256.0f;
    memcpy(fogColor, st->fog, 4);
    /* DEC-125: G_SETPRIMDEPTH's z and the ZSRCSEL bit (G_ZS_PRIM when set,
     * othermodeL bit 2; GBI.h:273,358). */
    primDepth = st->primDepth;
    zsrc = (st->othermodeL & 4u) != 0;
    if (st->geometryMode & G_LIGHTING) f->stats.litTris++;
    if (frameFog) f->stats.fogTris++;
    sx = G.scissorSet ? G.scissorX : 0;
    sy = G.scissorSet ? G.scissorY : 0;
    sw = G.scissorSet ? G.scissorW : f->width;
    sh = G.scissorSet ? G.scissorH : f->height;

    if (G.nb == 0 || !batch_matches(&G.batches[G.nb - 1], m, model, prim, env,
                                     frameFog, fogMul, fogOff, fogColor,
                                     primDepth, zsrc,
                                     sx, sy, sw, sh, f->colorImageAddr) ||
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
        b->frameFog = frameFog;
        b->fogMul = fogMul;
        b->fogOff = fogOff;
        memcpy(b->fogColor, fogColor, 4);
        b->primDepth = primDepth;
        b->zsrc = zsrc;
        b->first = G.ni;
        b->count = 0;
        b->scissorX = sx; b->scissorY = sy;
        b->scissorW = sw; b->scissorH = sh;
        /* DEC-123 Fix B: gDP.scissor is in colour-image pixels (GLideN64's
         * updateScissor applies it to the buffer 1:1), so the reference the
         * backend scales by is the colour image's width, not the frame's -
         * scaling 304 against 320 clipped every draw at column 288. The colour
         * image has no height field (SETCIMG carries none); its rows span the
         * frame, so the height reference is the frame's. */
        b->scissorRefW = f->colorImageWidth > 0 ? f->colorImageWidth : f->width;
        b->scissorRefH = f->height;
        /* DEC-123: the colour image these triangles decode under (see Batch). */
        b->colorAddr = f->colorImageAddr;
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
        /* DEC-96: G_TEXTURE_GEN replaces the loaded st with coordinates
         * generated from the normal and the LookAt, as GLideN64 does
         * (gSP.cpp:888-916). It nests inside G_LIGHTING there, because the
         * normal only exists with lighting on. The modelview is the one the
         * vertex was loaded under, like the light transform above. */
        if ((st->geometryMode & (G_TEXTURE_GEN | G_LIGHTING)) ==
            (G_TEXTURE_GEN | G_LIGHTING)) {
            const float *mv = vtxModelview[i];

            if (!mv) mv = lightModelview;
            gbi_texgen_st(st, mv, &v[i], o->uv);
        }
        if (st->geometryMode & G_LIGHTING) {
            frame_geom_light_rgb(st, &v[i], corner[i],
                                 vtxModelview[i] ? vtxModelview[i] : lightModelview,
                                 o->rgbaOrNormal);
        } else {
            o->rgbaOrNormal[0] = v[i].rgba[0];
            o->rgbaOrNormal[1] = v[i].rgba[1];
            o->rgbaOrNormal[2] = v[i].rgba[2];
        }
        o->rgbaOrNormal[3] = v[i].rgba[3];
        G.idx[G.ni++] = (uint16_t)(G.nv + i);
    }
    G.nv += 3;
    b->count += 3;
    /* DEC-124: report a triangle whose S or T range is under one texel of a
     * larger texture. The shader maps raw S10.5 to texels as
     * uv * (texScale/65536) / 32 (src/gfx_sokol.c applyUniforms), so the span
     * in texels is (max-min)/32 * texScale/65536. The screen extent tells a
     * real stretch (a large surface showing one line) from a small triangle
     * that happens to cover a fraction of a texel. */
    {
        float sScale = st->texScaleS ? (float)st->texScaleS / 65536.0f : 1.0f;
        float tScale = st->texScaleT ? (float)st->texScaleT / 65536.0f : 1.0f;
        int16_t smin = G.verts[G.nv - 3].uv[0], smax = smin;
        int16_t tmin = G.verts[G.nv - 3].uv[1], tmax = tmin;
        int16_t stOut[6], stRaw[6];
        uint8_t normal[9];
        float xmin = 1e30f, xmax = -1e30f, ymin = 1e30f, ymax = -1e30f;
        float extent;
        BtStretchInfo info;

        memset(&info, 0, sizeof(info));
        info.kind = 0;
        info.texgen = (st->geometryMode & (G_TEXTURE_GEN | G_LIGHTING)) ==
                      (G_TEXTURE_GEN | G_LIGHTING);
        info.stOut = stOut;
        info.stRaw = stRaw;
        info.normal = normal;
        for (i = 0; i < 3; i++) {
            const BtVertex *o = &G.verts[G.nv - 3 + i];
            float px = (float)v[i].pos[0], py = (float)v[i].pos[1];
            float pz = (float)v[i].pos[2];
            float cx = model[0] * px + model[4] * py + model[8] * pz + model[12];
            float cy = model[1] * px + model[5] * py + model[9] * pz + model[13];
            float cw = model[3] * px + model[7] * py + model[11] * pz + model[15];
            float x, y;

            if (i > 0) {
                if (o->uv[0] < smin) smin = o->uv[0];
                if (o->uv[0] > smax) smax = o->uv[0];
                if (o->uv[1] < tmin) tmin = o->uv[1];
                if (o->uv[1] > tmax) tmax = o->uv[1];
            }
            stOut[i * 2] = o->uv[0];
            stOut[i * 2 + 1] = o->uv[1];
            stRaw[i * 2] = v[i].st[0];
            stRaw[i * 2 + 1] = v[i].st[1];
            normal[i * 3 + 0] = v[i].rgba[0];
            normal[i * 3 + 1] = v[i].rgba[1];
            normal[i * 3 + 2] = v[i].rgba[2];
            if (cw <= 0.000001f) {
                continue;
            }
            x = (cx / cw + 1.0f) * 0.5f * (float)f->width;
            y = (1.0f - cy / cw) * 0.5f * (float)f->height;
            if (x < xmin) xmin = x;
            if (x > xmax) xmax = x;
            if (y < ymin) ymin = y;
            if (y > ymax) ymax = y;
        }
        info.sSpan = (float)(smax - smin) * sScale / 32.0f;
        info.tSpan = (float)(tmax - tmin) * tScale / 32.0f;
        info.extent = (xmax >= xmin && ymax >= ymin) ?
                      (xmax - xmin > ymax - ymin ? xmax - xmin : ymax - ymin) : 0.0f;
        info.x0 = xmin; info.y0 = ymin; info.x1 = xmax; info.y1 = ymax;
        frame_material_stretch_draw(f, st, m, texSize, &info);
    }
}

void frame_geom_scissor(FrameCtx *f, int x, int y, int w, int h)
{
    int x1, y1;
    if (!f) return;
    x1 = x + w; y1 = y + h;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x1 > f->width) x1 = f->width;
    if (y1 > f->height) y1 = f->height;
    G.scissorX = x; G.scissorY = y;
    G.scissorW = x1 > x ? x1 - x : 0;
    G.scissorH = y1 > y ? y1 - y : 0;
    /* DEC-123 Fix B: the scissor reference is the colour image (its width,
     * whose rows span the frame), so the backend maps gDP.scissor 1:1 into
     * the colour image's target instead of scaling it against the frame. */
    G.scissorRefW = f->colorImageWidth > 0 ? f->colorImageWidth : f->width;
    G.scissorRefH = f->height;
    G.scissorSet = 1;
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
    bt_phase(BT_PHASE_GEOM_END_BEGIN, 0);
    flush_task();
    G.ended = 1;
    bt_phase(BT_PHASE_GEOM_END_END, 0);
}

/* DEC-112: flush the triangles batched so far into queued draws now, so a fill
 * that follows them in the same display list is queued after them. Called from
 * frame.c's marker branch before the fill is drawn (the draw order between
 * decode and queue then matches the original command order). */
void frame_geom_flush(void)
{
    flush_task();
}
