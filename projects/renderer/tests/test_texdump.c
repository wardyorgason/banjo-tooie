/*
 * test_texdump: synthetic checks for the texture export's key and output. C99.
 *
 * No ROM and no GPU: every byte below is made up here. Covered:
 *   - the key is stable across calls and changes when one texel byte or one
 *     palette byte changes (src/texkey.c);
 *   - the key separates the same bytes under another format or shape (I
 *     against IA, 64x32 against 32x64);
 *   - the same CI texels under two palettes give two keys, so the export
 *     writes two textures (the CI-per-palette rule);
 *   - I8 decodes grey with alpha 255 and no tint, and classifies as alpha
 *     "none"; an IA texture with 0/255 alpha classifies as "binary";
 *   - the format map refuses pairs the RDP cannot hold (the census's
 *     unknown-format reason) and the wrap names are wrap/mirror/clamp.
 */
#include "texdump.h"
#include "texkey.h"

#include <stdio.h>
#include <string.h>

static int g_failures;
static int g_checks;
static int g_test_failures;

static void begin_test(void)
{
    g_test_failures = 0;
}

static void end_test(const char *name)
{
    if (g_test_failures == 0) {
        printf("PASS %s\n", name);
    } else {
        printf("FAIL %s (%d check(s) failed)\n", name, g_test_failures);
    }
}

static int check(int ok)
{
    ++g_checks;
    if (!ok) {
        ++g_failures;
        ++g_test_failures;
    }
    return ok;
}

static int check_str(const char *what, const char *got, const char *want)
{
    if (strcmp(got, want) != 0) {
        printf("FAIL %s: got \"%s\" want \"%s\"\n", what, got, want);
        return check(0);
    }
    return check(1);
}

/* --------------------------------------------------------------- the key --- */

static void test_key_stable(void)
{
    static const uint8_t texels[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
    char a[17], b[17];

    begin_test();
    bt_texkey_format(bt_texkey(4, 1, 2, 4, texels, sizeof(texels), NULL, 0), a);
    bt_texkey_format(bt_texkey(4, 1, 2, 4, texels, sizeof(texels), NULL, 0), b);
    check_str("key is stable", a, b);
    check(strlen(a) == 16);
    end_test("key: stable and 16 hex digits");
}

static void test_key_changes(void)
{
    uint8_t texels[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
    uint8_t tlut[8] = { 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x00, 0x11 };
    uint64_t base, oneTexel, oneTlut;

    begin_test();
    base = bt_texkey(2, 1, 2, 4, texels, sizeof(texels), tlut, sizeof(tlut));
    texels[4] ^= 0x10;
    oneTexel = bt_texkey(2, 1, 2, 4, texels, sizeof(texels), tlut, sizeof(tlut));
    texels[4] ^= 0x10;
    tlut[2] ^= 0x01;
    oneTlut = bt_texkey(2, 1, 2, 4, texels, sizeof(texels), tlut, sizeof(tlut));
    check(base != oneTexel);   /* one texel byte changed */
    check(base != oneTlut);    /* one palette byte changed */
    check(bt_texkey(2, 1, 2, 4, NULL, 0, NULL, 0) == 0);   /* empty is refused */
    end_test("key: changes when one texel or one palette byte changes");
}

/* Format, size, width and height are part of the key: the same bytes under two
 * tile geometries are two textures, so a replacement can never land on the wrong
 * one. The numbers are the RDP's own: fmt 4 = I, fmt 3 = IA. */
static void test_key_format_and_shape(void)
{
    static const uint8_t texels[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
    uint64_t i4, ia4, wide, tall;

    begin_test();
    i4 = bt_texkey(4, 0, 4, 4, texels, sizeof(texels), NULL, 0);   /* I4 */
    ia4 = bt_texkey(3, 0, 4, 4, texels, sizeof(texels), NULL, 0);  /* IA4 */
    check(i4 != ia4);          /* same bytes, another format: another key */
    wide = bt_texkey(4, 0, 64, 32, texels, sizeof(texels), NULL, 0);
    tall = bt_texkey(4, 0, 32, 64, texels, sizeof(texels), NULL, 0);
    check(wide != tall);       /* same bytes, another shape: another key */
    end_test("key: format and shape separate same-bytes textures");
}

/* CI-per-palette: the same index bytes with two TLUTs must be two keys, so the
 * tool writes two PNGs, and the same bytes with the same TLUT stay one key. */
static void test_ci_per_palette(void)
{
    static const uint8_t idx[4] = { 0, 1, 2, 3 };
    static const uint8_t palA[8] = { 0xF8, 0x01, 0x07, 0xE1, 0x00, 0x01, 0xFF, 0xE1 };
    uint8_t palB[8];
    uint64_t a, b, again;

    begin_test();
    memcpy(palB, palA, sizeof(palB));
    palB[0] = 0x00;          /* the same indices, another palette */
    a = bt_texkey(2, 0, 4, 2, idx, sizeof(idx), palA, sizeof(palA));
    b = bt_texkey(2, 0, 4, 2, idx, sizeof(idx), palB, sizeof(palB));
    again = bt_texkey(2, 0, 4, 2, idx, sizeof(idx), palA, sizeof(palA));
    check(a != b);           /* two keys, two exported textures */
    check(a == again);       /* one palette stays one texture */
    end_test("CI: same texels with two palettes give two keys");
}

/* ------------------------------------------------------------- the output --- */

/* I8 is grey: R = G = B, and alpha is full because the combiner, not the
 * texture, carries the tint. The export sets alpha to 255 for the I formats. */
static void test_i8_greyscale(void)
{
    static const uint8_t src[4] = { 0x00, 0x12, 0x80, 0xFF };
    uint8_t out[16];
    char alpha[8];
    int i, grey = 1;

    begin_test();
    memset(out, 0xAA, sizeof(out));
    check(btd_decode_rgba(TD_I8, 2, 2, src, sizeof(src), NULL, 0, out) == 0);
    for (i = 0; i < 4; i++) {
        if (out[i * 4 + 0] != out[i * 4 + 1] || out[i * 4 + 1] != out[i * 4 + 2]) {
            grey = 0;
        }
    }
    check(grey);                       /* R = G = B: no tint */
    check(out[0] == 0 && out[1] == 0 && out[2] == 0 && out[3] == 255);
    check(out[4] == 18 && out[7] == 255);  /* intensity 18, alpha forced opaque */
    check(out[8] == 128 && out[11] == 255);
    btd_alpha_class(out, 4, alpha, sizeof(alpha));
    check_str("I8 alpha class", alpha, "none");
    end_test("I8: greyscale, untinted, alpha none");
}

/* An IA texture whose alpha is only ever 0 or 255 classifies as binary: the
 * upscaler re-thresholds those, and leaves "full" alone. */
static void test_ia_alpha_binary(void)
{
    /* IA4: 4-bit intensity + 1-bit alpha. Nibbles 0xF, 0x0 = (i=0,a=1),
     * (i=0,a=0): both alpha ends, nothing in between. */
    static const uint8_t src[1] = { 0xF0 };
    uint8_t out[8];
    char alpha[8];

    begin_test();
    memset(out, 0xAA, sizeof(out));
    check(btd_decode_rgba(TD_IA4, 2, 1, src, sizeof(src), NULL, 0, out) == 0);
    check(out[0] == out[1] && out[1] == out[2]);      /* grey */
    check(out[3] == 255 && out[7] == 0);              /* 0 and full only */
    btd_alpha_class(out, 2, alpha, sizeof(alpha));
    check_str("IA4 alpha class", alpha, "binary");
    end_test("IA: greyscale with binary alpha");
}

static void test_alpha_full(void)
{
    /* IA8: intensity nibble + alpha nibble, expanded by bit replication.
     * 0xF1 -> i=255, a=1*17=17: an alpha that is neither 0 nor 255. */
    static const uint8_t src[2] = { 0xFF, 0xF1 };
    uint8_t out[8];
    char alpha[8];

    begin_test();
    check(btd_decode_rgba(TD_IA8, 2, 1, src, sizeof(src), NULL, 0, out) == 0);
    check(out[3] == 255 && out[7] == 17);
    btd_alpha_class(out, 2, alpha, sizeof(alpha));
    check_str("IA8 alpha class", alpha, "full");
    end_test("alpha: intermediate alpha is full");
}

static void test_short_source(void)
{
    static const uint8_t src[2] = { 0, 0 };
    uint8_t out[16];

    begin_test();
    memset(out, 0xAA, sizeof(out));
    check(btd_decode_rgba(TD_RGBA16, 2, 2, src, sizeof(src), NULL, 0, out) == -1);
    check(out[0] == 0xAA);    /* nothing written on failure */
    end_test("short source: refused, nothing written");
}

/* The census counts these two as skips instead of guessing. */
static void test_format_map(void)
{
    int ok;

    begin_test();
    check(btd_map_format(0, 2, &ok) == TD_RGBA16 && ok);
    check(btd_map_format(0, 3, &ok) == TD_RGBA32 && ok);
    check(btd_map_format(2, 0, &ok) == TD_CI4 && ok);
    check(btd_map_format(2, 1, &ok) == TD_CI8 && ok);
    check(btd_map_format(3, 0, &ok) == TD_IA4 && ok);
    check(btd_map_format(4, 1, &ok) == TD_I8 && ok);
    check(btd_map_format(0, 0, &ok) == TD_RGBA16 && !ok);   /* RGBA4 is not a format */
    check(btd_map_format(1, 2, &ok) == TD_RGBA16 && !ok);   /* fmt 1 is unused */
    check(btd_map_format(4, 3, &ok) == TD_RGBA16 && !ok);   /* I24 does not exist */
    check(btd_map_format(2, 3, &ok) == TD_RGBA16 && !ok);   /* CI32 does not exist */
    check_str("wrap 0", btd_wrap_name(0), "wrap");
    check_str("wrap 1", btd_wrap_name(1), "mirror");
    check_str("wrap 2", btd_wrap_name(2), "clamp");
    end_test("format map and wrap names");
}

int main(void)
{
    test_key_stable();
    test_key_changes();
    test_key_format_and_shape();
    test_ci_per_palette();
    test_i8_greyscale();
    test_ia_alpha_binary();
    test_alpha_full();
    test_short_source();
    test_format_map();

    printf("checks: %d, failures: %d\n", g_checks, g_failures);
    return g_failures == 0 ? 0 : 1;
}