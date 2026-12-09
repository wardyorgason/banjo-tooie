/*
 * frame_internal: the seam between src/frame.c and the three stub files that
 * later tasks own. C99, internal to src/.
 *
 *   frame_geom.c     (A3): triangles, matrices, viewport, perspective
 *                          normalisation, lights and fog.
 *   frame_rdp.c      (A4): FILLRECT, TEXRECT, scissor, and colour and depth
 *                          targets by address.
 *   frame_material.c (A5): the material cache, from GbiState to BtMaterial.
 *
 * Every function counts its calls into the task's BtFrameStats. In A2 they are
 * stubs that only count; A3-A5 fill them in without touching frame.c.
 */
#ifndef BTREND_FRAME_INTERNAL_H
#define BTREND_FRAME_INTERNAL_H

#include <stdint.h>
#include <stdio.h>

#include "bt_frame.h"
#include "gbi_decode.h"
#include "material.h"

/* The frame's state: one decoder, the RAM image and the running stats. */
typedef struct {
    GbiDecoder *decoder;
    GbiMemory mem;
    const uint8_t *sourceRdram;
    BtFrameStats stats;
    int width, height;
    int scale;                  /* DEC-100: internal resolution scale 1..3
                                 * (BtFrameDesc.scale, <= 0 clamped to 1) */
    int initialised;
    uint32_t colorImageAddr, depthImageAddr;
    int colorImageWidth, colorImageDirty, colorImageSize;
    uint32_t pendingReadAddr;
    int scissorX, scissorY, scissorW, scissorH, scissorSet;
    int scissorN64X, scissorN64Y, scissorN64W, scissorN64H;
    BtTarget rdpTargets[8];
    uint32_t rdpTargetAddrs[8];
    int rdpTargetWidths[8];
    int rdpTargetBytesPerPixel[8];
    int rdpTargetDirty[8];
    int rdpTargetDrawn[8];      /* DEC-95: drew at least once (survives readback) */
    /* DEC-109: rows written, GLideN64-style (m_height): starts at 1 when the
     * target is created and grows to the highest row a triangle, fill or
     * texrect wrote plus one. The present range is start..start+width*height*bpp
     * using each target's colour-image size, instead of the whole colour image.
     * rdpTargetLastDraw is a serial of the
     * most recent draw into the target (0 = never drawn), for the DEC-109
     * fallback: no range contains the VI origin -> show the most recently
     * drawn target, the way GLideN64 keeps showing its previous buffer. */
    int rdpTargetHeights[8];
    int rdpTargetLastDraw[8];
    int rdpTargetLastTriangleDraw[8];
    int rdpTargetScene[8];
    /* drawSerial when the target was last presented (0 = never): the DEC-127
     * overlay guess skips only a target with no new triangles since it was
     * itself last shown, not since any present. */
    int rdpTargetLastPresented[8];
    int drawSerial;
    int lastPresentedDrawSerial;
    int lastPresentedSceneTarget;
    int hasPresentedScene;
    int taskPresented;
    int screenDirty;
    int rdpTargetCount;
    uint32_t viOrigin, lastScreenAddr;   /* DEC-95: raw VI origin, not a buffer base */
    struct { uint32_t addr; uint32_t bytes; int width, fmt, siz; int written; } traceImages[32];
    int traceImageCount, traceTask, traceOp, traceEnabled;
    /* DEC-86: the last readback's raw RGBA, kept while BT_FB_TRACE is set so a
     * texture decode can be compared with the colour the readback stored. */
    uint8_t *traceReadRgba;
    int traceReadW, traceReadH;
    int traceMatPrints;
    uint8_t *rdramCopy;
    BtTexCache textures;   /* material cache, owned by frame_material (A5) */
} FrameCtx;

/* frame.c owns the context. */
FrameCtx *frame_ctx(void);

/* --- frame_geom.c (A3) ---------------------------------------------------- */
void frame_geom_begin(FrameCtx *f);
void frame_geom_tri(FrameCtx *f, const GbiVtx v[3], const GbiState *st, BtMaterial m,
                    const int texSize[2]);
void frame_geom_viewport(FrameCtx *f, const int16_t vscale[4], const int16_t vtrans[4]);
void frame_geom_scissor(FrameCtx *f, int x, int y, int w, int h);
void frame_geom_end(FrameCtx *f);
/* DEC-112: turn the triangles batched so far into queued draws immediately;
 * frame.c's marker branch calls it before a fill record so the draw order in
 * the queue matches the display list. */
void frame_geom_flush(void);
/* Phase C (C3b): draw the converted mesh's submeshes for display list dlIndex
 * with the matrix a G_VTX at this point would use. Returns 1 when it drew (the
 * caller then calls gbi_skip_next_dl), 0 when it did nothing (BT_PHASEC not
 * "1", no cached mesh, no entry for dlIndex, or a failed build; a miss is
 * counted in f->stats.meshMisses). */
int frame_geom_mesh(FrameCtx *f, uint32_t assetId, int dlIndex, const GbiState *st);
/* Phase C (C3b): drop every resident mesh (bt_frame_init, after the old
 * backend may be gone). */
void frame_geom_reset(void);
float frame_geom_fog_alpha(float z, float w, int16_t mul, int16_t off);
void frame_geom_light_rgb(const GbiState *st, const GbiVtx *v, int vertexIndex,
                          const float modelview[16], uint8_t rgb[3]);
/* DEC-126: BT_GEOM_GROUP=<n> attribution filter (see frame_geom.c). Returns 1
 * when this triangle is outside the selected group and must not be drawn. */
int frame_geom_skip_group(const GbiState *st);
/* DEC-126: BT_GEOM_COLOR=RRGGBB attribution filter: 1 when no vertex carries
 * that shade colour. */
int frame_geom_skip_color(const GbiVtx v[3]);

/* --- frame_rdp.c (A4) ----------------------------------------------------- */
void frame_rdp_fillrect(FrameCtx *f, int ulx, int uly, int lrx, int lry,
                        const GbiState *st);
/* DEC-112: the phase B fill marker's draw: the GBI rectangle (ulx..lry,
 * inclusive lower-right edge, in pixels) and the raw G_SETFILLCOLOR word. */
void frame_rdp_fill_raw(FrameCtx *f, int ulx, int uly, int lrx, int lry,
                        uint32_t fillWord);
/* DEC-95: expand a G_SETFILLCOLOR word to RGBA8 the way GLideN64
 * gDPGetFillColor does (5551 when colorImageSize < 3, RGBA8 otherwise). */
void frame_rdp_fill_color(uint32_t c, int colorImageSize, uint8_t color[4]);
void frame_rdp_texrect(FrameCtx *f, int ulx, int uly, int lrx, int lry, int tile,
                       int s, int t, int dsdx, int dtdy, int flip,
                       const GbiState *st, BtMaterial m, const int texSize[2]);
void frame_rdp_setcimg(FrameCtx *f, uint32_t addr, int fmt, int siz, int width);
/* DEC-123: rebind the target holding colour image `addr` (1 when one exists).
 * flush_task uses it to draw each batch into the colour image its triangles
 * decoded under, not whatever image is current at flush time. */
int frame_rdp_bind_color(FrameCtx *f, uint32_t addr);
/* DEC-123: rebind the colour image setcimg selected (see frame_rdp.c).
 * flush_task calls it after its per-batch rebinds so the rectangle that
 * triggered the flush draws into the image the RDP is on. */
void frame_rdp_bind_current(FrameCtx *f);
void frame_rdp_present(FrameCtx *f);
int frame_rdp_read_image(FrameCtx *f, uint32_t addr);
/* DEC-86: pack readback RGBA into the RDRAM copy as the colour image's format
 * (siz = G_IM_SIZ_*: 1 = 8b one byte/pixel R channel, 2 = RGBA16, 3 = RGBA32);
 * exactly width*height*bpp bytes, clamped at ramSize. ctests call this. */
void frame_rdp_write_rgba(FrameCtx *f, uint32_t addr, int width, int h,
                          const uint8_t *rgba, int siz);
void frame_rdp_mark_draw(FrameCtx *f);
void frame_rdp_mark_scene_draw(FrameCtx *f);
/* DEC-109: record that a draw wrote through pixel row `row` of the current
 * colour image (0 = top), growing the target's m_height-style row count. */
void frame_rdp_draw_rows(FrameCtx *f, int row);
void frame_rdp_setzimg(FrameCtx *f, uint32_t addr);
/* DEC-125: a FILL-cycle rectangle whose fill word is GLideN64's depth clear
 * colour (0xfffcfffc) clears depth instead of painting the colour target
 * (gDP.cpp:33-36, :797-835; RSP.cpp:234). Exposed for the ctest. */
int frame_rdp_fill_is_depth_clear(uint32_t fillWord, int cycle);
/* DEC-130: the colour image is the z image (a fill there is a depth clear),
 * and the RDRAM write of such a fill: the fill word over the scissored
 * rectangle (inclusive lower-right edge), as GLideN64's fillRDRAM. */
int frame_rdp_fill_is_zimage(const FrameCtx *f);
void frame_rdp_fill_rdram(FrameCtx *f, int ulx, int uly, int lrx, int lry,
                          uint32_t fillWord);
void frame_rdp_scissor(FrameCtx *f, int ulx, int uly, int lrx, int lry);
int frame_rdp_rect_bounds(const FrameCtx *f, int ulx, int uly, int lrx, int lry,
                          int includeLast, int *x, int *y, int *w, int *h);
/* DEC-123: the two rules GLideN64 applies only to a G_CYC_COPY TEXRECT
 * (gDP.cpp:886-891): a quarter sampling step (dsdx /= 4) and an inclusive
 * lower-right corner (+1 on each, after the 10.2 -> pixel floor). ctests. */
int frame_rdp_texrect_dsdx(int dsdx, int cycle);
int frame_rdp_texrect_bounds(const FrameCtx *f, int ulx, int uly, int lrx, int lry,
                             int cycle, int *x, int *y, int *w, int *h);
/* DEC-128: texel window s0..s1, t0..t1 -> bt_draw_material_quad's uv
 * arguments (normalised offset, span in 1/32 units). ctests. */
void frame_rdp_texrect_quad_uv(float s0, float t0, float s1, float t1,
                               const int texSize[2], float *u0, float *v0,
                               float *u1, float *v1);

/* --- frame_material.c (A5) ------------------------------------------------ */
/* A5: the material for the decoder state at a draw, cached. Returns 0 (none)
 * when the backend cannot create one. texSize gets the tile size in texels
 * (0,0 if untextured), for UV scaling. */
BtMaterial frame_material_get(FrameCtx *f, const GbiState *st, int texSize[2]);
/* G_TEXRECT is textured even when the RSP G_TEXTURE enable bit is clear.
 * DEC-123: *reason gets the material reason the texture resolved with (a
 * BT_TEXREASON_* name, or "no-image"/"addr"/"untextured"), and *texAddr the
 * image address found for the rect (0 when none). Both may be NULL. */
BtMaterial frame_material_get_texrect(FrameCtx *f, const GbiState *st, int tile,
                                      int texSize[2], const char **reason,
                                      uint32_t *texAddr);
/* DEC-123: add one line to the BT_TEXRECT_CENSUS census. Silent unless the
 * environment variable is set. `reason` is the material reason from
 * frame_material_get_texrect. */
void frame_material_texrect_census_add(const char *reason, const char *line);
void frame_material_texrect_census_dump(FILE *fp);

/* A5: cache bookkeeping. The table is bounded; a miss past the limit evicts
 * the least recently used entry. */
typedef struct {
    int entries;      /* live entries in the table */
    int limit;        /* the current limit (default FRAME_MAT_MAX) */
    uint32_t hits;    /* lookups that returned a cached material */
    uint32_t misses;  /* lookups that built a material */
    uint32_t created; /* BtMaterials created */
    uint32_t textured;/* created materials whose texture decoded (DEC-118) */
    uint32_t evicted; /* entries destroyed to make room */
    uint32_t overflow;/* builds that could not be stored (backend full) */
    uint32_t errors;  /* bad texture addresses / failed creates */
    uint32_t untextured; /* draws that resolved to no texture */
    uint32_t purges;  /* DEC-130: texture-cache purges (frame_material_trim) */
} BtMatCacheStats;

void frame_material_reset(FrameCtx *f);            /* drop the table (no destroys) */
void frame_material_set_limit(FrameCtx *f, int limit);
/* DEC-130: at a task start, purge the texture cache and its materials when the
 * cache holds FRAME_TEX_PURGE_MARK textures or more (flushes the queued draws
 * first). */
#define FRAME_TEX_PURGE_MARK (BT_MAT_MAX_TEXTURES / 2)
void frame_material_trim(FrameCtx *f);
void frame_material_cache_stats(const FrameCtx *f, BtMatCacheStats *out);

/* DEC-92: the opt-in (BT_MODE_CENSUS=1) per-tuple draw census. reset is
 * called from frame_material_reset; dump writes the table sorted by draws to
 * fp, and enabled says whether the environment variable turned it on. */
void frame_material_census_reset(void);
int  frame_material_census_enabled(void);
void frame_material_census_dump(FILE *fp);

/* DEC-116: the cached entry's cull mode (0 none, 1 front, 2 back), so a test
 * can see that a TEXRECT material never culls. -1 for an unknown handle. */
int frame_material_cull(BtMaterial m);

/* DEC-124: 1 when the cached material samples a decoded texture (its key had
 * G_TEXTURE on and a texture inside RDRAM), 0 otherwise. -1 for an unknown
 * handle. The stretch trace needs it: a draw that samples nothing cannot show
 * a stretched line. */
int frame_material_textured(BtMaterial m);

/* DEC-124: one draw's numbers for the stretch trace. A draw is stretched when
 * the surface it covers samples under one texel of a texture that is larger in
 * that direction (the whole surface shows one line of the image), or when the
 * texture itself is only one texel in a direction the draw spans (one row of
 * the image repeated over the surface).
 *
 *   kind    0 triangle, 1 TEXRECT
 *   texgen  1 when G_TEXTURE_GEN ran on the vertices
 *   sSpan/tSpan  the S/T range in texels after the G_TEXTURE scale
 *   extent  the surface's longest side on screen, in pixels
 *   stOut   6: the S/T the draw samples with (S10.5), post-texgen
 *   stRaw   6: the loaded S/T (S10.5), NULL for a TEXRECT
 *   normal  9: the vertex normals (rgb), NULL when lighting is off
 *
 * A span under one texel only counts as a stretch when the surface reaches
 * STRETCH_MIN_PIXELS, so a small triangle that happens to cover a fraction of a
 * texel is not reported. A draw that ran G_TEXTURE_GEN is printed as a TGEN
 * line too (LookAt vectors, normals, loaded and generated ST), because a
 * constant generated ST is the signature of a LookAt/texgen fault. The trace
 * prints the first STRETCH_MAX_PRINTS (or BT_STRETCH_MAX) hits and counts them
 * per cause; frame_material_stretch_dump writes the totals. */
#define STRETCH_MIN_PIXELS 8.0f
typedef struct {
    int kind;
    int texgen;
    float sSpan, tSpan;
    float extent;
    /* DEC-124: the draw's screen box in frame pixels, for BT_DRAW_TRACE. */
    float x0, y0, x1, y1;
    const int16_t *stOut;
    const int16_t *stRaw;
    const uint8_t *normal;
} BtStretchInfo;

void frame_material_stretch_draw(FrameCtx *f, const GbiState *st, BtMaterial m,
                                 const int texSize[2], const BtStretchInfo *info);
void frame_material_stretch_dump(FILE *fp);

#endif /* BTREND_FRAME_INTERNAL_H */
