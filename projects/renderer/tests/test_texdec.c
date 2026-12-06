/* test_texdec: hand-computed checks for the N64 texture decoders.
 *
 * Every expected RGBA8 value below was worked out by hand from the source
 * bytes, not produced by the decoder. Source data is big-endian, as in RDRAM.
 *
 * Bit replication used by hand below:
 *   5-bit v -> (v<<3)|(v>>2): 0,8,16,24,33,41,49,57,66,74,82,90,99,107,115,123,
 *                             132,140,148,156,165,173,181,189,198,206,214,222,231,239,247,255
 *   4-bit v -> v*17:          0,17,34,51,68,85,102,119,136,153,170,187,204,221,238,255
 *   3-bit v -> (v<<5)|(v<<2)|(v>>1): 0,36,73,109,146,182,219,255
 */
#include "texdec.h"

#include <stdio.h>
#include <string.h>

static int g_failures;
static int g_checks;
static int g_test_failures; /* failures in the current test function */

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

/* Compare n RGBA8 texels (4 bytes each) against expected. */
static int check_rgba8(const char *what, const uint8_t *got, const uint8_t *exp, size_t n)
{
    size_t i;

    for (i = 0; i < n; ++i) {
        if (memcmp(got + i * 4u, exp + i * 4u, 4u) != 0) {
            printf("FAIL %s: texel %u got (%u,%u,%u,%u) want (%u,%u,%u,%u)\n",
                   what, (unsigned)i,
                   got[i * 4u + 0u], got[i * 4u + 1u], got[i * 4u + 2u], got[i * 4u + 3u],
                   exp[i * 4u + 0u], exp[i * 4u + 1u], exp[i * 4u + 2u], exp[i * 4u + 3u]);
            return check(0);
        }
    }
    return check(1);
}

static void test_size_bytes(void)
{
    begin_test();
    check(td_size_bytes(TD_RGBA16, 4, 2) == 16);
    check(td_size_bytes(TD_RGBA32, 2, 2) == 16);
    check(td_size_bytes(TD_IA16, 2, 3) == 12);
    check(td_size_bytes(TD_IA8, 2, 3) == 6);
    check(td_size_bytes(TD_I8, 2, 3) == 6);
    check(td_size_bytes(TD_CI8, 2, 3) == 6);
    check(td_size_bytes(TD_I4, 5, 1) == 3);
    check(td_size_bytes(TD_IA4, 3, 3) == 5);
    check(td_size_bytes(TD_CI4, 4, 2) == 4);
    check(td_size_bytes(TD_I4, 0, 5) == 0);
    end_test("td_size_bytes");
}

static void test_rgba16(void)
{
    /* 0xF801 = r5=31 g5=0 b5=0 a=1  -> (255,0,0,255) pure red, high byte set.
     * 0x0000                         -> (0,0,0,0)
     * 0xFFFF                         -> (255,255,255,255)
     * 0x07C0 = r5=0 g5=31 b5=0 a=0   -> (0,255,0,0) */
    static const uint8_t src[8] = { 0xF8, 0x01, 0x00, 0x00, 0xFF, 0xFF, 0x07, 0xC0 };
    static const uint8_t exp[16] = {
        255,   0,   0, 255,
          0,   0,   0,   0,
        255, 255, 255, 255,
          0, 255,   0,   0
    };
    uint8_t out[16];

    begin_test();
    memset(out, 0, sizeof(out));
    check(td_decode(TD_RGBA16, 4, 1, src, sizeof(src), NULL, 0, out) == 0);
    check_rgba8("RGBA16 texel", out, exp, 4);
    end_test("RGBA16");
}

static void test_rgba32(void)
{
    /* Straight byte copy: (248,1,2,3) has its high byte set. */
    static const uint8_t src[8] = { 0xF8, 0x01, 0x02, 0x03, 0x00, 0x7F, 0x80, 0xFF };
    static const uint8_t exp[8] = {
        248,   1,   2,   3,
          0, 127, 128, 255
    };
    uint8_t out[8];

    begin_test();
    memset(out, 0, sizeof(out));
    check(td_decode(TD_RGBA32, 2, 1, src, sizeof(src), NULL, 0, out) == 0);
    check_rgba8("RGBA32 texel", out, exp, 2);
    check(memcmp(out, src, sizeof(src)) == 0);
    end_test("RGBA32");
}

static void test_ia4(void)
{
    /* Nibbles F,8,0,5 -> (i3,alpha): (7,1),(4,0),(0,0),(2,1)
     * exp3: 7->255, 4->146, 0->0, 2->73 */
    static const uint8_t src[2] = { 0xF8, 0x05 };
    static const uint8_t exp[16] = {
        255, 255, 255, 255,
        146, 146, 146,   0,
          0,   0,   0,   0,
         73,  73,  73, 255
    };
    uint8_t out[16];

    begin_test();
    memset(out, 0, sizeof(out));
    check(td_decode(TD_IA4, 4, 1, src, sizeof(src), NULL, 0, out) == 0);
    check_rgba8("IA4 texel", out, exp, 4);
    end_test("IA4");
}

static void test_ia8(void)
{
    /* 0xF8 -> i=15*17=255, a=8*17=136
     * 0x12 -> i=1*17=17,  a=2*17=34
     * 0x00 -> 0,0
     * 0xAB -> i=10*17=170, a=11*17=187 */
    static const uint8_t src[4] = { 0xF8, 0x12, 0x00, 0xAB };
    static const uint8_t exp[16] = {
        255, 255, 255, 136,
         17,  17,  17,  34,
          0,   0,   0,   0,
        170, 170, 170, 187
    };
    uint8_t out[16];

    begin_test();
    memset(out, 0, sizeof(out));
    check(td_decode(TD_IA8, 2, 2, src, sizeof(src), NULL, 0, out) == 0);
    check_rgba8("IA8 texel", out, exp, 4);
    end_test("IA8");
}

static void test_ia16(void)
{
    /* 0xFF80 -> i=0xFF=255, a=0x80=128
     * 0x1020 -> i=0x10=16,  a=0x20=32 */
    static const uint8_t src[4] = { 0xFF, 0x80, 0x10, 0x20 };
    static const uint8_t exp[8] = {
        255, 255, 255, 128,
         16,  16,  16,  32
    };
    uint8_t out[8];

    begin_test();
    memset(out, 0, sizeof(out));
    check(td_decode(TD_IA16, 2, 1, src, sizeof(src), NULL, 0, out) == 0);
    check_rgba8("IA16 texel", out, exp, 2);
    end_test("IA16");
}

static void test_i4(void)
{
    /* 5x1, odd width, no row padding: nibbles A,3,5,C,7
     * -> 10*17=170, 3*17=51, 5*17=85, 12*17=204, 7*17=119 */
    static const uint8_t src[3] = { 0xA3, 0x5C, 0x70 };
    static const uint8_t exp[20] = {
        170, 170, 170, 170,
         51,  51,  51,  51,
         85,  85,  85,  85,
        204, 204, 204, 204,
        119, 119, 119, 119
    };
    uint8_t out[20];

    begin_test();
    memset(out, 0, sizeof(out));
    check(td_decode(TD_I4, 5, 1, src, sizeof(src), NULL, 0, out) == 0);
    check_rgba8("I4 5x1 texel", out, exp, 5);
    end_test("I4 (odd width 5x1)");
}

static void test_i8(void)
{
    static const uint8_t src[4] = { 0x00, 0x12, 0x80, 0xFF };
    static const uint8_t exp[16] = {
          0,   0,   0,   0,
         18,  18,  18,  18,
        128, 128, 128, 128,
        255, 255, 255, 255
    };
    uint8_t out[16];

    begin_test();
    memset(out, 0, sizeof(out));
    check(td_decode(TD_I8, 2, 2, src, sizeof(src), NULL, 0, out) == 0);
    check_rgba8("I8 texel", out, exp, 4);
    end_test("I8");
}

/* 16-entry big-endian RGBA16 palette. Entries 0-7 are used by the CI4 tests;
 * 8-15 are filler so the table has its full 16 entries. */
static const uint8_t k_tlut16[32] = {
    0xF8, 0x01,  /* 0: (255,0,0,255) */
    0xFF, 0xFF,  /* 1: (255,255,255,255) */
    0x00, 0x3F,  /* 2: (0,0,255,255) */
    0x00, 0x00,  /* 3: (0,0,0,0) */
    0x80, 0x10,  /* 4: (132,0,66,0) */
    0x12, 0x34,  /* 5: (16,66,214,0) */
    0x43, 0x21,  /* 6: (66,99,132,255) */
    0xAB, 0xCD,  /* 7: (173,123,49,255) */
    0x7F, 0xFF,  /* 8: filler */
    0x03, 0xE0,  /* 9: filler */
    0x7C, 0x1F,  /* 10: filler */
    0xC6, 0x31,  /* 11: filler */
    0x00, 0x01,  /* 12: filler */
    0x84, 0x21,  /* 13: filler */
    0x80, 0x00,  /* 14: filler */
    0xFF, 0xFF   /* 15: filler */
};

static void test_ci4(void)
{
    /* 4x2, nibbles 01 23 45 67 -> indices 0,1,2,3,4,5,6,7. */
    static const uint8_t src[4] = { 0x01, 0x23, 0x45, 0x67 };
    static const uint8_t exp[32] = {
        255,   0,   0, 255,
        255, 255, 255, 255,
          0,   0, 255, 255,
          0,   0,   0,   0,
        132,   0,  66,   0,
         16,  66, 214,   0,
         66,  99, 132, 255,
        173, 123,  49, 255
    };
    uint8_t out[32];

    begin_test();
    memset(out, 0, sizeof(out));
    check(td_decode(TD_CI4, 4, 2, src, sizeof(src), k_tlut16, 0, out) == 0);
    check_rgba8("CI4 texel", out, exp, 8);
    end_test("CI4 (16-entry RGBA16 TLUT)");
}

static void test_ci4_odd_width(void)
{
    /* 3x2 -> 3 bytes, indices 1,2,3,4,5,6; rows packed with no padding. */
    static const uint8_t src[3] = { 0x12, 0x34, 0x56 };
    static const uint8_t exp[24] = {
        255, 255, 255, 255,
          0,   0, 255, 255,
          0,   0,   0,   0,
        132,   0,  66,   0,
         16,  66, 214,   0,
         66,  99, 132, 255
    };
    uint8_t out[24];

    begin_test();
    memset(out, 0, sizeof(out));
    check(td_decode(TD_CI4, 3, 2, src, sizeof(src), k_tlut16, 0, out) == 0);
    check_rgba8("CI4 3x2 texel", out, exp, 6);
    end_test("CI4 (odd width 3x2)");
}

static void test_ci4_ia16_tlut(void)
{
    /* IA16 palette: entry 0 = 0xFF80 -> (255,255,255,128),
     *               entry 1 = 0x1020 -> (16,16,16,32).
     * 4x1 src 0x01,0x01 -> indices 0,1,0,1. */
    static const uint8_t tlut[4] = { 0xFF, 0x80, 0x10, 0x20 };
    static const uint8_t src[2] = { 0x01, 0x01 };
    static const uint8_t exp[16] = {
        255, 255, 255, 128,
         16,  16,  16,  32,
        255, 255, 255, 128,
         16,  16,  16,  32
    };
    uint8_t out[16];

    begin_test();
    memset(out, 0, sizeof(out));
    check(td_decode(TD_CI4, 4, 1, src, sizeof(src), tlut, 1, out) == 0);
    check_rgba8("CI4 IA16 TLUT texel", out, exp, 4);
    end_test("CI4 with IA16 TLUT");
}

static uint8_t k_tlut256[512];

static void init_tlut256(void)
{
    memset(k_tlut256, 0, sizeof(k_tlut256));
    k_tlut256[0] = 0xF8;  k_tlut256[1] = 0x01;    /* 0: (255,0,0,255) */
    k_tlut256[2] = 0x07;  k_tlut256[3] = 0xFF;    /* 1: (0,255,255,255) */
    k_tlut256[10] = 0x80; k_tlut256[11] = 0x3F;   /* 5: (132,0,255,255) */
    k_tlut256[510] = 0xFF; k_tlut256[511] = 0xFF; /* 255: (255,255,255,255) */
}

static void test_ci8(void)
{
    static const uint8_t src[4] = { 0x00, 0x01, 0x05, 0xFF };
    static const uint8_t exp[16] = {
        255,   0,   0, 255,
          0, 255, 255, 255,
        132,   0, 255, 255,
        255, 255, 255, 255
    };
    uint8_t out[16];

    begin_test();
    init_tlut256();
    memset(out, 0, sizeof(out));
    check(td_decode(TD_CI8, 2, 2, src, sizeof(src), k_tlut256, 0, out) == 0);
    check_rgba8("CI8 texel", out, exp, 4);
    end_test("CI8 (256-entry RGBA16 TLUT)");
}

static void test_decode_index_ci4(void)
{
    static const uint8_t src[3] = { 0x12, 0x34, 0x56 };
    static const uint8_t exp[6] = { 1, 2, 3, 4, 5, 6 };
    uint8_t out[8];

    begin_test();
    memset(out, 0xAA, sizeof(out));
    check(td_decode_index(TD_CI4, 3, 2, src, sizeof(src), out) == 0);
    check(memcmp(out, exp, sizeof(exp)) == 0);
    check(out[6] == 0xAA); /* writes exactly width*height bytes */
    end_test("td_decode_index CI4");
}

static void test_decode_index_ci8(void)
{
    static const uint8_t src[4] = { 0x00, 0x01, 0x05, 0xFF };
    static const uint8_t exp[4] = { 0x00, 0x01, 0x05, 0xFF };
    uint8_t out[8];

    begin_test();
    memset(out, 0xAA, sizeof(out));
    check(td_decode_index(TD_CI8, 2, 2, src, sizeof(src), out) == 0);
    check(memcmp(out, exp, sizeof(exp)) == 0);
    /* A non-CI format and a short source are refused. */
    check(td_decode_index(TD_RGBA16, 1, 1, src, sizeof(src), out) == -1);
    memset(out, 0xAA, sizeof(out));
    check(td_decode_index(TD_CI8, 2, 2, src, 3, out) == -1);
    check(out[0] == 0xAA);
    end_test("td_decode_index CI8");
}

static void test_palette(void)
{
    static const uint8_t exp[12] = {
        255,   0,   0, 255,
        255, 255, 255, 255,
          0,   0, 255, 255
    };
    static const uint8_t tlut_ia[4] = { 0xFF, 0x80, 0x10, 0x20 };
    static const uint8_t exp_ia[8] = {
        255, 255, 255, 128,
         16,  16,  16,  32
    };
    uint8_t out[16];

    begin_test();
    memset(out, 0, sizeof(out));
    td_palette_rgba8(k_tlut16, 3, 0, out);
    check_rgba8("td_palette_rgba8 RGBA16", out, exp, 3);

    memset(out, 0, sizeof(out));
    td_palette_rgba8(tlut_ia, 2, 1, out);
    check_rgba8("td_palette_rgba8 IA16", out, exp_ia, 2);

    /* n = 0 must not write. */
    memset(out, 0x5A, sizeof(out));
    td_palette_rgba8(k_tlut16, 0, 0, out);
    check(out[0] == 0x5A);
    end_test("td_palette_rgba8");
}

/* A short srcSize returns -1 and leaves the output untouched. */
static void test_short_source(void)
{
    static const TdFormat fmts[] = {
        TD_RGBA16, TD_RGBA32, TD_CI4, TD_CI8, TD_IA4, TD_IA8, TD_IA16, TD_I4, TD_I8
    };
    static const char *names[] = {
        "RGBA16", "RGBA32", "CI4", "CI8", "IA4", "IA8", "IA16", "I4", "I8"
    };
    uint8_t src[64];
    uint8_t out[64];
    size_t f;

    begin_test();
    memset(src, 0x3C, sizeof(src));
    for (f = 0; f < sizeof(fmts) / sizeof(fmts[0]); ++f) {
        size_t need = td_size_bytes(fmts[f], 4, 4);
        size_t i;
        int same = 1;
        char label[64];
        int r;

        memset(out, 0xAA, sizeof(out));
        r = td_decode(fmts[f], 4, 4, src, need - 1, k_tlut16, 0, out);
        if (r != -1) {
            printf("FAIL %s short srcSize returned %d\n", names[f], r);
            check(0);
        } else {
            check(1);
        }
        for (i = 0; i < sizeof(out); ++i) {
            if (out[i] != 0xAA) {
                same = 0;
            }
        }
        snprintf(label, sizeof(label), "%s short srcSize canary", names[f]);
        if (!check(same)) {
            printf("FAIL %s\n", label);
        }
    }

    memset(out, 0xAA, sizeof(out));
    check(td_decode(TD_CI4, 2, 2, src, 2, NULL, 0, out) == -1);
    check(out[0] == 0xAA);
    end_test("short srcSize (all formats, canary)");
}

int main(void)
{
    test_size_bytes();
    test_rgba16();
    test_rgba32();
    test_ia4();
    test_ia8();
    test_ia16();
    test_i4();
    test_i8();
    test_ci4();
    test_ci4_odd_width();
    test_ci4_ia16_tlut();
    test_ci8();
    test_decode_index_ci4();
    test_decode_index_ci8();
    test_palette();
    test_short_source();

    printf("checks: %d, failures: %d\n", g_checks, g_failures);
    return g_failures == 0 ? 0 : 1;
}
