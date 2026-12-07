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
 * Format, size, width and height are not part of the key: two loads of the
 * same bytes under two tile geometries are one texture, and the manifest row
 * keeps the geometry.
 */
#ifndef BTREND_TEXKEY_H
#define BTREND_TEXKEY_H

#include <stdint.h>
#include <stddef.h>

/* The key for a texture: texels[0..n) then, for CI, tlut[0..tlutN).
 * tlut and tlutN are both 0 (or NULL) for every non-CI format. Returns 0 only
 * when n is 0. */
uint64_t bt_texkey(const uint8_t *texels, size_t n,
                   const uint8_t *tlut, size_t tlutN);

/* Write the key as 16 lower-case hex digits plus a NUL: buf needs 17 bytes.
 * Returns buf. */
char *bt_texkey_format(uint64_t key, char *buf);

#endif /* BTREND_TEXKEY_H */