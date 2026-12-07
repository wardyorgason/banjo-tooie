/*
 * test_uidump: synthetic checks for the UI texture export's parsers. C99.
 *
 * No ROM and no GPU: every byte below is made up here. Covered:
 *   - a synthetic ImageStruct parses to the header fields the tool reads, and
 *     each frame's display-list offset comes from unk18 + row[2]*8;
 *   - an invalid sprite in the 3109-3116 pattern (unk14 = unk18 = 0, no
 *     display lists) is refused with UID_ERR_NODL, which the tool counts as
 *     sprite-invalid rather than exporting anything;
 *   - a sprite or font whose format flag is not one of the nine texel formats
 *     is refused with UID_ERR_FORMAT, which the tool counts as
 *     unknown-format (uid_flag_texel returns -1 for every such flag);
 *   - a font sheet parses from its header (unk0 is the glyph count), and
 *     one glyph's texels come out with the per-row padding dropped: rows are
 *     stored padded to 8 bytes (GLYPH_LINE, src/core2/1E91790.c:175), the
 *     export wants the texels alone;
 *   - a glyph outside the sheet or past the asset is refused, never read;
 *   - the reason names the census prints line up with the enum.
 */
#include "uidump.h"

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

static void put_be16(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v >> 8);
    p[1] = (uint8_t)v;
}

static void put_be32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

/* ------------------------------------------------ the synthetic ImageStruct */

/* A two-frame sprite: I8 (flag 0x40), texel base 64, vertices at 0x180,
 * display lists at 0x200, frame rows at 0x1C (6 x s16 each). Frame 0's DL
 * index is 2, frame 1's is 5. */
static size_t make_sprite(uint8_t *buf, size_t cap)
{
    memset(buf, 0, cap);
    put_be16(buf + 0x00, 2);              /* unk0: two frames */
    put_be16(buf + 0x02, 0x0040);         /* unk2: I8 */
    put_be16(buf + 0x12, 64);             /* unk12: segment-2 base */
    put_be32(buf + 0x14, 0x180);          /* unk14: vertex base */
    put_be32(buf + 0x18, 0x200);          /* unk18: frame DL base */
    put_be16(buf + 0x1C + 4, 2);          /* frame 0: row[2] = DL index 2 */
    put_be32(buf + 0x1C + 8, 0x40);       /* frame 0: row.tex (segment-2) */
    put_be16(buf + 0x1C + 12 + 4, 5);     /* frame 1: row[2] = DL index 5 */
    put_be32(buf + 0x1C + 12 + 8, 0x80);  /* frame 1: row.tex */
    return 0x200 + 6 * 8;                 /* DL base + room for the lists */
}

static void test_sprite_parse(void)
{
    uint8_t buf[1024];
    size_t size = make_sprite(buf, sizeof(buf));
    UidSprite sp;

    begin_test();
    check(uid_sprite_parse(buf, size, &sp) == UID_OK);
    check(sp.frames == 2);
    check(sp.flags == 0x0040);
    check(sp.texBase == 64);
    check(sp.vertBase == 0x180u);
    check(sp.dlBase == 0x200u);
    /* uid_sprite_frame_dl: unk18 + row[2]*8, validated inside the asset. */
    check(uid_sprite_frame_dl(buf, size, &sp, 0) == (long)(0x200 + 2 * 8));
    check(uid_sprite_frame_dl(buf, size, &sp, 1) == (long)(0x200 + 5 * 8));
    check(uid_sprite_frame_dl(buf, size, &sp, 2) == -1);   /* frame out of range */
    check(uid_sprite_frame_dl(buf, size, &sp, -1) == -1);
    /* A frame table row whose DL index runs past the asset is refused. */
    put_be16(buf + 0x1C + 4, 0x7FFF);
    check(uid_sprite_frame_dl(buf, size, &sp, 0) == -1);
    end_test("sprite: ImageStruct header and frame display-list offsets");
}

static void test_invalid_sprite_skipped(void)
{
    uint8_t buf[1024];
    size_t size = make_sprite(buf, sizeof(buf));
    UidSprite sp;

    begin_test();
    /* The 3109-3116 pattern: no vertices, no display lists. */
    put_be32(buf + 0x14, 0);
    put_be32(buf + 0x18, 0);
    check(uid_sprite_parse(buf, size, &sp) == UID_ERR_NODL);
    /* The tool counts that as sprite-invalid and exports nothing. */
    end_test("sprite: an asset with no display lists is refused (3109-3116)");
}

static void test_unknown_format(void)
{
    uint8_t buf[1024];
    size_t size = make_sprite(buf, sizeof(buf));
    uint8_t font[64];
    UidSprite sp;
    UidFont f;
    int fmt = 0, siz = 0;

    begin_test();
    /* Every flag the RDP cannot hold: uid_flag_texel refuses it, which is
     * what the tool counts as unknown-format. */
    check(uid_flag_texel(0x3, &fmt, &siz) == -1);
    check(uid_flag_texel(0x2, &fmt, &siz) == -1);
    check(uid_flag_texel(0x0, &fmt, &siz) == -1);
    check(uid_flag_texel(0x1000, &fmt, &siz) == -1);
    check(uid_flag_texel(0x5, &fmt, &siz) == -1);   /* two bits, not one */
    /* A sprite header with such a flag still parses; the tool refuses it
     * right after (export_sprite checks uid_flag_texel). */
    put_be16(buf + 0x02, 0x0003);
    check(uid_sprite_parse(buf, size, &sp) == UID_OK);
    check(uid_flag_texel(sp.flags, &fmt, &siz) == -1);
    /* A font sheet with such a flag is refused outright. */
    memset(font, 0, sizeof(font));
    put_be16(font + 0x00, 1);              /* unk0 (unused by the parser) */
    put_be16(font + 0x02, 0x0003);         /* unk2: not a texel format */
    put_be32(font + 0x08, 0xC + 8);        /* unk8: one glyph, then pixels */
    check(uid_font_parse(font, sizeof(font), &f) == UID_ERR_FORMAT);
    end_test("format: flags the RDP cannot hold are refused");
}

/* The nine texel-format flags the load chain branches on, mapped to the RDP's
 * fmt/siz pair (func_800AF614, src/core2/1E88E90.c:72-98). */
static void test_flag_map(void)
{
    int fmt = -1, siz = -1;

    begin_test();
    check(uid_flag_texel(0x001, &fmt, &siz) == 0 && fmt == 2 && siz == 0); /* CI4 */
    check(uid_flag_texel(0x004, &fmt, &siz) == 0 && fmt == 2 && siz == 1); /* CI8 */
    check(uid_flag_texel(0x020, &fmt, &siz) == 0 && fmt == 4 && siz == 0); /* I4  */
    check(uid_flag_texel(0x040, &fmt, &siz) == 0 && fmt == 4 && siz == 1); /* I8  */
    check(uid_flag_texel(0x080, &fmt, &siz) == 0 && fmt == 3 && siz == 0); /* IA4 */
    check(uid_flag_texel(0x100, &fmt, &siz) == 0 && fmt == 3 && siz == 1); /* IA8 */
    check(uid_flag_texel(0x200, &fmt, &siz) == 0 && fmt == 3 && siz == 2); /* IA16*/
    check(uid_flag_texel(0x400, &fmt, &siz) == 0 && fmt == 0 && siz == 2); /* RGBA16 */
    check(uid_flag_texel(0x800, &fmt, &siz) == 0 && fmt == 0 && siz == 3); /* RGBA32 */
    end_test("format map: the nine sprite/font texel-format flags");
}

/* ------------------------------------------------------------ the font --- */

/* A two-glyph IA8 sheet: glyphs at 0xC, pixels at 0x1C. Glyph 0 is 10x3
 * texels - 10 bytes per row, stored padded to 16 - glyph 1 is 8x2 (already on
 * the 8-byte boundary). unk0 is the glyph count; each gl->off is relative to
 * the pixel base (func_800B0D60 returns asset+unk8 as `data`, func_800B81CC:
 * 219 adds gl->off). */
static size_t make_font(uint8_t *buf, size_t cap)
{
    memset(buf, 0, cap);
    put_be16(buf + 0x00, 2);              /* unk0 */
    put_be16(buf + 0x02, 0x0100);         /* unk2: IA8 */
    put_be32(buf + 0x08, 0x1C);           /* unk8: pixel base */
    /* glyph 0: gl->off is relative to the pixel base (func_800B0D60 +
     * func_800B81CC:219), so off 0 = asset 0x1C */
    buf[0x0C + 0] = 10;                   /* w (advance, unused here) */
    buf[0x0C + 1] = 0;                    /* yoff */
    buf[0x0C + 2] = 10;                   /* tw */
    buf[0x0C + 3] = 3;                    /* th */
    put_be32(buf + 0x0C + 4, 0);          /* off */
    /* glyph 1 */
    buf[0x14 + 0] = 8;
    buf[0x14 + 1] = 0;
    buf[0x14 + 2] = 8;
    buf[0x14 + 3] = 2;
    put_be32(buf + 0x14 + 4, 48);         /* 3 rows x 16-byte stride */
    /* glyph 0 rows: 10 texel bytes, 6 pad bytes each */
    {
        int r, i;
        for (r = 0; r < 3; r++) {
            for (i = 0; i < 10; i++) {
                buf[0x1C + (size_t)r * 16 + (size_t)i] = (uint8_t)(r * 16 + i + 1);
            }
            for (i = 10; i < 16; i++) {
                buf[0x1C + (size_t)r * 16 + (size_t)i] = 0xEE;  /* padding */
            }
        }
        /* glyph 1 rows: 8 bytes, no padding */
        for (i = 0; i < 16; i++) {
            buf[0x1C + 48 + (size_t)i] = (uint8_t)(0x40 + i);
        }
    }
    return 0x1C + 48 + 16;
}

static void test_font_parse_and_glyph(void)
{
    uint8_t buf[256];
    size_t size = make_font(buf, sizeof(buf));
    UidFont f;
    uint8_t out[1024];
    int fmt = 0, siz = 0, w = 0, h = 0, entries = 0;
    uint32_t tlutOff = 1;
    int i, ok;

    begin_test();
    check(uid_font_parse(buf, size, &f) == UID_OK);
    check(f.glyphCount == 2);
    check(f.flags == 0x0100);
    check(f.pixelBase == 0x1Cu);
    /* Glyph 0: IA8, 10x3, the 6 pad bytes per row dropped. */
    check(uid_font_glyph(buf, size, &f, 0, &fmt, &siz, &w, &h, out, sizeof(out),
                         &tlutOff, &entries) == UID_OK);
    check(fmt == 3 && siz == 1);
    check(w == 10 && h == 3);
    ok = 1;
    for (i = 0; i < 30; i++) {
        if (out[i] != (uint8_t)(i / 10 * 16 + i % 10 + 1)) {
            ok = 0;
        }
    }
    check(ok);                       /* tight rows, in order, no padding */
    check(tlutOff == 0);             /* IA, not CI: no palette */
    /* Glyph 1: 8x2, already on the boundary. */
    check(uid_font_glyph(buf, size, &f, 1, &fmt, &siz, &w, &h, out, sizeof(out),
                         &tlutOff, &entries) == UID_OK);
    check(w == 8 && h == 2);
    ok = 1;
    for (i = 0; i < 16; i++) {
        if (out[i] != (uint8_t)(0x40 + i)) {
            ok = 0;
        }
    }
    check(ok);
    /* Out-of-range glyph: refused, nothing read. */
    memset(out, 0xAA, sizeof(out));
    check(uid_font_glyph(buf, size, &f, 2, &fmt, &siz, &w, &h, out, sizeof(out),
                         &tlutOff, &entries) == UID_ERR_TRUNC);
    check(uid_font_glyph(buf, size, &f, -1, &fmt, &siz, &w, &h, out, sizeof(out),
                         &tlutOff, &entries) == UID_ERR_TRUNC);
    check(out[0] == 0xAA);
    end_test("font: sheet parses, glyph rows come out unpadded, bad glyph refused");
}

/* A glyph whose pixels run past the asset must be refused, not read. */
static void test_font_glyph_out_of_range(void)
{
    uint8_t buf[256];
    size_t size = make_font(buf, sizeof(buf));
    UidFont f;
    uint8_t out[1024];
    int fmt, siz, w, h, entries;
    uint32_t tlutOff;

    begin_test();
    check(uid_font_parse(buf, size, &f) == UID_OK);
    /* Claim 200 rows for glyph 0: past the end of the asset. */
    buf[0x0C + 3] = 200;
    memset(out, 0xAA, sizeof(out));
    check(uid_font_glyph(buf, size, &f, 0, &fmt, &siz, &w, &h, out, sizeof(out),
                         &tlutOff, &entries) == UID_ERR_TRUNC);
    check(out[0] == 0xAA);
    end_test("font: a glyph past the end of the asset is refused");
}

/* --------------------------------------------------------------- reasons --- */

static void test_reason_names(void)
{
    begin_test();
    check_str("no-tile-size", uid_reason_name(UID_R_NO_TILE), "no-tile-size");
    check_str("unknown-format", uid_reason_name(UID_R_UNKNOWN_FORMAT),
              "unknown-format");
    check_str("glyph-unusable", uid_reason_name(UID_R_GLYPH), "glyph-unusable");
    check_str("out of range", uid_reason_name(UID_R_REASONS), "?");
    check_str("negative", uid_reason_name(-1), "?");
    end_test("census: reason names match the enum");
}

int main(void)
{
    test_sprite_parse();
    test_invalid_sprite_skipped();
    test_unknown_format();
    test_flag_map();
    test_font_parse_and_glyph();
    test_font_glyph_out_of_range();
    test_reason_names();

    printf("checks: %d, failures: %d\n", g_checks, g_failures);
    return g_failures == 0 ? 0 : 1;
}