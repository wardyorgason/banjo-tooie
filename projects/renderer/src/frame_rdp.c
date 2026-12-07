/*
 * frame_rdp: RDP rectangles and target selection. C99.
 *
 * N64 rectangle coordinates are 10.2 fixed point. bt_gfx's 2D entry points
 * use pixel coordinates, so coordinates are rounded down to whole pixels.
 */
#include "frame_internal.h"

#define G_CYCLET_TYPE_SHIFT 20
#define G_CYC_FILL 3u
#define G_CYC_COPY 2u

static int cycle_type(const GbiState *st)
{
    return st ? (int)((st->othermodeH >> G_CYCLET_TYPE_SHIFT) & 3u) : 0;
}

static int clamp_byte(unsigned v)
{
    return v > 255u ? 255 : (int)v;
}

int frame_rdp_rect_bounds(const FrameCtx *f, int ulx, int uly, int lrx, int lry,
                           int includeLast, int *x, int *y, int *w, int *h)
{
    int x0 = ulx >> 2, y0 = uly >> 2;
    int x1 = lrx >> 2, y1 = lry >> 2;
    if (includeLast) {
        x1++;
        y1++;
    }
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (f && x1 > f->width) x1 = f->width;
    if (f && y1 > f->height) y1 = f->height;
    if (f && f->scissorSet) {
        int sx1 = f->scissorX + f->scissorW;
        int sy1 = f->scissorY + f->scissorH;
        if (x0 < f->scissorX) x0 = f->scissorX;
        if (y0 < f->scissorY) y0 = f->scissorY;
        if (x1 > sx1) x1 = sx1;
        if (y1 > sy1) y1 = sy1;
    }
    *x = x0;
    *y = y0;
    *w = x1 - x0;
    *h = y1 - y0;
    return *w > 0 && *h > 0;
}

static void bind_target(FrameCtx *f, uint32_t addr, int width)
{
    int i;
    if (!f || addr == 0 || addr == 0x003de240u || addr == 0x003bc480u) {
        bt_target_bind((BtTarget){ 0 });
        return;
    }
    for (i = 0; i < f->rdpTargetCount; i++) {
        if (f->rdpTargetAddrs[i] == addr) {
            bt_target_bind(f->rdpTargets[i]);
            return;
        }
    }
    if (f->rdpTargetCount < (int)(sizeof(f->rdpTargets) / sizeof(f->rdpTargets[0]))) {
        int index = f->rdpTargetCount++;
        int w = width > 0 ? width : (f->width > 0 ? f->width : 1);
        int h = f->height > 0 ? f->height : 1;
        f->rdpTargets[index] = bt_target_create(w, h, 1);
        f->rdpTargetAddrs[index] = addr;
        bt_target_bind(f->rdpTargets[index]);
    }
}

void frame_rdp_fillrect(FrameCtx *f, int ulx, int uly, int lrx, int lry,
                        const GbiState *st)
{
    int x, y, w, h;
    uint8_t color[4];
    if (!f || !st || lrx < ulx || lry < uly) return;
    if (f->depthImageAddr != 0 && f->colorImageAddr == f->depthImageAddr) {
        bt_clear((const uint8_t[4]){0,0,0,255}, 0, 1);
        return;
    }
    frame_rdp_rect_bounds(f, ulx, uly, lrx, lry,
                          cycle_type(st) == (int)G_CYC_FILL ||
                          cycle_type(st) == (int)G_CYC_COPY,
                          &x, &y, &w, &h);
    if (w <= 0 || h <= 0) return;
    color[0] = (uint8_t)clamp_byte(st->fill[0]);
    color[1] = (uint8_t)clamp_byte(st->fill[1]);
    color[2] = (uint8_t)clamp_byte(st->fill[2]);
    color[3] = (uint8_t)clamp_byte(st->fill[3]);
    bt_draw_fill(x, y, w, h, color);
}

void frame_rdp_texrect(FrameCtx *f, int ulx, int uly, int lrx, int lry, int tile,
                       int s, int t, int dsdx, int dtdy, int flip,
                       const GbiState *st, BtMaterial m, const int texSize[2])
{
    int x, y, w, h;
    float s0, t0, s1, t1;
    (void)tile;
    (void)st;
    if (!f || lrx <= ulx || lry <= uly || !m.id || !texSize ||
        texSize[0] <= 0 || texSize[1] <= 0) return;
    frame_rdp_rect_bounds(f, ulx, uly, lrx, lry, 0, &x, &y, &w, &h);
    if (w <= 0 || h <= 0) return;
    /* S/T are S10.5, derivatives are S5.10 per screen pixel. */
    s0 = (float)s / 32.0f;
    t0 = (float)t / 32.0f;
    s1 = s0 + (float)dsdx * (float)w / 1024.0f;
    t1 = t0 + (float)dtdy * (float)h / 1024.0f;
    if (flip) {
        float tmp;
        tmp = s1; s1 = s0; s0 = tmp;
        tmp = t1; t1 = t0; t0 = tmp;
    }
    bt_draw_material_quad(m, (float)x, (float)y, (float)w, (float)h,
                          s0 / (float)texSize[0],
                          t0 / (float)texSize[1],
                          s1 / (float)texSize[0],
                          t1 / (float)texSize[1],
                          (const uint8_t[]){255,255,255,255});
}

void frame_rdp_setcimg(FrameCtx *f, uint32_t addr, int fmt, int siz, int width)
{
    (void)fmt;
    (void)siz;
    if (!f) return;
    f->stats.lastColorImage = addr;
    if (addr == f->depthImageAddr && addr != 0) {
        f->colorImageAddr = addr;
        bt_target_bind((BtTarget){ 0 });
        return;
    }
    f->colorImageAddr = addr;
    bind_target(f, addr, width);
}

void frame_rdp_setzimg(FrameCtx *f, uint32_t addr)
{
    if (f) f->depthImageAddr = addr;
}

void frame_rdp_scissor(FrameCtx *f, int ulx, int uly, int lrx, int lry)
{
    int x, y, w, h;
    if (!f) return;
    f->scissorSet = 0;
    frame_rdp_rect_bounds(f, ulx, uly, lrx, lry, 0, &x, &y, &w, &h);
    if (w < 0) w = 0;
    if (h < 0) h = 0;
    f->scissorX = x; f->scissorY = y;
    f->scissorW = w; f->scissorH = h;
    f->scissorSet = 1;
    bt_scissor(x, y, w, h);
}
