/*
 * uidump: the pure parsing helpers the UI texture export uses (see
 * include/uidump.h for where each layout comes from). C99, portable: no ROM,
 * no GPU, no files.
 *
 * Sprite layout (ImageStruct + its frame table), read the way the decomp's
 * accessors read them (src/core2/1E88E90.c):
 *   0x00 s16 unk0   frame count
 *   0x02 s16 unk2   format flag, exactly one bit
 *   0x12 s16 unk12  texel base: installed as segment 2 before a frame runs
 *   0x14 s32 unk14  vertex base (segment 1)
 *   0x18 s32 unk18  frame display-list base
 *   0x1C frame table, 6 x s16 (12 bytes) per frame; [2] is the DL index in
 *        8-byte units, the s32 at row+8 is the frame texture's segment-2
 *        address (func_800AF614: timg = unk12 + *(s32*)(frameInfo+4)).
 *
 * Font layout (unkStruct800B0D58, src/core2/1E8A640.c):
 *   0x00 s16 unk0, 0x02 s16 unk2 format flag, 0x08 s32 unk8 pixel base,
 *   0x0C glyph table, 8 bytes each: {u8 w, u8 yoff, u8 tw, u8 th, s32 off};
 *   pixels at unk8 + gl->off, rows padded to 8 bytes.
 */
#include "uidump.h"

#include <string.h>

#include "texdec.h"

#define UID_MAX_FRAMES 4096

static const char *const UID_REASON_NAME[UID_R_REASONS] = {
    "ok", "no-tile-size", "unresolved-segment", "unknown-format",
    "over-limit", "missing-tlut", "short-read", "decode-failed",
    "png-write-failed", "glyph-unusable"
};

const char *uid_reason_name(int reason)
{
    if (reason < 0 || reason >= UID_R_REASONS) {
        return "?";
    }
    return UID_REASON_NAME[reason];
}

static int16_t se16(const uint8_t *p)
{
    return (int16_t)((uint16_t)((uint16_t)p[0] << 8) | (uint16_t)p[1]);
}

static uint16_t be16(const uint8_t *p)
{
    return (uint16_t)(((uint16_t)p[0] << 8) | (uint16_t)p[1]);
}

static uint32_t be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

/* -------------------------------------------------------------- sprites --- */

int uid_sprite_parse(const uint8_t *data, size_t size, UidSprite *out)
{
    int32_t frames, texBase, vertBase, dlBase;

    if (data == NULL || out == NULL) {
        return UID_ERR_TRUNC;
    }
    if (size < 0x1C) {
        return UID_ERR_TRUNC;
    }
    frames = se16(data);
    if (frames < 1 || frames > UID_MAX_FRAMES) {
        return UID_ERR_TRUNC;
    }
    if (size < 0x1C + (size_t)frames * 12u) {
        return UID_ERR_TRUNC;   /* the frame table does not fit */
    }
    texBase = se16(data + 0x12);
    vertBase = (int32_t)be32(data + 0x14);
    dlBase = (int32_t)be32(data + 0x18);
    if (dlBase == 0) {
        return UID_ERR_NODL;    /* 3109-3116: no display lists to run */
    }
    if (dlBase + 8 > (int64_t)size) {
        return UID_ERR_TRUNC;
    }
    if (texBase < 0 || vertBase < 0 || (int64_t)texBase >= (int64_t)size ||
        (int64_t)vertBase >= (int64_t)size) {
        return UID_ERR_TRUNC;   /* segment bases outside the asset */
    }
    out->frames = frames;
    out->flags = be16(data + 0x02);
    out->texBase = (int16_t)texBase;
    out->vertBase = (uint32_t)vertBase;
    out->dlBase = (uint32_t)dlBase;
    return UID_OK;
}

long uid_sprite_frame_dl(const uint8_t *data, size_t size, const UidSprite *s,
                         int frame)
{
    const uint8_t *row;
    int dlIdx;
    uint64_t off;

    if (data == NULL || s == NULL || frame < 0 || frame >= s->frames) {
        return -1;
    }
    row = data + 0x1C + (size_t)frame * 12u;
    dlIdx = se16(row + 4);
    if (dlIdx < 0) {
        return -1;
    }
    off = (uint64_t)s->dlBase + (uint64_t)(uint32_t)dlIdx * 8u;
    if (off + 8u > (uint64_t)size) {
        return -1;
    }
    return (long)off;
}

/* ----------------------------------------------------------- format map --- */

int uid_flag_texel(uint16_t flag, int *fmtOut, int *sizOut)
{
    int fmt, siz;

    switch (flag) {
    case 0x001: fmt = 2; siz = 0; break;   /* CI4  (LoadMultiBlock_4b RGBA) */
    case 0x004: fmt = 2; siz = 1; break;   /* CI8  (LoadMultiBlock CI 8b)   */
    case 0x020: fmt = 4; siz = 0; break;   /* I4                          */
    case 0x040: fmt = 4; siz = 1; break;   /* I8                          */
    case 0x080: fmt = 3; siz = 0; break;   /* IA4                         */
    case 0x100: fmt = 3; siz = 1; break;   /* IA8                         */
    case 0x200: fmt = 3; siz = 2; break;   /* IA16                        */
    case 0x400: fmt = 0; siz = 2; break;   /* RGBA16                      */
    case 0x800: fmt = 0; siz = 3; break;   /* RGBA32                      */
    default: return -1;
    }
    if (fmtOut) *fmtOut = fmt;
    if (sizOut) *sizOut = siz;
    return 0;
}

/* ---------------------------------------------------------------- fonts --- */

int uid_font_parse(const uint8_t *data, size_t size, UidFont *out)
{
    uint32_t pixelBase;
    int32_t glyphCount;

    if (data == NULL || out == NULL || size < 0xC + 8u) {
        return UID_ERR_TRUNC;
    }
    /* unk0 is the glyph count (func_800AF5A0-style s16 @0), verified against
     * all three ROM sheets: 88, 51 and 13, with the 8-byte records at 0xC
     * ending before the pixel base. The count is NOT (unk8-0xC)/8 - the gap
     * holds four spare bytes on every sheet. */
    glyphCount = se16(data);
    pixelBase = be32(data + 0x08);
    if (glyphCount < 1 || glyphCount > 4096) {
        return UID_ERR_TRUNC;
    }
    if ((uint64_t)0xCu + (uint64_t)glyphCount * 8u > (uint64_t)pixelBase ||
        pixelBase > size) {
        return UID_ERR_TRUNC;   /* glyph table does not end before the pixels */
    }
    if (uid_flag_texel(be16(data + 0x02), NULL, NULL) != 0) {
        return UID_ERR_FORMAT;  /* a flag the RDP cannot hold */
    }
    out->glyphCount = glyphCount;
    out->flags = be16(data + 0x02);
    out->pixelBase = pixelBase;
    return UID_OK;
}

int uid_font_glyph(const uint8_t *data, size_t size, const UidFont *f,
                   int glyph, int *fmtOut, int *sizOut, int *wOut, int *hOut,
                   uint8_t *out, size_t outSize, uint32_t *tlutOffOut,
                   int *tlutEntriesOut)
{
    const uint8_t *gl;
    int fmt = 0, siz = 0;
    int tw, th;
    size_t bits, rowBytes, stride, need;
    uint32_t glyphOff;
    int r;

    if (data == NULL || f == NULL || out == NULL || glyph < 0 ||
        glyph >= f->glyphCount) {
        return UID_ERR_TRUNC;
    }
    if (uid_flag_texel(f->flags, &fmt, &siz) != 0) {
        return UID_ERR_FORMAT;
    }
    gl = data + 0xC + (size_t)glyph * 8u;
    tw = gl[2];
    th = gl[3];
    if (tw < 1 || th < 1) {
        return UID_ERR_TRUNC;
    }
    bits = 4u << siz;                           /* 4, 8, 16 or 32 bpp */
    rowBytes = ((size_t)tw * bits + 7u) / 8u;     /* texels alone, this row  */
    stride = ((rowBytes + 7u) >> 3) << 3;         /* rows padded to 8 (GLYPH_LINE) */
    need = stride * (size_t)th;
    /* gl->off is relative to the pixel base: the draw path computes
     * data = asset + unk8, then addr = data + gl->off (func_800B0D60 and
     * func_800B81CC:219), so the asset offset is pixelBase + off. */
    glyphOff = f->pixelBase + be32(gl + 4);
    if ((uint64_t)glyphOff + (uint64_t)need > (uint64_t)size) {
        return UID_ERR_TRUNC;
    }
    if (outSize < rowBytes * (size_t)th) {
        return UID_ERR_TRUNC;
    }
    if (fmtOut) *fmtOut = fmt;
    if (sizOut) *sizOut = siz;
    if (wOut) *wOut = tw;
    if (hOut) *hOut = th;
    if (tlutOffOut) {
        /* CI is RDP fmt 2 (siz 0 = CI4, siz 1 = CI8); `fmt` here is the RDP
         * number, not a TdFormat, so compare it against the RDP pair. */
        *tlutOffOut = (fmt == 2 && (siz == 0 || siz == 1)) ? f->pixelBase : 0;
    }
    if (tlutEntriesOut) {
        *tlutEntriesOut = (siz == 0) ? 16 : 256;
    }
    /* Drop the per-row padding: the key and the decode want the texels alone. */
    for (r = 0; r < th; r++) {
        const uint8_t *src = data + glyphOff + (size_t)r * stride;
        memcpy(out + (size_t)r * rowBytes, src, rowBytes);
    }
    return 0;
}