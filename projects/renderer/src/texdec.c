/* texdec: N64 texture decoders. C99.
 *
 * All source data is in RDRAM (big-endian) order, as the N64 stores it.
 * 4-bit formats are a nibble stream: texel i = y*width+x uses nibble i,
 * high nibble first, with no padding between rows.
 */
#include "texdec.h"

#include <string.h>

static size_t td_texels(int width, int height)
{
    if (width <= 0 || height <= 0) {
        return 0;
    }
    return (size_t)width * (size_t)height;
}

size_t td_size_bytes(TdFormat fmt, int width, int height)
{
    size_t n = td_texels(width, height);

    if (n == 0) {
        return 0;
    }
    switch (fmt) {
    case TD_RGBA16:
        return n * 2u;
    case TD_RGBA32:
        return n * 4u;
    case TD_CI4:
    case TD_IA4:
    case TD_I4:
        return (n + 1u) / 2u;
    case TD_CI8:
    case TD_IA8:
    case TD_I8:
        return n;
    case TD_IA16:
        return n * 2u;
    default:
        return 0;
    }
}

/* Nibble i, high nibble first. */
static unsigned td_nibble(const uint8_t *src, size_t i)
{
    uint8_t b = src[i >> 1];

    return (i & 1u) ? (unsigned)(b & 0x0Fu) : (unsigned)(b >> 4);
}

/* n-bit to 8-bit by bit replication. */
static uint8_t td_exp3(unsigned v)
{
    return (uint8_t)((v << 5) | (v << 2) | (v >> 1));
}

static uint8_t td_exp4(unsigned v)
{
    return (uint8_t)((v << 4) | v);
}

static uint8_t td_exp5(unsigned v)
{
    return (uint8_t)((v << 3) | (v >> 2));
}

static uint16_t td_be16(const uint8_t *p)
{
    return (uint16_t)(((unsigned)p[0] << 8) | (unsigned)p[1]);
}

/* One RGBA16 (5551) texel or palette entry. */
static void td_rgba16_px(uint16_t v, uint8_t *o)
{
    o[0] = td_exp5((v >> 11) & 0x1Fu);
    o[1] = td_exp5((v >> 6) & 0x1Fu);
    o[2] = td_exp5((v >> 1) & 0x1Fu);
    o[3] = (uint8_t)((v & 0x1u) ? 255u : 0u);
}

/* One IA16 texel or palette entry: r=g=b=i8, a=a8. */
static void td_ia16_px(uint16_t v, uint8_t *o)
{
    uint8_t i = (uint8_t)(v >> 8);

    o[0] = i;
    o[1] = i;
    o[2] = i;
    o[3] = (uint8_t)(v & 0xFFu);
}

int td_decode(TdFormat fmt, int width, int height, const uint8_t *src, size_t srcSize,
              const uint8_t *tlut, int tlutIA, uint8_t *outRGBA8)
{
    size_t n = td_texels(width, height);
    size_t need;
    size_t i;

    if (src == NULL || outRGBA8 == NULL || n == 0) {
        return -1;
    }
    need = td_size_bytes(fmt, width, height);
    if (need == 0 || srcSize < need) {
        return -1;
    }
    if ((fmt == TD_CI4 || fmt == TD_CI8) && tlut == NULL) {
        return -1;
    }

    switch (fmt) {
    case TD_RGBA16:
        for (i = 0; i < n; ++i) {
            td_rgba16_px(td_be16(src + i * 2u), outRGBA8 + i * 4u);
        }
        break;
    case TD_RGBA32:
        memcpy(outRGBA8, src, n * 4u);
        break;
    case TD_CI4:
        for (i = 0; i < n; ++i) {
            unsigned idx = td_nibble(src, i);
            uint16_t v = td_be16(tlut + (size_t)idx * 2u);

            if (tlutIA) {
                td_ia16_px(v, outRGBA8 + i * 4u);
            } else {
                td_rgba16_px(v, outRGBA8 + i * 4u);
            }
        }
        break;
    case TD_CI8:
        for (i = 0; i < n; ++i) {
            uint16_t v = td_be16(tlut + (size_t)src[i] * 2u);

            if (tlutIA) {
                td_ia16_px(v, outRGBA8 + i * 4u);
            } else {
                td_rgba16_px(v, outRGBA8 + i * 4u);
            }
        }
        break;
    case TD_IA4:
        for (i = 0; i < n; ++i) {
            unsigned b = td_nibble(src, i);
            uint8_t iv = td_exp3((b >> 1) & 0x7u);

            outRGBA8[i * 4u + 0u] = iv;
            outRGBA8[i * 4u + 1u] = iv;
            outRGBA8[i * 4u + 2u] = iv;
            outRGBA8[i * 4u + 3u] = (uint8_t)((b & 0x1u) ? 255u : 0u);
        }
        break;
    case TD_IA8:
        for (i = 0; i < n; ++i) {
            uint8_t b = src[i];
            uint8_t iv = td_exp4((unsigned)(b >> 4));
            uint8_t av = td_exp4((unsigned)(b & 0x0Fu));

            outRGBA8[i * 4u + 0u] = iv;
            outRGBA8[i * 4u + 1u] = iv;
            outRGBA8[i * 4u + 2u] = iv;
            outRGBA8[i * 4u + 3u] = av;
        }
        break;
    case TD_IA16:
        for (i = 0; i < n; ++i) {
            td_ia16_px(td_be16(src + i * 2u), outRGBA8 + i * 4u);
        }
        break;
    case TD_I4:
        for (i = 0; i < n; ++i) {
            uint8_t iv = td_exp4(td_nibble(src, i));

            outRGBA8[i * 4u + 0u] = iv;
            outRGBA8[i * 4u + 1u] = iv;
            outRGBA8[i * 4u + 2u] = iv;
            outRGBA8[i * 4u + 3u] = iv;
        }
        break;
    case TD_I8:
        for (i = 0; i < n; ++i) {
            uint8_t iv = src[i];

            outRGBA8[i * 4u + 0u] = iv;
            outRGBA8[i * 4u + 1u] = iv;
            outRGBA8[i * 4u + 2u] = iv;
            outRGBA8[i * 4u + 3u] = iv;
        }
        break;
    default:
        return -1;
    }
    return 0;
}

int td_decode_index(TdFormat fmt, int width, int height, const uint8_t *src, size_t srcSize,
                    uint8_t *outIndex)
{
    size_t n = td_texels(width, height);
    size_t need;
    size_t i;

    if (src == NULL || outIndex == NULL || n == 0) {
        return -1;
    }
    if (fmt != TD_CI4 && fmt != TD_CI8) {
        return -1;
    }
    need = td_size_bytes(fmt, width, height);
    if (need == 0 || srcSize < need) {
        return -1;
    }
    if (fmt == TD_CI4) {
        for (i = 0; i < n; ++i) {
            outIndex[i] = (uint8_t)td_nibble(src, i);
        }
    } else {
        memcpy(outIndex, src, n);
    }
    return 0;
}

void td_palette_rgba8(const uint8_t *tlut, int n, int tlutIA, uint8_t *outRGBA8)
{
    int i;

    if (tlut == NULL || outRGBA8 == NULL || n <= 0) {
        return;
    }
    for (i = 0; i < n; ++i) {
        uint16_t v = td_be16(tlut + (size_t)i * 2u);

        if (tlutIA) {
            td_ia16_px(v, outRGBA8 + (size_t)i * 4u);
        } else {
            td_rgba16_px(v, outRGBA8 + (size_t)i * 4u);
        }
    }
}
