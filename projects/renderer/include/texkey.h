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

#endif /* BTREND_TEXKEY_H */