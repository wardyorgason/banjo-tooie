/*
 * texdump: the pure helpers bt_texdump exports with. C99.
 *
 * These are the parts a test can drive with synthetic bytes: the format map,
 * the wrap names, the decode to RGBA8 (greyscale kept grey, untinted) and the
 * manifest's alpha class. bt_texdump (tools/bt_texdump.c) walks the ROM and
 * calls these; nothing here reads a file.
 */
#ifndef BTREND_TEXDUMP_H
#define BTREND_TEXDUMP_H

#include <stdint.h>
#include <stddef.h>

#include "texdec.h"

/* fmt/siz (0 RGBA, 2 CI, 3 IA, 4 I x 0..3) to a TdFormat. *ok is set to 0 for
 * a pair the RDP cannot hold (and the caller counts it as unknown-format). */
TdFormat btd_map_format(int fmt, int siz, int *ok);

/* The manifest's wrap column: cms/cmt 1 = mirror, 2 = clamp, else wrap. */
const char *btd_wrap_name(int cm);

/* Decode one texture to RGBA8, row-major, top row first. `tlutIA` decodes the
 * palette as IA16 instead of RGBA16 (G_TT_IA16). I/IA stay greyscale, and the
 * I formats get alpha 255: texdec gives I alpha = intensity, while at run time
 * the combiner is what makes an I texture translucent. Returns 0, or -1 when
 * the source is too short for the size. */
int btd_decode_rgba(TdFormat fmt, int width, int height,
                    const uint8_t *src, size_t srcSize,
                    const uint8_t *tlut, int tlutIA, uint8_t *outRGBA8);

/* The manifest's alpha column, from decoded RGBA8: "none" when every texel is
 * opaque, "binary" when alpha only ever takes 0 or 255, else "full". */
void btd_alpha_class(const uint8_t *rgba, size_t texels, char *out, size_t outlen);

#endif /* BTREND_TEXDUMP_H */