/*
 * uidump: the pure parsing helpers the UI texture export uses. C99.
 *
 * bt_uidump (tools/bt_uidump.c) walks the ROM's type-7 sprites and type-8
 * fonts; these are the parts a test can drive with synthetic bytes: the
 * ImageStruct header/frame-table parse, the format-flag map, and one font
 * glyph extracted from a glyph sheet. Nothing here reads a file or a ROM.
 *
 * The layouts come from the decomp and were validated against the ROM:
 *   - ImageStruct: projects/decomp/include/AssetStructs.h:5-19, accessors in
 *     src/core2/1E88E90.c. Frame table at 0x1C, 6 x s16 (12 bytes) per frame;
 *     [2] is the frame-DL index in 8-byte units, the row's s32 at +8 is the
 *     frame texture's segment-2 address.
 *   - Font sheet (unkStruct800B0D58): include/core2/1E8A640.h:6-12,
 *     accessors src/core2/1E8A640.c:8-18. unk0 @0 = glyph count (verified
 *     against all three ROM sheets: 88/51/13; it is NOT (unk8-0xC)/8, which
 *     leaves four spare bytes on every sheet), glyph table at 0xC, 8 bytes per
 *     glyph; pixels at asset + unk8 + gl->off (func_800B0D60 returns asset +
 *     unk8 as `data`, func_800B81CC:219 adds gl->off), row stride
 *     ((rowBytes+7)>>3)*8 as the draw path's GLYPH_LINE (1E91790.c:175)
 *     computes it.
 */
#ifndef BTREND_UIDUMP_H
#define BTREND_UIDUMP_H

#include <stdint.h>
#include <stddef.h>

/* Return codes: uid_* functions return UID_OK, UID_ERR_FORMAT (a flag the RDP
 * cannot hold), UID_ERR_NODL (a sprite with no display lists, the 3109-3116
 * assets) or UID_ERR_TRUNC (the asset does not hold what its header claims). */
enum { UID_OK = 0, UID_ERR_FORMAT = -1, UID_ERR_NODL = -2, UID_ERR_TRUNC = -3 };

/* Reasons a texture is not exported, in census order; index by
 * uid_reason_name(). UID_R_OK is the "it exported" slot the census prints. */
enum {
    UID_R_OK, UID_R_NO_TILE, UID_R_BAD_ADDR, UID_R_UNKNOWN_FORMAT,
    UID_R_OVER_LIMIT, UID_R_NO_TLUT, UID_R_SHORT_READ, UID_R_DECODE,
    UID_R_WRITE, UID_R_GLYPH, UID_R_REASONS
};

/* The census's label for a reason (see the tool's header comment for what
 * each one means). */
const char *uid_reason_name(int reason);

/* One type-7 sprite asset's ImageStruct header, as the offsets the decomp
 * accessors read (all little checks done at parse time). */
typedef struct {
    int32_t frames;            /* unk0: frame count */
    uint16_t flags;            /* unk2: exactly one texel-format bit */
    int16_t texBase;           /* unk12: segment-2 base for texture data */
    uint32_t vertBase;         /* unk14: segment-1 base (vertices) */
    uint32_t dlBase;           /* unk18: frame display-list base */
} UidSprite;

/* One type-8 font sheet (unkStruct800B0D58). */
typedef struct {
    int32_t glyphCount;        /* (pixelBase - 0xC) / 8, as the ROM packs it */
    uint16_t flags;            /* unk2: exactly one texel-format bit */
    uint32_t pixelBase;        /* unk8: glyph pixels (and a CI palette) start here */
} UidFont;

/* Parse a type-7 sprite asset's ImageStruct header. Returns 0, or -1 when the
 * asset is unusable (too small, no frames, no display lists, frame table past
 * the end, bases outside the asset) - the caller counts the asset as skipped. */
int uid_sprite_parse(const uint8_t *data, size_t size, UidSprite *out);

/* The display-list byte offset of frame `frame` (unk18 + row[2]*8), or -1 when
 * the frame index or the row's DL index is unusable. The caller counts frames
 * it cannot run as skipped. */
long uid_sprite_frame_dl(const uint8_t *data, size_t size, const UidSprite *s,
                         int frame);

/* One format flag (the single bit in ImageStruct.unk2 or a font's unk2) to the
 * RDP's fmt/siz pair: 0x1 -> CI4 (2,0), 0x4 -> CI8 (2,1), 0x20 -> I4 (4,0),
 * 0x40 -> I8 (4,1), 0x80 -> IA4 (3,0), 0x100 -> IA8 (3,1), 0x200 -> IA16
 * (3,2), 0x400 -> RGBA16 (0,2), 0x800 -> RGBA32 (0,3). Returns 0, or -1 for a
 * flag the RDP cannot hold - the caller counts it as unknown-format. */
int uid_flag_texel(uint16_t flag, int *fmtOut, int *sizOut);

/* Parse a type-8 font sheet header: glyph count from the table/pixel-base gap
 * (every ROM sheet packs glyphs contiguously from 0xC), the format flags and
 * the pixel base. Returns 0, or -1 when unusable (the caller counts it). */
int uid_font_parse(const uint8_t *data, size_t size, UidFont *out);

/* Extract one glyph's texels as a tight (unpadded) buffer, row-major.
 *
 * The sheet stores each glyph with its rows padded to an 8-byte boundary -
 * ((rowBytes+7)>>3)*8 bytes per row, the GLYPH_LINE stride the draw path sets
 * (1E91790.c:175; verified gapless across all three ROM sheets) - while the
 * key and the decode want the texels alone, so the padding is dropped here.
 * out must hold td_size_bytes(fmt, tw, th) bytes; *fmtOut/*sizOut/*wOut/*hOut
 * take the glyph's format (the sheet's flag) and dimensions. Returns 0, or -1
 * when the glyph, the format or the rows fall outside the asset (the caller
 * counts it). For a CI sheet, *tlutOffOut gets the asset offset of the
 * palette at the pixel base (16 entries for 0x1, else 256). */
int uid_font_glyph(const uint8_t *data, size_t size, const UidFont *f,
                   int glyph, int *fmtOut, int *sizOut, int *wOut, int *hOut,
                   uint8_t *out, size_t outSize, uint32_t *tlutOffOut,
                   int *tlutEntriesOut);

#endif /* BTREND_UIDUMP_H */