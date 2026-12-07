/*
 * texdump: the pure helpers of the texture export (see texdump.h). C99.
 *
 * Kept out of tools/bt_texdump.c so tests/test_texdump.c drives exactly the
 * code the tool runs, with synthetic bytes and no ROM.
 */
#include "texdump.h"

#include <stdio.h>
#include <string.h>

TdFormat btd_map_format(int fmt, int siz, int *ok)
{
    *ok = 1;
    switch (fmt) {
    case 0:  /* RGBA */
        if (siz == 2) return TD_RGBA16;
        if (siz == 3) return TD_RGBA32;
        break;
    case 2:  /* CI */
        if (siz == 0) return TD_CI4;
        if (siz == 1) return TD_CI8;
        break;
    case 3:  /* IA */
        if (siz == 0) return TD_IA4;
        if (siz == 1) return TD_IA8;
        if (siz == 2) return TD_IA16;
        break;
    case 4:  /* I */
        if (siz == 0) return TD_I4;
        if (siz == 1) return TD_I8;
        break;
    default:
        break;
    }
    *ok = 0;
    return TD_RGBA16;
}

const char *btd_wrap_name(int cm)
{
    if (cm == 1) return "mirror";
    if (cm == 2) return "clamp";
    return "wrap";
}

int btd_decode_rgba(TdFormat fmt, int width, int height,
                    const uint8_t *src, size_t srcSize,
                    const uint8_t *tlut, int tlutIA, uint8_t *outRGBA8)
{
    size_t n = (size_t)width * (size_t)height;
    size_t i;

    if (width <= 0 || height <= 0 || outRGBA8 == NULL) {
        return -1;
    }
    if (td_decode(fmt, width, height, src, srcSize, tlut, tlutIA, outRGBA8) != 0) {
        return -1;
    }
    /* texdec gives I4/I8 alpha = intensity, and an I texture the RDP draws is
     * opaque until the combiner tints it. Export the texels as they are stored:
     * grey, fully opaque, untinted, so a replacement can be tinted at run time
     * exactly as the original was. */
    if (fmt == TD_I4 || fmt == TD_I8) {
        for (i = 0; i < n; i++) {
            outRGBA8[i * 4u + 3u] = 255;
        }
    }
    return 0;
}

void btd_alpha_class(const uint8_t *rgba, size_t texels, char *out, size_t outlen)
{
    size_t i;
    int sawTrans = 0, sawMid = 0;

    if (rgba == NULL || out == NULL || outlen == 0) {
        return;
    }
    for (i = 0; i < texels; i++) {
        uint8_t a = rgba[i * 4u + 3u];
        if (a != 255) sawTrans = 1;
        if (a != 0 && a != 255) sawMid = 1;
    }
    snprintf(out, outlen, "%s", !sawTrans ? "none" : sawMid ? "full" : "binary");
}