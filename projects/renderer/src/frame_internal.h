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

#include "bt_frame.h"
#include "gbi_decode.h"
#include "material.h"

/* The frame's state: one decoder, the RAM image and the running stats. */
typedef struct {
    GbiDecoder *decoder;
    GbiMemory mem;
    BtFrameStats stats;
    int width, height;
    int initialised;
    BtTexCache textures;   /* material cache, owned by frame_material (A5) */
} FrameCtx;

/* frame.c owns the context. */
FrameCtx *frame_ctx(void);

/* --- frame_geom.c (A3) ---------------------------------------------------- */
void frame_geom_begin(FrameCtx *f);
void frame_geom_tri(FrameCtx *f, const GbiVtx v[3], const GbiState *st, BtMaterial m,
                    const int texSize[2]);
void frame_geom_viewport(FrameCtx *f, const int16_t vscale[4], const int16_t vtrans[4]);
void frame_geom_end(FrameCtx *f);

/* --- frame_rdp.c (A4) ----------------------------------------------------- */
void frame_rdp_fillrect(FrameCtx *f, int ulx, int uly, int lrx, int lry,
                        const GbiState *st);
void frame_rdp_texrect(FrameCtx *f, int ulx, int uly, int lrx, int lry, int tile,
                       int s, int t, int dsdx, int dtdy, int flip,
                       const GbiState *st, BtMaterial m, const int texSize[2]);
void frame_rdp_setcimg(FrameCtx *f, uint32_t addr, int fmt, int siz, int width);
void frame_rdp_setzimg(FrameCtx *f, uint32_t addr);
void frame_rdp_scissor(FrameCtx *f, int ulx, int uly, int lrx, int lry);

/* --- frame_material.c (A5) ------------------------------------------------ */
/* A5: the material for the decoder state at a draw, cached. Returns 0 (none) in A2.
 * texSize gets the tile size in texels (0,0 if untextured), for UV scaling. */
BtMaterial frame_material_get(FrameCtx *f, const GbiState *st, int texSize[2]);

#endif /* BTREND_FRAME_INTERNAL_H */
