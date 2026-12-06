/*
 * frame_geom: frame geometry (task A3 stub). C99.
 *
 * A3 owns this file: projection, viewport, scissor-relative transforms,
 * lighting, fog and cull, and the triangle draw through bt_gfx. In A2 every
 * function only counts the call; frame.c calls them.
 */
#include "frame_internal.h"

void frame_geom_begin(FrameCtx *f)
{
    (void)f;
}

void frame_geom_tri(FrameCtx *f, const GbiVtx v[3], const GbiState *st, BtMaterial m,
                    const int texSize[2])
{
    (void)f;
    (void)v;
    (void)st;
    (void)m;
    (void)texSize;
}

void frame_geom_viewport(FrameCtx *f, const int16_t vscale[4], const int16_t vtrans[4])
{
    (void)f;
    (void)vscale;
    (void)vtrans;
}

void frame_geom_end(FrameCtx *f)
{
    (void)f;
}
