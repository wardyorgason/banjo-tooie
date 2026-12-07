/*
 * frame_rdp: RDP rectangles and target selection. C99.
 *
 * The decoder hands the rectangle callbacks their words as the RDP stores them:
 *
 *   FILLRECT  G_FILLRECT: lrx/lry in w0[29:20]/w0[11:2], ulx/uly in
 *             w1[29:20]/w1[11:2] - plain PIXELS, 10 bits each.
 *             (bk-decomp include/2.0L/PR/gbi.h:4320-4327, gDPFillRectangle:
 *             _SHIFTL(lrx, 14, 10) with no *4. GLideN64 decodes it the same
 *             way in RDP.cpp:92-100 and passes pixels to gDPFillRectangle.)
 *   TEXRECT   G_TEXRECT: 12-bit fields holding 10.2 fixed point.
 *             (gbi.h:4485, gSPTextureRectangle: _SHIFTL(xh, 12, 12), the
 *             caller passes *4 values. GLideN64 RDP.cpp:301-324 divides by 4
 *             unless the cycle type is COPY.)
 *   SCISSOR   G_SETSCISSOR: 12-bit fields holding 10.2 fixed point.
 *             (gbi.h:4274-4284, gDPSetScissor: _SHIFTL(ulx*4.0, 12, 12).)
 *
 * DEC-95: frame_rdp_rect_bounds used to shift ALL of them by 2, which turned a
 * full-screen FILLRECT (0,0)-(303,227) into 76x57 - the whole frame was cleared
 * to a quarter size, so each frame's translucent layers piled up on the last
 * frame's pixels. It now takes pixel coordinates; the callers that carry 10.2
 * (TEXRECT, SCISSOR) convert before calling.
 */
#include "frame_internal.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

/* 10.2 fixed point to a whole pixel, rounded down (GLideN64 _FIXED2FLOAT). */
static int fixed_to_pixel(int v)
{
    return v >> 2;
}

/* ulx/uly/lrx/lry are in PIXELS. includeLast adds the lower-right edge for the
 * cycles that draw it (GLideN64 gDP.cpp:797-800: ++lrx/++lry for G_CYC_FILL). */
int frame_rdp_rect_bounds(const FrameCtx *f, int ulx, int uly, int lrx, int lry,
                           int includeLast, int *x, int *y, int *w, int *h)
{
    int x0 = ulx, y0 = uly;
    int x1 = lrx, y1 = lry;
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
    if (!f || addr == 0) {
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
        f->rdpTargetWidths[index] = w;
        f->rdpTargetDirty[index] = 0;
        bt_target_bind(f->rdpTargets[index]);
    }
}

/* DEC-95: G_SETFILLCOLOR's word is a texel in the colour image's format, not
 * four RGBA8 bytes. GLideN64 expands it in gDPGetFillColor (gDP.cpp:268-282):
 * 5551 when the image is 16-bit or narrower (siz < 3), RGBA8 otherwise.
 * Reading the bytes raw turned the title screen's black 5551 clear
 * (word 0x00010001) into RGBA (0,1,0,1) - a transparent no-op - so nothing was
 * ever cleared and each frame's translucent layers piled up on the last. */
void frame_rdp_fill_color(uint32_t c, int colorImageSize, uint8_t color[4])
{
    if (colorImageSize < 3) {
        unsigned r5 = (c >> 11) & 0x1Fu, g5 = (c >> 6) & 0x1Fu;
        unsigned b5 = (c >> 1) & 0x1Fu, a1 = c & 1u;

        color[0] = (uint8_t)((r5 << 3) | (r5 >> 2));
        color[1] = (uint8_t)((g5 << 3) | (g5 >> 2));
        color[2] = (uint8_t)((b5 << 3) | (b5 >> 2));
        color[3] = (uint8_t)(a1 ? 255 : 0);
    } else {
        color[0] = (uint8_t)clamp_byte((c >> 24) & 0xFFu);
        color[1] = (uint8_t)clamp_byte((c >> 16) & 0xFFu);
        color[2] = (uint8_t)clamp_byte((c >> 8) & 0xFFu);
        color[3] = (uint8_t)clamp_byte(c & 0xFFu);
    }
}

/* DEC-112: the draw half of frame_rdp_fillrect, split out so the phase B fill
 * marker (BT_REC_FILL, frame.c cb_command) can queue exactly the fill the GBI
 * FILLRECT queues for the same rectangle and fill word. ulx..lry are the GBI
 * FILLRECT fields in pixels (inclusive lower-right), and cycle is the GBI
 * cycle type: a FILL cycle draws the lower-right edge, so both callers pass 3
 * (G_CYC_FILL) for these rectangles, exactly as the game's fill list sets it
 * (D_8011A730: SETOTHERMODE cycle type FILL) before the original FILLRECT ran.
 * The colour word is the G_SETFILLCOLOR word the fill colour state holds. */
static void fill_rect_draw(FrameCtx *f, int ulx, int uly, int lrx, int lry,
                           int cycle, uint32_t fillWord)
{
    int x, y, w, h;
    uint8_t color[4];

    if (!f || lrx < ulx || lry < uly) return;
    if (f->depthImageAddr != 0 && f->colorImageAddr == f->depthImageAddr) {
        bt_clear((const uint8_t[4]){0,0,0,255}, 0, 1);
        return;
    }
    {
        int includeLast = cycle == (int)G_CYC_FILL;
        int zeroHeight = cycle != (int)G_CYC_FILL && lry == uly;

        frame_rdp_rect_bounds(f, ulx, uly, lrx, zeroHeight ? lry + 1 : lry,
                              includeLast, &x, &y, &w, &h);
    }
    bt_scissor_scaled(f->scissorSet ? f->scissorN64X : 0,
                      f->scissorSet ? f->scissorN64Y : 0,
                      f->scissorSet ? f->scissorN64W : f->width,
                      f->scissorSet ? f->scissorN64H : f->height,
                      f->width, f->height);
    if (w <= 0 || h <= 0) return;
    frame_rdp_fill_color(fillWord, f->colorImageSize, color);
    if (f->traceEnabled) {
        fprintf(stderr, "FBTRACE task=%d FILLRECT img=0x%08X rect=(%d,%d %dx%d) color=%u,%u,%u,%u\n",
                f->traceTask, (unsigned)f->colorImageAddr, x, y, w, h,
                color[0], color[1], color[2], color[3]);
    }
    bt_draw_fill(x, y, w, h, color);
}

void frame_rdp_fillrect(FrameCtx *f, int ulx, int uly, int lrx, int lry,
                        const GbiState *st)
{
    if (!f || !st) return;
    fill_rect_draw(f, ulx, uly, lrx, lry, cycle_type(st),
                   ((uint32_t)st->fill[0] << 24) | ((uint32_t)st->fill[1] << 16) |
                   ((uint32_t)st->fill[2] << 8) | (uint32_t)st->fill[3]);
}

/* DEC-112: the phase B fill marker: the rectangle and the raw fill word the
 * game's func_800BC474/func_800BC5B0 would have sent as SETFILLCOLOR +
 * FILLRECT. G_CYC_FILL because D_8011A730 sets the FILL cycle type before the
 * original FILLRECT ran, so the lower-right edge is drawn either way. */
void frame_rdp_fill_raw(FrameCtx *f, int ulx, int uly, int lrx, int lry,
                        uint32_t fillWord)
{
    fill_rect_draw(f, ulx, uly, lrx, lry, (int)G_CYC_FILL, fillWord);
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
    /* TEXRECT carries 10.2 (gbi.h:4485); rect_bounds wants pixels. */
    frame_rdp_rect_bounds(f, fixed_to_pixel(ulx), fixed_to_pixel(uly),
                          fixed_to_pixel(lrx), fixed_to_pixel(lry),
                          0, &x, &y, &w, &h);
    bt_scissor_scaled(f->scissorSet ? f->scissorN64X : 0,
                      f->scissorSet ? f->scissorN64Y : 0,
                      f->scissorSet ? f->scissorN64W : f->width,
                      f->scissorSet ? f->scissorN64H : f->height,
                      f->width, f->height);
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

/* Packed bytes per pixel of a colour image, from G_IM_SIZ_* (1 = 8b, 2 = 16b,
 * 3 = 32b). Anything unknown is 16-bit, the N64 default. */
static int image_bpp(int siz)
{
    return siz == 1 ? 1 : (siz == 3 ? 4 : 2);
}

/* Pack one readback pixel into the colour image's native format.
 * 8b: GLideN64's _RGBAtoR8 returns the R channel unchanged
 * (BufferCopy/ColorBufferToRDRAM.cpp:125-127), one byte per pixel.
 * 16b: RGBA16 5551, as before.
 * 32b: RGBA32, one byte per channel in R,G,B,A order. */
static int pack_pixel(int siz, const uint8_t *p, uint8_t *out)
{
    if (siz == 1) {
        out[0] = p[0];
        return 1;
    }
    if (siz == 3) {
        out[0] = p[0];
        out[1] = p[1];
        out[2] = p[2];
        out[3] = p[3];
        return 4;
    }
    {
        uint16_t v = (uint16_t)(((p[0] >> 3) << 11) | ((p[1] >> 3) << 6) |
                                ((p[2] >> 3) << 1) | (p[3] >= 128));
        out[0] = (uint8_t)(v >> 8);
        out[1] = (uint8_t)v;
        return 2;
    }
}

/* DEC-86: write a readback's RGBA pixels into the RDRAM copy as the colour
 * image's own format: exactly width*height*image_bpp(siz) bytes, stride =
 * width * image_bpp(siz). No byte is written at or past ramSize. Exposed for
 * the ctests through frame_internal.h; the readback path calls it. */
void frame_rdp_write_rgba(FrameCtx *f, uint32_t addr, int width, int h,
                          const uint8_t *rgba, int siz)
{
    int x, y, i, n;
    int bpp;
    uint8_t packed[4];

    if (!f || !f->rdramCopy || !rgba || width <= 0 || h <= 0) {
        return;
    }
    if (siz != 1 && siz != 3) {
        siz = 2;
    }
    bpp = image_bpp(siz);
    for (y = 0; y < h; y++) for (x = 0; x < width; x++) {
        const uint8_t *p = rgba + ((size_t)y * width + x) * 4u;
        uint32_t logical = addr + (uint32_t)((size_t)y * width + x) * (uint32_t)bpp;
        uint32_t off = logical >= f->mem.ramBase ? logical - f->mem.ramBase : logical;
        n = pack_pixel(siz, p, packed);
        for (i = 0; i < n; i++) {
            size_t at = (size_t)off + (size_t)i;
            size_t phys = f->mem.wordSwapped ? (at ^ 3u) : at;
            if (at >= f->mem.ramSize || phys >= f->mem.ramSize) {
                return;     /* clamp: nothing is written at or past ramSize */
            }
            f->rdramCopy[phys] = packed[i];
        }
    }
}

int frame_rdp_read_image(FrameCtx *f, uint32_t addr)
{
    int width = 0, index = -1, sourceWidth = 0, i, height;
    uint32_t base = addr;
    uint64_t imageBytes;
    size_t bytes;
    uint8_t *rgba;
    BtTarget target = { 0 };
    if (!f) return 0;
    for (i = 0; i < f->rdpTargetCount; i++) {
        uint32_t candidate = f->rdpTargetAddrs[i];
        int w = f->rdpTargetWidths[i];
        imageBytes = (uint64_t)w * (uint64_t)f->height * 2u;
        if (addr >= candidate && (uint64_t)addr < (uint64_t)candidate + imageBytes) {
            base = candidate; width = w; sourceWidth = w; index = i + 1;
            target = f->rdpTargets[i]; break;
        }
    }
    if (index < 0) return 0;
    height = f->height;
    if (width <= 0 || height <= 0) return 0;
    /* Only re-read what has been drawn into: frame_rdp_setcimg calls this on
     * every colour-image switch, and readbacks are one of the most expensive
     * things a frame can do (flush + glReadPixels + a whole RGBA16 rewrite).
     * The dirty flags record draws since the last readback: colourImageDirty is
     * every draw, screenDirty the draws that landed on the screen target, and
     * rdpTargetDirty[] the ones on each offscreen colour image. A target that
     * was never drawn into holds nothing worth reading back. */
    {
        int dirty = 0;
        for (i = 0; i < f->rdpTargetCount; i++) {
            if (f->rdpTargetAddrs[i] == base) {
                dirty = f->rdpTargetDirty[i];
                break;
            }
        }
        if (!dirty) {
            return 0;
        }
    }
    bytes = (size_t)sourceWidth * (size_t)height * 4u;
    rgba = (uint8_t *)malloc(bytes);
    if (!rgba) return -1;
    bt_frame_flush();
    if (bt_target_read_rgba8(target, rgba, sourceWidth, height) != 0) {
        free(rgba);
        return -1;
    }
    if (f->traceEnabled) {
        fprintf(stderr, "FBTRACE task=%d READBACK addr=0x%08X target=%dx%d bytes=%zu stride=%d format=%s height=%d\n",
                f->traceTask, (unsigned)base, sourceWidth, height,
                (size_t)width * (size_t)height * (size_t)image_bpp(f->colorImageSize),
                width, f->colorImageSize == 1 ? "I8" :
                        (f->colorImageSize == 3 ? "RGBA32" : "RGBA16"), height);
        free(f->traceReadRgba);
        f->traceReadRgba = malloc((size_t)sourceWidth * (size_t)height * 4u);
        if (f->traceReadRgba) {
            memcpy(f->traceReadRgba, rgba, (size_t)sourceWidth * (size_t)height * 4u);
            f->traceReadW = sourceWidth;
            f->traceReadH = height;
        }
    }
    /* The image being read is the one bound when setcimg called us, so
     * f->colorImageSize is still its G_IM_SIZ_* (setcimg updates it after). */
    frame_rdp_write_rgba(f, base, width, height, rgba, f->colorImageSize);
    free(rgba);
    f->stats.fbReads++;
    f->colorImageDirty = 0;
    for (i = 0; i < f->rdpTargetCount; i++)
        if (f->rdpTargetAddrs[i] == base) f->rdpTargetDirty[i] = 0;
    f->screenDirty = 0;
    /* DEC-86: the material table is deliberately NOT reset here. A reset
     * forgets entries without freeing their backend slots (see
     * cache_evict_one in frame_material.c), so doing it at every readback
     * filled bt_gfx's 512 material slots and every later build was rejected:
     * on cap_3900 that was 16276 rejected materials, leaving draws with no
     * material at all. Content already changed in the RDRAM copy invalidates
     * the entries that saw it through the texture byte hash in the key. */
    return 1;
}

void frame_rdp_setcimg(FrameCtx *f, uint32_t addr, int fmt, int siz, int width)
{
    (void)fmt;
    (void)siz;
    if (!f) return;
    if (addr != f->colorImageAddr)
        frame_rdp_read_image(f, f->colorImageAddr);
    f->colorImageWidth = width;
    f->colorImageSize = siz;
    f->stats.lastColorImage = addr;
    if (addr == 0x003de240u || addr == 0x003bc480u)
        f->lastScreenAddr = addr;
    f->colorImageAddr = addr;
    f->colorImageDirty = 0;
    bind_target(f, addr, width);
}

void frame_rdp_mark_draw(FrameCtx *f)
{
    int i;
    if (!f) return;
    f->colorImageDirty = 1;
    if (f->colorImageAddr == 0x003de240u || f->colorImageAddr == 0x003bc480u)
        f->screenDirty = 1;
    for (i = 0; i < f->rdpTargetCount; i++)
        if (f->rdpTargetAddrs[i] == f->colorImageAddr) {
            f->rdpTargetDirty[i] = 1;
            f->rdpTargetDrawn[i] = 1;
        }
}

/* DEC-95: read the RGBA16 colour image at addr out of the frame's RDRAM copy
 * into an RGBA8 buffer, top row first, for the present below. This is the
 * equivalent of GLideN64's RDRAMtoColorBuffer: _copyFromRDRAM converts the
 * buffer's RGBA16 pixels with RGBA16ToABGR32 (BufferCopy/RDRAMtoColorBuffer.cpp
 * :179-219), which is a plain 5551 -> 8888 expand, and FrameBuffer.cpp:904-912
 * runs it when a new frame buffer appears so the VI has something to show.
 *
 * The RDRAM copy is word-swapped in the recomp layout (GbiMemory.wordSwapped),
 * exactly as frame_rdp_write_rgba writes it: byte a of a 32-bit word sits at
 * at ^ 3. */
static int rdram_rgba16_to_rgba8(FrameCtx *f, uint32_t addr, int w, int h,
                                 uint8_t *out)
{
    int x, y;
    if (!f || !f->rdramCopy || !out || w <= 0 || h <= 0) return -1;
    for (y = 0; y < h; y++) for (x = 0; x < w; x++) {
        uint32_t logical = addr + (uint32_t)(((size_t)y * (size_t)w + (size_t)x) * 2u);
        uint32_t off = logical >= f->mem.ramBase ? logical - f->mem.ramBase : logical;
        size_t at = off, phys, phys2;
        uint16_t v;
        uint8_t *p = out + ((size_t)y * (size_t)w + (size_t)x) * 4u;
        if (at + 1u >= f->mem.ramSize) return -1;
        /* Word-swapped: logical byte a of a 32-bit word lives at a ^ 3, so the
         * two bytes of the texel are at at^3 and (at+1)^3 - not adjacent. */
        phys = f->mem.wordSwapped ? (at ^ 3u) : at;
        phys2 = f->mem.wordSwapped ? ((at + 1u) ^ 3u) : at + 1u;
        if (phys + 1u >= f->mem.ramSize || phys2 + 1u >= f->mem.ramSize) return -1;
        /* Big-endian 16-bit texel: high byte first. */
        v = (uint16_t)(((uint16_t)f->rdramCopy[phys] << 8) |
                       (uint16_t)f->rdramCopy[phys2]);
        p[0] = (uint8_t)(((v >> 11) & 0x1Fu) << 3 | ((v >> 13) & 0x7u));
        p[1] = (uint8_t)(((v >> 6) & 0x1Fu) << 3 | ((v >> 8) & 0x7u));
        p[2] = (uint8_t)(((v >> 1) & 0x1Fu) << 3 | ((v >> 3) & 0x7u));
        p[3] = (v & 1u) ? 255 : 0;
    }
    return 0;
}

void frame_rdp_present(FrameCtx *f)
{
    uint32_t addr;
    int i, width = 0;
    if (!f) return;
    if (!f->viOrigin) {
        /* No VI address: show the last screen buffer the RDP drew into. */
        addr = f->lastScreenAddr;
        for (i = 0; i < f->rdpTargetCount; i++)
            if (f->rdpTargetAddrs[i] == addr) {
                bt_target_present(f->rdpTargets[i]);
                return;
            }
        return;
    }
    /* DEC-95: the VI shows the frame buffer whose RANGE contains its origin,
     * not the buffer that starts at it. GLideN64's findBuffer
     * (FrameBuffer.cpp:700-707) walks m_list and returns the first buffer with
     * m_startAddress <= origin <= m_endAddress; m_list is newest-first
     * (emplace_front, FrameBuffer.cpp:906), so the most recently created match
     * wins. FrameBufferList::renderBuffer then draws that buffer's FBO
     * (FrameBuffer.cpp:1499 findBuffer(rdpRes.vi_origin), :1600-1645).
     *
     * On cap_4500 that is the difference: VI origin 0x003DE4A0 is inside
     * 0x003BC480's range (0x003BC480 + 304*240*2 = 0x003DFE80), which is the
     * target the RDP actually drew, while 0x003DE240 - whose RDRAM is black -
     * only matches by start address. Targets are created in first-bind order,
     * so walk them newest-first to match GLideN64's newest-first list. */
    for (i = f->rdpTargetCount - 1; i >= 0; i--) {
        uint32_t base = f->rdpTargetAddrs[i];
        uint64_t bytes = (uint64_t)f->rdpTargetWidths[i] * (uint64_t)f->height * 2u;
        if (f->rdpTargetDrawn[i] && f->viOrigin >= base &&
            (uint64_t)f->viOrigin < (uint64_t)base + bytes) {
            bt_target_present(f->rdpTargets[i]);
            return;
        }
    }
    /* Nothing the RDP drew covers the origin: the image is in RDRAM (filled
     * by the CPU or DMA), so show it from there the way RDRAMtoColorBuffer
     * does (BufferCopy/RDRAMtoColorBuffer.cpp:179-219, FrameBuffer.cpp:904-912). */
    width = f->width;
    if (width > 0 && f->height > 0) {
        size_t bytes = (size_t)width * (size_t)f->height * 4u;
        uint8_t *rgba = (uint8_t *)malloc(bytes);
        if (rgba) {
            if (rdram_rgba16_to_rgba8(f, f->viOrigin, width, f->height, rgba) == 0)
                bt_present_rgba8(rgba, width, f->height);
            free(rgba);
        }
    }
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
    /* SCISSOR carries 10.2 (gbi.h:4274-4284); rect_bounds wants pixels. */
    frame_rdp_rect_bounds(f, fixed_to_pixel(ulx), fixed_to_pixel(uly),
                          fixed_to_pixel(lrx), fixed_to_pixel(lry),
                          0, &x, &y, &w, &h);
    if (w < 0) w = 0;
    if (h < 0) h = 0;
    f->scissorX = x; f->scissorY = y;
    f->scissorW = w; f->scissorH = h;
    f->scissorN64X = ulx >> 2; f->scissorN64Y = uly >> 2;
    f->scissorN64W = (lrx - ulx) >> 2;
    f->scissorN64H = (lry - uly) >> 2;
    f->scissorSet = 1;
    bt_scissor_scaled(f->scissorN64X, f->scissorN64Y,
                      f->scissorN64W, f->scissorN64H, f->width, f->height);
}
