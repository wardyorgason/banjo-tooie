/* texdec: N64 texture decoders. C99. */
#ifndef BTREND_TEXDEC_H
#define BTREND_TEXDEC_H

#include <stdint.h>
#include <stddef.h>

/* Decode N64 texture data in RDRAM (big-endian) order to RGBA8, row-major, top row first. */
typedef enum { TD_RGBA16, TD_RGBA32, TD_CI4, TD_CI8, TD_IA4, TD_IA8, TD_IA16, TD_I4, TD_I8 } TdFormat;
/* tlut: 16 or 256 big-endian RGBA16 (or IA16 when tlutIA != 0) entries; NULL for non-CI formats. */
int td_decode(TdFormat fmt, int width, int height, const uint8_t *src, size_t srcSize,
              const uint8_t *tlut, int tlutIA, uint8_t *outRGBA8);
/* Index-only decode for CI4/CI8 (one byte per texel), for palette-animated textures. */
int td_decode_index(TdFormat fmt, int width, int height, const uint8_t *src, size_t srcSize, uint8_t *outIndex);
/* Convert one big-endian RGBA16 or IA16 palette to RGBA8 (n entries). */
void td_palette_rgba8(const uint8_t *tlut, int n, int tlutIA, uint8_t *outRGBA8);
size_t td_size_bytes(TdFormat fmt, int width, int height);

#endif /* BTREND_TEXDEC_H */
