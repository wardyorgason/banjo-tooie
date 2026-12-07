/*
 * texkey: the stable texture key (see texkey.h). C99.
 *
 * FNV-1a 64 (Howard Johnson, "FNV Hash", fnv.net/2005/2005-01-18-FNV-hash.html):
 * offset basis 14695981039346656037, prime 1099511628211, one byte at a time,
 * h = (h ^ byte) * prime. Deterministic, small, and identical on every
 * platform, which is all a lookup key needs.
 *
 * The stream is length-prefixed so the boundary between the texels and the
 * palette cannot be moved by a texture whose bytes spell the start of another:
 *
 *   key = FNV1a64( fmt, siz, le16(w), le16(h),
 *                  le64(n) || texels[0..n) || le64(tlutN) || tlut[0..tlutN) )
 *
 * The 6-byte prefix is the tile's format and size numbers and its texel width
 * and height, little-endian: two textures with the same bytes but a different
 * format or shape (an I4 against an IA4, a 64x32 against a 32x64) are different
 * keys. le64 is the length as 8 little-endian bytes. The counts differ, so a CI
 * texture and a non-CI texture never collide on the same bytes. texkey has no
 * other input: no address.
 */
#include "texkey.h"

#include <stdio.h>

#define FNV_OFFSET 14695981039346656037ULL
#define FNV_PRIME  1099511628211ULL

static uint64_t fnv1a(uint64_t h, const uint8_t *p, size_t n)
{
    size_t i;

    for (i = 0; i < n; i++) {
        h = (h ^ (uint64_t)p[i]) * FNV_PRIME;
    }
    return h;
}

uint64_t bt_texkey(uint8_t fmt, uint8_t siz, uint16_t w, uint16_t h,
                   const uint8_t *texels, size_t n,
                   const uint8_t *tlut, size_t tlutN)
{
    uint8_t len[8];
    uint8_t head[6];
    uint64_t hkey = FNV_OFFSET;
    int i;

    if (n == 0) {
        return 0;
    }
    head[0] = fmt;
    head[1] = siz;
    head[2] = (uint8_t)(w & 0xFF);
    head[3] = (uint8_t)(w >> 8);
    head[4] = (uint8_t)(h & 0xFF);
    head[5] = (uint8_t)(h >> 8);
    hkey = fnv1a(hkey, head, sizeof(head));
    for (i = 0; i < 8; i++) {
        len[i] = (uint8_t)((uint64_t)n >> (8 * i));
    }
    hkey = fnv1a(hkey, len, sizeof(len));
    hkey = fnv1a(hkey, texels, n);
    if (tlut != NULL && tlutN > 0) {
        for (i = 0; i < 8; i++) {
            len[i] = (uint8_t)((uint64_t)tlutN >> (8 * i));
        }
        hkey = fnv1a(hkey, len, sizeof(len));
        hkey = fnv1a(hkey, tlut, tlutN);
    }
    return hkey;
}

char *bt_texkey_format(uint64_t key, char *buf)
{
    snprintf(buf, 17, "%016llx", (unsigned long long)key);
    return buf;
}

/* DEC-107: the export's whole key computation, shared with the renderer. See
 * texkey.h. Without a palette tlutN is 0, so the palette key is 0 - the same
 * as writing no "palette" column in the manifest. */
uint64_t bt_texkey_compute(uint8_t fmt, uint8_t siz, uint16_t w, uint16_t h,
                           const uint8_t *texels, size_t n,
                           const uint8_t *tlut, size_t tlutN,
                           uint64_t *palKeyOut)
{
    if (palKeyOut != NULL) {
        *palKeyOut = (tlut != NULL && tlutN > 0)
            ? bt_texkey(0, 0, 0, 0, tlut, tlutN, NULL, 0) : 0;
    }
    return bt_texkey(fmt, siz, w, h, texels, n, tlut, tlutN);
}

uint64_t bt_texkey_parse(const char *hex)
{
    uint64_t key = 0;
    int i;

    if (hex == NULL) {
        return 0;
    }
    for (i = 0; i < 16; i++) {
        int c = (unsigned char)hex[i];
        uint64_t d;

        if (c >= '0' && c <= '9') {
            d = (uint64_t)(c - '0');
        } else if (c >= 'a' && c <= 'f') {
            d = (uint64_t)(c - 'a' + 10);
        } else if (c >= 'A' && c <= 'F') {
            d = (uint64_t)(c - 'A' + 10);
        } else {
            return 0;
        }
        key = (key << 4) | d;
    }
    if (hex[16] != '\0') {
        return 0;
    }
    return key;
}