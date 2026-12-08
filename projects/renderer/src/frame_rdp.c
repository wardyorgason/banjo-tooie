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

static int image_bpp(int siz);

static void bind_target(FrameCtx *f, uint32_t addr, int width, int siz)
{
    int i;
    if (!f || addr == 0) {
        bt_target_bind((BtTarget){ 0 });
        return;
    }
    for (i = 0; i < f->rdpTargetCount; i++) {
        if (f->rdpTargetAddrs[i] == addr) {
            f->rdpTargetBytesPerPixel[i] = image_bpp(siz);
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
        f->rdpTargetBytesPerPixel[index] = image_bpp(siz);
        f->rdpTargetDirty[index] = 0;
        /* DEC-109: GLideN64's FrameBuffer::init sets m_height to 1 for a new
         * colour buffer (FrameBuffer.cpp:163); it grows only with draws. */
        f->rdpTargetHeights[index] = 1;
        f->rdpTargetLastDraw[index] = 0;
        f->rdpTargetLastPresented[index] = 0;
        bt_target_bind(f->rdpTargets[index]);
    }
}

/* DEC-123: rebind the target that holds colour image `addr`, for flush_task,
 * which draws batches whose triangles decoded under a different colour image
 * than the one bound at flush time. Returns 1 when a target exists for addr. */
int frame_rdp_bind_color(FrameCtx *f, uint32_t addr)
{
    int i;

    if (!f || addr == 0) return 0;
    for (i = 0; i < f->rdpTargetCount; i++)
        if (f->rdpTargetAddrs[i] == addr) {
            bt_target_bind(f->rdpTargets[i]);
            return 1;
        }
    return 0;
}

/* DEC-123: rebind the target for the colour image setcimg currently selects.
 * flush_task rebinds each batch's colour image while drawing (see
 * frame_rdp_bind_color), so it must put back the image the RDP is on before
 * the rectangle that triggered the flush draws. */
void frame_rdp_bind_current(FrameCtx *f)
{
    if (!f) return;
    bind_target(f, f->colorImageAddr, f->colorImageWidth, f->colorImageSize);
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

/* DEC-125: GLideN64's depth-clear fill colour (RSP.cpp:234, 0xfffcfffc).
 * gDP.cpp:797-835 clears the depth buffer and skips the colour draw when a
 * FILL-cycle rectangle's fill word is this colour, whether the colour image is
 * the z image (gDP.cpp:33-36) or not; the same-address case is also handled
 * here when the cycle is not FILL. */
#define FRAME_DEPTH_CLEAR_COLOR 0xfffcfffcu

int frame_rdp_fill_is_depth_clear(uint32_t fillWord, int cycle)
{
    return cycle == (int)G_CYC_FILL && fillWord == FRAME_DEPTH_CLEAR_COLOR;
}

/* DEC-130: a FILL with the z image bound as the colour image is a depth
 * clear. GLideN64 draws nothing into a colour buffer for it (gDP.cpp:809-819
 * clears the depth buffer and skips drawRect) and writes the fill word into
 * RDRAM over the scissored rectangle only (FrameBufferList::fillRDRAM,
 * FrameBuffer.cpp:1710-1740). bt used to draw nothing either, but cb_fillrect
 * marked the z address's colour target dirty, so the next SETCIMG read a
 * whole 240-row target back over RDRAM: past the 228-row z buffer at
 * 0x00137840 that wiped the next display list (0x80159600), and every task
 * drawn from it lost all its triangles. 16-bit images: two pixels per word,
 * even pixel in the high half. */
int frame_rdp_fill_is_zimage(const FrameCtx *f)
{
    return f && f->depthImageAddr != 0 && f->colorImageAddr == f->depthImageAddr;
}

void frame_rdp_fill_rdram(FrameCtx *f, int ulx, int uly, int lrx, int lry,
                          uint32_t fillWord)
{
    int x, y, w, h, xx, yy, cw, bpp;
    if (!f || !f->rdramCopy) return;
    if (!frame_rdp_rect_bounds(f, ulx, uly, lrx, lry, 1, &x, &y, &w, &h))
        return;
    cw = f->colorImageWidth > 0 ? f->colorImageWidth : f->width;
    if (x + w > cw) w = cw - x;
    if (w <= 0) return;
    bpp = f->colorImageSize == 1 ? 1 : (f->colorImageSize == 3 ? 4 : 2);
    for (yy = y; yy < y + h; yy++) for (xx = x; xx < x + w; xx++) {
        uint32_t logical = f->colorImageAddr + (uint32_t)((yy * cw + xx) * bpp);
        uint32_t off = logical >= f->mem.ramBase ? logical - f->mem.ramBase : logical;
        int i;
        for (i = 0; i < bpp; i++) {
            /* byte i of the pixel within the 32-bit fill word */
            int k = (int)((off + (uint32_t)i) & 3u);
            size_t at = (size_t)off + (size_t)i;
            size_t phys = f->mem.wordSwapped ? (at ^ 3u) : at;
            if (at >= f->mem.ramSize || phys >= f->mem.ramSize) return;
            f->rdramCopy[phys] = (uint8_t)(fillWord >> (24 - 8 * k));
        }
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
    if (f->depthImageAddr != 0 &&
        (f->colorImageAddr == f->depthImageAddr ||
         frame_rdp_fill_is_depth_clear(fillWord, cycle))) {
        bt_clear((const uint8_t[4]){0,0,0,255}, 0, 1);
        if (f->colorImageAddr == f->depthImageAddr && cycle == (int)G_CYC_FILL)
            frame_rdp_fill_rdram(f, ulx, uly, lrx, lry, fillWord);
        return;
    }
    {
        int includeLast = cycle == (int)G_CYC_FILL;
        int zeroHeight = cycle != (int)G_CYC_FILL && lry == uly;

        frame_rdp_rect_bounds(f, ulx, uly, lrx, zeroHeight ? lry + 1 : lry,
                              includeLast, &x, &y, &w, &h);
    }
    /* DEC-123 Fix B: the scissor reference is the colour image's width (its
     * rows span the frame) so the backend maps gDP.scissor 1:1 into the
     * colour image's target; scaling 304 against the frame's 320 clipped
     * every draw at column 288. */
    bt_scissor_scaled(f->scissorSet ? f->scissorN64X : 0,
                      f->scissorSet ? f->scissorN64Y : 0,
                      f->scissorSet ? f->scissorN64W : f->width,
                      f->scissorSet ? f->scissorN64H : f->height,
                      f->colorImageWidth > 0 ? f->colorImageWidth : f->width,
                      f->height);
    if (w <= 0 || h <= 0) return;
    frame_rdp_draw_rows(f, y + h - 1);          /* DEC-109 */
    frame_rdp_fill_color(fillWord, f->colorImageSize, color);
    if (f->traceEnabled) {
        fprintf(stderr, "FBTRACE task=%d FILLRECT img=0x%08X rect=(%d,%d %dx%d) word=0x%08X color=%u,%u,%u,%u\n",
                f->traceTask, (unsigned)f->colorImageAddr, x, y, w, h,
                (unsigned)fillWord, color[0], color[1], color[2], color[3]);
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

/* DEC-123: the dsdx a TEXRECT samples with, from the cycle type. GLideN64
 * gDP.cpp:886-888: "if (cycleType == G_CYC_COPY) dsdx /= 4.0f" - the COPY
 * cycle puts one texel per quarter pixel (it copies texels instead of
 * interpolating them), so a rect that spans w pixels reads 4*w of them. */
int frame_rdp_texrect_dsdx(int dsdx, int cycle)
{
    return cycle == (int)G_CYC_COPY ? dsdx / 4 : dsdx;
}

/* DEC-123: the pixel corner of a TEXRECT: the 10.2 fields floored
 * (fixed_to_pixel; RDP.cpp:301-324 floors COPY's corners with >>2 and converts
 * the others with _FIXED2FLOAT(x,2), which rounds down for these values too),
 * plus COPY's inclusive lower-right edge (gDP.cpp:889-891 "lrx += 1; lry += 1",
 * applied to those already-in-pixels corners). Returns frame_rdp_rect_bounds'
 * clip against the target and the scissor. ctests call this directly. */
int frame_rdp_texrect_bounds(const FrameCtx *f, int ulx, int uly, int lrx, int lry,
                             int cycle, int *x, int *y, int *w, int *h)
{
    int px0 = fixed_to_pixel(ulx), py0 = fixed_to_pixel(uly);
    int px1 = fixed_to_pixel(lrx), py1 = fixed_to_pixel(lry);

    if (cycle == (int)G_CYC_COPY) {
        px1 += 1;
        py1 += 1;
    }
    return frame_rdp_rect_bounds(f, px0, py0, px1, py1, 0, x, y, w, h);
}

/* DEC-128: the uv arguments bt_draw_material_quad wants for a TEXRECT that
 * samples texels s0..s1, t0..t1 of a texSize texture. Its contract (see the
 * applyUniforms quad branch: vs_b = uvScale / 32 with the quad's raw uv 0..32,
 * and uvScale = (s1 - s0) * 32) is an OFFSET in normalised units but a SPAN in
 * 1/32 units: the quad shows uv0 .. uv0 + 32 * (uv1 - uv0). Passing the plain
 * normalised end made every TEXRECT sample 32 copies of its texture; on the
 * title screen the copyright line's 10x14 glyphs came out as grey stripes
 * repeating every 5 columns and 7 rows (32/10 and 32/14 copies per pixel). */
void frame_rdp_texrect_quad_uv(float s0, float t0, float s1, float t1,
                               const int texSize[2], float *u0, float *v0,
                               float *u1, float *v1)
{
    *u0 = s0 / (float)texSize[0];
    *v0 = t0 / (float)texSize[1];
    *u1 = *u0 + (s1 - s0) / (float)texSize[0] / 32.0f;
    *v1 = *v0 + (t1 - t0) / (float)texSize[1] / 32.0f;
}

void frame_rdp_texrect(FrameCtx *f, int ulx, int uly, int lrx, int lry, int tile,
                       int s, int t, int dsdx, int dtdy, int flip,
                       const GbiState *st, BtMaterial m, const int texSize[2])
{
    int x, y, w, h;
    float s0, t0, s1, t1;
    int cycle;
    (void)tile;
    if (!f || lrx <= ulx || lry <= uly || !m.id || !texSize ||
        texSize[0] <= 0 || texSize[1] <= 0) return;
    cycle = cycle_type(st);
    /* DEC-123: COPY's rectangle and its sampling rate are not the other cycle
     * types' (see the two helpers above, GLideN64 gDP.cpp:886-891). */
    dsdx = frame_rdp_texrect_dsdx(dsdx, cycle);
    frame_rdp_texrect_bounds(f, ulx, uly, lrx, lry, cycle, &x, &y, &w, &h);
    /* DEC-123 Fix B: scissor reference = the colour image (see fill_rect_draw). */
    bt_scissor_scaled(f->scissorSet ? f->scissorN64X : 0,
                      f->scissorSet ? f->scissorN64Y : 0,
                      f->scissorSet ? f->scissorN64W : f->width,
                      f->scissorSet ? f->scissorN64H : f->height,
                      f->colorImageWidth > 0 ? f->colorImageWidth : f->width,
                      f->height);
    if (w <= 0 || h <= 0) return;
    frame_rdp_draw_rows(f, y + h - 1);          /* DEC-109 */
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
    /* DEC-123 diagnostic: BT_TEXRECT_MARKER=1 replaces every TEXRECT's textured
     * quad with a solid red fill over the same screen rectangle, so a run can
     * answer "did this rectangle's geometry reach the target, and where?" without
     * reasoning about textures, combiners or UVs. Nothing else changes; the env
     * var is read per draw so a single replay can be run both ways. */
    if (getenv("BT_TEXRECT_MARKER")) {
        bt_draw_fill(x, y, w, h, (const uint8_t[]){255,0,0,255});
    } else {
        float u0, v0, u1, v1;
        const uint8_t *prim = st ? st->prim : NULL;

        /* The fog-colour flash blender: frame_material_get_texrect built the
         * rect as an alpha blend of PRIM (material_rect_fog_blend), so PRIM
         * carries the fog colour and alpha. */
        if (st && material_rect_fog_blend(st->othermodeH, st->othermodeL,
                                          NULL, NULL)) {
            prim = st->fog;
        }
        frame_rdp_texrect_quad_uv(s0, t0, s1, t1, texSize, &u0, &v0, &u1, &v1);
        /* DEC-130: a TEXRECT's combiner reads the current PRIM and ENV like a
         * triangle's (GLideN64 drawTexturedRect draws with the same combiner
         * and its gDP.primColor / gDP.envColor uniforms). Passing white drew
         * the intro story text (TEXEL0*TEXEL1, then COMBINED*PRIM) white
         * instead of gold. */
        bt_draw_material_quad_pe(m, (float)x, (float)y, (float)w, (float)h,
                                 u0, v0, u1, v1,
                                 (const uint8_t[]){255,255,255,255},
                                 prim ? prim : (const uint8_t[]){255,255,255,255},
                                 st ? st->env : (const uint8_t[]){255,255,255,255});
    }
    /* DEC-124: a rectangle whose S or T span is under one texel of a larger
     * texture shows one line of it. G_TEXTURE does not scale a TEXRECT (GLideN64
     * applies uTexScale only to triangles, glsl_CombinerProgramBuilder*), so the
     * span is the raw S10.5 range / 32. */
    {
        BtStretchInfo info;
        int16_t stOut[6];

        memset(&info, 0, sizeof(info));
        info.kind = 1;
        info.sSpan = s1 - s0;
        info.tSpan = t1 - t0;
        info.extent = (float)(w > h ? w : h);
        info.x0 = (float)x; info.y0 = (float)y;
        info.x1 = (float)(x + w); info.y1 = (float)(y + h);
        /* DEC-124: the corners as S10.5 (s0..s1 walked in texels, so *32), so
         * the window check in frame_material_stretch_draw sees this draw. */
        stOut[0] = (int16_t)(s0 * 32.0f); stOut[1] = (int16_t)(t0 * 32.0f);
        stOut[2] = (int16_t)(s1 * 32.0f); stOut[3] = (int16_t)(t0 * 32.0f);
        stOut[4] = (int16_t)(s1 * 32.0f); stOut[5] = (int16_t)(t1 * 32.0f);
        info.stOut = stOut;
        frame_material_stretch_draw(f, st, m, texSize, &info);
    }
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
    int width = 0, index = -1, sourceWidth = 0, i, height, rows;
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
    /* DEC-130: GLideN64 writes back only the rows the buffer has grown to
     * (ColorBufferToRDRAM.cpp:63/190, cutHeight(m_height)); m_height follows
     * the draws (frame_rdp_draw_rows, DEC-109). Writing the whole frame height
     * ran past the end of a 228-row image into whatever RDRAM follows it.
     * The target is read whole (bt_target_read_rgba8 wants its full size);
     * only the top `rows` rows go back to RDRAM. */
    height = f->height;
    rows = f->rdpTargetHeights[index - 1];
    if (rows > height) rows = height;
    if (width <= 0 || height <= 0 || rows <= 0) return 0;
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
    /* DEC-130: BT_NO_READBACK=1 fails every readback the way the web build
     * does (gl_readback_web.c returns -1), so bt_replay can show the page's
     * result for effects that sample a colour image the RDP drew. */
    if (getenv("BT_NO_READBACK") ||
        bt_target_read_rgba8(target, rgba, sourceWidth, height) != 0) {
        free(rgba);
        return -1;
    }
    if (f->traceEnabled) {
        fprintf(stderr, "FBTRACE task=%d READBACK addr=0x%08X target=%dx%d bytes=%zu stride=%d format=%s height=%d\n",
                f->traceTask, (unsigned)base, sourceWidth, height,
                (size_t)width * (size_t)rows * (size_t)image_bpp(f->colorImageSize),
                width, f->colorImageSize == 1 ? "I8" :
                        (f->colorImageSize == 3 ? "RGBA32" : "RGBA16"), rows);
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
    frame_rdp_write_rgba(f, base, width, rows, rgba, f->colorImageSize);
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

/* DEC-95/DEC-109: the game's two screen colour images (the buffers the VI
 * flips between); everything else (the readback copy at 0x00137840 and other
 * offscreen images) is not a screen buffer. */
static int frame_rdp_is_screen(uint32_t addr)
{
    return addr == 0x003de240u || addr == 0x003bc480u;
}

void frame_rdp_setcimg(FrameCtx *f, uint32_t addr, int fmt, int siz, int width)
{
    (void)fmt;
    if (!f) return;
    if (addr != f->colorImageAddr)
        frame_rdp_read_image(f, f->colorImageAddr);
    f->colorImageWidth = width;
    f->colorImageSize = siz;
    f->stats.lastColorImage = addr;
    if (frame_rdp_is_screen(addr))
        f->lastScreenAddr = addr;
    f->colorImageAddr = addr;
    f->colorImageDirty = 0;
    bind_target(f, addr, width, siz);
}

void frame_rdp_mark_draw(FrameCtx *f)
{
    int i;
    if (!f) return;
    f->colorImageDirty = 1;
    f->drawSerial++;
    if (frame_rdp_is_screen(f->colorImageAddr))
        f->screenDirty = 1;
    for (i = 0; i < f->rdpTargetCount; i++)
        if (f->rdpTargetAddrs[i] == f->colorImageAddr) {
            f->rdpTargetDirty[i] = 1;
            f->rdpTargetDrawn[i] = 1;
            f->rdpTargetLastDraw[i] = f->drawSerial;
        }
}

/* GLideN64 advances a colour buffer's usable end address through
 * setBufferChanged from triangles, screen-space glyphs, texrects and fills.
 * DEC-127's observed VI case (0x003BC6E0 inside the HUD image's nominal rows)
 * must nevertheless keep the buffer that was already on screen when a
 * TEXRECT/fill-only overlay target covers the VI origin. Track scene triangles
 * separately so presentation can distinguish that auxiliary overlay case. */
void frame_rdp_mark_scene_draw(FrameCtx *f)
{
    int i;
    frame_rdp_mark_draw(f);
    if (!f) return;
    for (i = 0; i < f->rdpTargetCount; i++)
        if (f->rdpTargetAddrs[i] == f->colorImageAddr) {
            f->rdpTargetLastTriangleDraw[i] = f->drawSerial;
            if (frame_rdp_is_screen(f->colorImageAddr))
                f->rdpTargetScene[i] = 1;
        }
}

/* DEC-109: a draw reached pixel row `row` (0 = top). Grow the target's
 * GLideN64-style m_height: FrameBufferList::setBufferChanged
 * (FrameBuffer.cpp:668-680) does m_height = max(m_height,
 * min(gDP.colorImage.height, VI.height)) with colorImage.height clamped to
 * the scissor's lry, and updateEndAddress (:199-203) then sizes the buffer's
 * range as start + width*height*2. */
void frame_rdp_draw_rows(FrameCtx *f, int row)
{
    int i, limit;
    if (!f || row < 0) return;
    limit = f->height > 0 ? f->height : 0;
    if (f->scissorSet && f->scissorY + f->scissorH < limit)
        limit = f->scissorY + f->scissorH;
    if (row >= limit) row = limit > 0 ? limit - 1 : 0;
    for (i = 0; i < f->rdpTargetCount; i++)
        if (f->rdpTargetAddrs[i] == f->colorImageAddr &&
            f->rdpTargetHeights[i] < row + 1)
            f->rdpTargetHeights[i] = row + 1;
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

static int frame_rdp_present_target(FrameCtx *f, int target, const char *trace)
{
    if (target < 0 || target >= f->rdpTargetCount) return 0;
    if (trace)
        fprintf(stderr, "FBTRACE PRESENT picked target=%d addr=0x%08X\n",
                target, (unsigned)f->rdpTargetAddrs[target]);
    bt_phase(BT_PHASE_TARGET_PRESENT, (uint32_t)target);
    bt_target_present(f->rdpTargets[target]);
    f->lastPresentedDrawSerial = f->drawSerial;
    f->rdpTargetLastPresented[target] = f->drawSerial;
    if (f->rdpTargetScene[target]) {
        f->lastPresentedSceneTarget = (int)f->rdpTargetAddrs[target];
        f->hasPresentedScene = 1;
    }
    return 1;
}

/* DEC-127 guess: when a VI-range match is an overlay-only screen buffer, keep
 * the prior presented scene if one exists. This interpretation is based on the
 * observed capture, not a proven GLideN64 exclusion: findBuffer accepts the
 * inclusive range (FrameBuffer.cpp:700-707), renderBuffer returns without
 * presenting only when findBuffer returns null (FrameBuffer.cpp:1499-1502), and
 * fills/texrects do advance m_height via setBufferChanged (gDP.cpp:848,944;
 * FrameBuffer.cpp:668-680). Triangle scene draws remain eligible to replace it.
 * With no earlier presented scene, preserve DEC-109's original selection.
 *
 * "Overlay-only" means no triangles since this target was itself last
 * presented. Comparing with the last present of any target (as first written)
 * misread a double-buffered scene (the intro text fade, Ward's 4h1f
 * cap_3297): task 1 draws B, the VI then shows A (drawn by task 0), task 2
 * redraws A, and the VI shows B. B's triangles predate A's present, so B
 * counted as an overlay and A (task 2's frame) was shown instead; every other
 * frame was dropped and the fade advanced in steps of two. */
static int frame_rdp_present_overlay_guess(FrameCtx *f, int target,
                                            const char *trace)
{
    int j;
    const char *enabled = getenv("BT_RDP_OVERLAY_GUESS");
    if (enabled && enabled[0] == '0') return 0;
    if (!f->hasPresentedScene || !frame_rdp_is_screen(f->rdpTargetAddrs[target]) ||
        f->rdpTargetLastTriangleDraw[target] > f->rdpTargetLastPresented[target])
        return 0;
    for (j = 0; j < f->rdpTargetCount; j++) {
        if (f->rdpTargetAddrs[j] == (uint32_t)f->lastPresentedSceneTarget &&
            f->rdpTargetDrawn[j]) {
            if (trace)
                fprintf(stderr, "FBTRACE PRESENT guessed overlay target=%d; kept scene=%d\n",
                        target, j);
            return frame_rdp_present_target(f, j, NULL);
        }
    }
    return 0;
}

void frame_rdp_present(FrameCtx *f)
{
    uint32_t addr;
    int i, width = 0;
    if (!f) return;
    bt_phase(BT_PHASE_RDP_PRESENT_BEGIN, 0);
    if (!f->viOrigin) {
        /* No VI address: show the last screen buffer the RDP drew into. */
        addr = f->lastScreenAddr;
        for (i = 0; i < f->rdpTargetCount; i++)
            if (f->rdpTargetAddrs[i] == addr) {
                bt_phase(BT_PHASE_TARGET_PRESENT, (uint32_t)i);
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
     * DEC-109: the range ends at start + width*trackedHeight*2, not the whole
     * colour image. GLideN64's m_height starts at 1 (FrameBuffer.cpp:163) and
     * grows only with draws (setBufferChanged, FrameBuffer.cpp:668-680), and
     * updateEndAddress (:199-203) derives m_endAddress from it, so a colour
     * image that was only ever bound (SETCIMG) covers one row and cannot
     * swallow the VI origin. On cap_14600 the origin 0x003BC6E0 sits one row
     * past 0x003BC480 (start + 608), a target no task ever drew into: the old
     * full-height range claimed it, no drawn target matched, and the RDRAM
     * fallback showed black where GLideN64 shows the lit scene.
     *
     * When no drawn range contains the origin, GLideN64's renderBuffer finds
     * no buffer (FrameBuffer.cpp:1499-1502), returns without touching the
     * window and the previous buffer stays on screen (side A's frames confirm:
     * each VI keeps the last presented image). So show the most recently drawn
     * screen target instead. The RDRAM decode is the last resort, only when
     * the RDP drew nothing at all (no buffer exists to keep). */
    {   /* BT_FB_TRACE: one line per target, then which one is presented. */
        const char *tr = getenv("BT_FB_TRACE");
        int best = -1;
        if (tr) {
            fprintf(stderr, "FBTRACE PRESENT vi_origin=0x%08X targets=%d\n",
                    (unsigned)f->viOrigin, f->rdpTargetCount);
            for (i = 0; i < f->rdpTargetCount; i++) {
                uint64_t bytes = (uint64_t)f->rdpTargetWidths[i] *
                                 (uint64_t)f->rdpTargetHeights[i] *
                                 (uint64_t)f->rdpTargetBytesPerPixel[i];
                fprintf(stderr, "FBTRACE PRESENT target=%d addr=0x%08X w=%d rows=%d "
                        "drawn=%d lastDraw=%d range=[0x%08X,0x%08llX) contains=%d\n",
                        i, (unsigned)f->rdpTargetAddrs[i], f->rdpTargetWidths[i],
                        f->rdpTargetHeights[i], f->rdpTargetDrawn[i],
                        f->rdpTargetLastDraw[i], (unsigned)f->rdpTargetAddrs[i],
                        (unsigned long long)(f->rdpTargetAddrs[i] + bytes),
                        f->viOrigin >= f->rdpTargetAddrs[i] &&
                        (uint64_t)f->viOrigin < (uint64_t)f->rdpTargetAddrs[i] + bytes);
            }
        }
        /* Containment, newest-created first (DEC-95, GLideN64 m_list order). */
        for (i = f->rdpTargetCount - 1; i >= 0; i--) {
            uint32_t base = f->rdpTargetAddrs[i];
            uint64_t bytes = (uint64_t)f->rdpTargetWidths[i] *
                             (uint64_t)f->rdpTargetHeights[i] *
                             (uint64_t)f->rdpTargetBytesPerPixel[i];
            if (f->rdpTargetDrawn[i] && f->viOrigin >= base &&
                (uint64_t)f->viOrigin < (uint64_t)base + bytes) {
                /* DEC-127 guessed overlay behavior: only overlay-only targets
                 * are skipped, and only after a scene has been presented. */
                if (!frame_rdp_present_overlay_guess(f, i, tr))
                    frame_rdp_present_target(f, i, tr);
                return;
            }
        }
        /* DEC-109: nothing contains it -> keep showing what was drawn last,
         * preferring a screen buffer over the readback colour image. */
        for (i = 0; i < f->rdpTargetCount; i++) {
            if (!f->rdpTargetDrawn[i]) continue;
            if (!frame_rdp_is_screen(f->rdpTargetAddrs[i])) continue;
            if (best < 0 || f->rdpTargetLastDraw[i] > f->rdpTargetLastDraw[best])
                best = i;
        }
        if (best < 0)
            for (i = 0; i < f->rdpTargetCount; i++)
                if (f->rdpTargetDrawn[i] &&
                    (best < 0 || f->rdpTargetLastDraw[i] > f->rdpTargetLastDraw[best]))
                    best = i;
        if (best >= 0) {
            if (tr)
                fprintf(stderr, "FBTRACE PRESENT kept most recent drawn target=%d "
                        "addr=0x%08X\n", best, (unsigned)f->rdpTargetAddrs[best]);
            bt_phase(BT_PHASE_TARGET_PRESENT, (uint32_t)best);
            bt_target_present(f->rdpTargets[best]);
            return;
        }
        if (tr)
            fprintf(stderr, "FBTRACE PRESENT no target was drawn: RDRAM path\n");
    }
    /* Nothing was ever drawn: there is no buffer to keep showing, so the image
     * is in RDRAM (filled by the CPU or DMA) and is shown from there the way
     * RDRAMtoColorBuffer does (BufferCopy/RDRAMtoColorBuffer.cpp:179-219,
     * FrameBuffer.cpp:904-912). */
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
    /* DEC-123 Fix B: scissor reference = the colour image, mapped 1:1. */
    bt_scissor_scaled(f->scissorN64X, f->scissorN64Y,
                      f->scissorN64W, f->scissorN64H,
                      f->colorImageWidth > 0 ? f->colorImageWidth : f->width,
                      f->height);
}
