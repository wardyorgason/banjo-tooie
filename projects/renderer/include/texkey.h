/*
 * texkey: the stable key a texture replacement is looked up by. C99.
 *
 * The key is a hash of what the asset stores: the raw texel bytes as they are
 * loaded into TMEM, then the raw TLUT bytes for CI (nothing for the other
 * formats). It never sees the decode, the GPU, an address or a cache, so
 * bt_texdump can compute it from the ROM and the renderer can compute the same
 * value at load time and swap in a replacement.
 *
 * Defined in src/texkey.c (FNV-1a 64 over a length-prefixed stream).
 * Format, size, width and height are part of the key: two textures with the
 * same bytes but a different format or shape are different textures, so a
 * replacement can never land on the wrong one.
 */
#ifndef BTREND_TEXKEY_H
#define BTREND_TEXKEY_H

#include <stdint.h>
#include <stddef.h>

/* The key for a texture: fmt and siz are the RDP's own tile format and size
 * numbers (0/0 = CI4, 2/1 = CI8, 0/2 = RGBA16, 4/1 = I8, ...), w and h its
 * texel dimensions, then texels[0..n), then, for CI, tlut[0..tlutN). tlut and
 * tlutN are both 0 (or NULL) for every non-CI format. Returns 0 only when n is
 * 0. */
uint64_t bt_texkey(uint8_t fmt, uint8_t siz, uint16_t w, uint16_t h,
                   const uint8_t *texels, size_t n,
                   const uint8_t *tlut, size_t tlutN);

/* Write the key as 16 lower-case hex digits plus a NUL: buf needs 17 bytes.
 * Returns buf. */
char *bt_texkey_format(uint64_t key, char *buf);

/* ---------------------------------------------------------------- DEC-107 --- */

/* The whole of bt_texdump's key computation (tools/bt_texdump.c), in one
 * place: from the tile's raw fmt/siz numbers, its 10.2 texel dimensions, the
 * raw TMEM bytes and the TLUT bytes (0/NULL for every non-CI format), compute
 *
 *   palKey = bt_texkey(0, 0, 0, 0, tlut, tlutN, NULL, 0)   (0 without a palette)
 *   key    = bt_texkey(fmt, siz, w, h, texels, n, tlut, tlutN)
 *
 * and return key, writing palKey to *palKeyOut when it is not NULL. The export
 * writes both to manifest.json; the renderer looks replacements up by `key`.
 * Both sides call this, so the two can never drift. Returns 0 only when n is 0. */
uint64_t bt_texkey_compute(uint8_t fmt, uint8_t siz, uint16_t w, uint16_t h,
                           const uint8_t *texels, size_t n,
                           const uint8_t *tlut, size_t tlutN,
                           uint64_t *palKeyOut);

/* Parse 16 hex digits to a key (either case; the export writes lower case).
 * Returns 0 for anything that is not exactly 16 hex digits, so a malformed
 * manifest entry can never alias a real key (which 0 never is for a texture
 * with bytes). */
uint64_t bt_texkey_parse(const char *hex);

#endif /* BTREND_TEXKEY_H */