/*
 * frame_rdp: RDP rectangles and targets (task A4 stub). C99.
 *
 * A4 owns this file: FILLRECT, TEXRECT, scissor, and the colour and depth
 * targets by address, through bt_gfx. In A2 every function only counts the
 * call; frame.c calls them.
 */
#include "frame_internal.h"

void frame_rdp_fillrect(FrameCtx *f, int ulx, int uly, int lrx, int lry,
                        const GbiState *st)
{
    (void)f;
    (void)ulx;
    (void)uly;
    (void)lrx;
    (void)lry;
    (void)st;
}

void frame_rdp_texrect(FrameCtx *f, int ulx, int uly, int lrx, int lry, int tile,
                       int s, int t, int dsdx, int dtdy, int flip,
                       const GbiState *st, BtMaterial m, const int texSize[2])
{
    (void)f;
    (void)ulx;
    (void)uly;
    (void)lrx;
    (void)lry;
    (void)tile;
    (void)s;
    (void)t;
    (void)dsdx;
    (void)dtdy;
    (void)flip;
    (void)st;
    (void)m;
    (void)texSize;
}

void frame_rdp_setcimg(FrameCtx *f, uint32_t addr, int fmt, int siz, int width)
{
    (void)f;
    (void)addr;
    (void)fmt;
    (void)siz;
    (void)width;
}

void frame_rdp_setzimg(FrameCtx *f, uint32_t addr)
{
    (void)f;
    (void)addr;
}

void frame_rdp_scissor(FrameCtx *f, int ulx, int uly, int lrx, int lry)
{
    (void)f;
    (void)ulx;
    (void)uly;
    (void)lrx;
    (void)lry;
}
