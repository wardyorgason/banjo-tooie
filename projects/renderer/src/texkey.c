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
 *   key = FNV1a64( le64(n) || texels[0..n) || le64(tlutN) || tlut[0..tlutN) )
 *
 * le64 is the length as 8 little-endian bytes. The counts differ, so a CI
 * texture and a non-CI texture never collide on the same bytes. texkey has no
 * other input: no format, no size, no width or height, no address.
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

uint64_t bt_texkey(const uint8_t *texels, size_t n,
                   const uint8_t *tlut, size_t tlutN)
{
    uint8_t len[8];
    uint64_t h = FNV_OFFSET;
    int i;

    if (n == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        len[i] = (uint8_t)((uint64_t)n >> (8 * i));
    }
    h = fnv1a(h, len, sizeof(len));
    h = fnv1a(h, texels, n);
    if (tlut != NULL && tlutN > 0) {
        for (i = 0; i < 8; i++) {
            len[i] = (uint8_t)((uint64_t)tlutN >> (8 * i));
        }
        h = fnv1a(h, len, sizeof(len));
        h = fnv1a(h, tlut, tlutN);
    }
    return h;
}

char *bt_texkey_format(uint64_t key, char *buf)
{
    snprintf(buf, 17, "%016llx", (unsigned long long)key);
    return buf;
}