/* test_material_tile: DEC-87, the two rules material_resolve_tile and the
 * decoder's G_LOADBLOCK handling rest on.
 *
 *   1. material_resolve_tile accepts a load tile whose fmt matches the render
 *      tile's, whatever its siz: the game loads CI textures through a 16-bit
 *      load tile (siz 2) and the render tile supplies the siz used for
 *      decoding (DEC-87).
 *   2. G_LOADBLOCK's dxt sets the tile's line field (bytes per row / 8), the
 *      inverse of gbi.h's CALC_DXT, because the SETTILE that precedes it
 *      leaves line 0 in the models that load with G_LOADBLOCK.
 */
#include "gbi_decode.h"
#include "material.h"
#include "texdec.h"

#include <stdio.h>
#include <string.h>

static int g_failures;
static int g_checks;

static int check(int ok, const char *what)
{
    ++g_checks;
    if (!ok) {
        ++g_failures;
        printf("FAIL %s\n", what);
    }
    return ok;
}

/* A decoder state with render tile 2 (fmt 2 siz 0, tmem 0) and a load tile 7
 * that writes tmem 0, so only the fmt/siz rule decides. */
static void make_state(GbiState *st)
{
    memset(st, 0, sizeof(*st));
    st->texOn = 1;
    st->texTile = 2;
    st->tile[2].fmt = 2;    /* CI4 render tile, as the mip template sets it */
    st->tile[2].siz = 0;
    st->tile[2].tmem = 0;
    st->tile[2].lrs = 124;  /* 32 texels */
    st->tile[2].lrt = 124;
    st->tile[7].fmt = 2;
    st->tile[7].siz = 2;    /* the asset's load tile says 16b, as in this ROM */
    st->tile[7].tmem = 0;
    st->texImageAddr[7] = 0x02000020u;
    st->texImagePhys[7] = 0x00000080u;
    st->loadKind[7] = 1;    /* G_LOADBLOCK */
}

static void test_resolve_tile(void)
{
    GbiState st;
    int tile = -1, src = -1, fb = -1, ok;

    /* siz differs (load tile 16b, render tile CI4): accepted, because only fmt
     * must agree; the render tile's siz is what decoding uses. */
    make_state(&st);
    ok = material_resolve_tile(&st, &tile, &src, &fb);
    check(ok == 1, "a load tile with a different siz is accepted");
    check(tile == 2 && src == 7 && fb == 0, "the render tile 2 samples load tile 7");

    /* siz agrees too: also accepted, and the render tile supplies the window. */
    st.tile[7].siz = 0;
    ok = material_resolve_tile(&st, &tile, &src, &fb);
    check(ok == 1, "a load tile with the same fmt and siz is accepted");
    check(tile == 2 && src == 7 && fb == 0, "the render tile 2 samples load tile 7");

    /* fmt differs: refused even when the siz agrees. */
    st.tile[7].fmt = 3;
    ok = material_resolve_tile(&st, &tile, &src, &fb);
    check(ok == 0, "a load tile with a different fmt is not accepted");

    /* tmem differs: no load writes the render tile's tmem. */
    make_state(&st);
    st.tile[7].siz = 0;
    st.tile[7].tmem = 256;
    ok = material_resolve_tile(&st, &tile, &src, &fb);
    check(ok == 0, "a load tile at another tmem address is not accepted");

    /* The render tile carries its own address: used as is. */
    make_state(&st);
    st.texImageAddr[2] = 0x02000020u;
    ok = material_resolve_tile(&st, &tile, &src, &fb);
    check(ok == 1 && tile == 2 && src == 2 && fb == 0,
          "a render tile with its own address is used directly");
}

/* ------------------------------------------------------- the decoder rule --- */

static uint8_t g_dl[8 * 8];

static void put(uint32_t at, uint32_t w0, uint32_t w1)
{
    g_dl[at + 0] = (uint8_t)(w0 >> 24);
    g_dl[at + 1] = (uint8_t)(w0 >> 16);
    g_dl[at + 2] = (uint8_t)(w0 >> 8);
    g_dl[at + 3] = (uint8_t)w0;
    g_dl[at + 4] = (uint8_t)(w1 >> 24);
    g_dl[at + 5] = (uint8_t)(w1 >> 16);
    g_dl[at + 6] = (uint8_t)(w1 >> 8);
    g_dl[at + 7] = (uint8_t)w1;
}

/* SETTIMG (fmt 2 siz 0, width 32), SETTILE tile 7 with line 0, LOADBLOCK
 * tile 7 with dxt, ENDDL. Returns the line the tile ends up with. */
static void on_command(void *user, uint8_t opcode, uint32_t w0, uint32_t w1,
                       const GbiState *st)
{
    (void)opcode; (void)w0; (void)w1;
    *(GbiState *)user = *st;
}

static int run_loadblock(unsigned dxt, GbiDecoder **outDec, GbiState *outSt)
{
    static GbiState seen;
    GbiCallbacks cb;
    GbiMemory mem;
    GbiDecoder *dec = gbi_create();

    memset(&seen, 0, sizeof(seen));
    memset(g_dl, 0, sizeof(g_dl));
    put(0, 0xFD000000u | (2u << 21) | (0u << 19) | 31u, 0x02000020u);
    put(8, 0xF5000000u | (2u << 21) | (0u << 19) | (0u << 9) | 0u, 7u << 24);
    put(16, 0xF3000000u, (7u << 24) | (383u << 12) | (dxt & 0xFFFu));
    put(24, 0xDF000000u, 0u);

    memset(&mem, 0, sizeof(mem));
    mem.ram = g_dl;
    mem.ramBase = 0;
    mem.ramSize = sizeof(g_dl);
    mem.segment[2] = 0;
    memset(&cb, 0, sizeof(cb));
    cb.user = &seen;
    cb.command = on_command;
    if (dec != NULL) {
        gbi_run(dec, &mem, 0, &cb);
    }
    if (outDec != NULL) *outDec = dec;
    else if (dec != NULL) gbi_destroy(dec);
    *outSt = seen;
    return seen.tile[7].line;
}

static void test_loadblock_line(void)
{
    GbiState st;
    int line;

    /* 32-wide CI4: 16 bytes per row = 2 64-bit words, CALC_DXT -> 1024. */
    line = run_loadblock(1024, NULL, &st);
    check(line == 2, "G_LOADBLOCK dxt 1024 sets line 2 (32-wide CI4)");

    /* 64-wide CI4: 32 bytes per row = 4 words, CALC_DXT -> 512. */
    line = run_loadblock(512, NULL, &st);
    check(line == 4, "G_LOADBLOCK dxt 512 sets line 4 (64-wide CI4)");

    /* 32-wide RGBA32: 128 bytes per row = 16 words, CALC_DXT -> 128. */
    line = run_loadblock(128, NULL, &st);
    check(line == 16, "G_LOADBLOCK dxt 128 sets line 16 (32-wide RGBA32)");

    /* dxt 0 is "no block": the SETTILE's line is left alone (0 here). */
    line = run_loadblock(0, NULL, &st);
    check(line == 0, "G_LOADBLOCK dxt 0 leaves the tile's line alone");

    /* The load also records its image address, kind, bounds, and the most recent
     * SETTIMG width used to calculate a source texel address. */
    line = run_loadblock(1024, NULL, &st);
    (void)line;
    check(st.texImageAddr[7] == 0x02000020u, "G_LOADBLOCK records the image address");
    check(st.loadKind[7] == 1, "G_LOADBLOCK is recorded as load kind 1");
    check(st.imageWidth == 32, "SETTIMG records texture image width");
    check(st.tile[7].uls == 0 && st.tile[7].ult == 0 &&
          st.tile[7].lrs == 383 && st.tile[7].lrt == 0,
          "G_LOADBLOCK records its load bounds on the tile");
}

/* ------------------------------------------------- segment-2 offsets (DEC-87) ---
 *
 * mat_source in tools/bt_view.c used to leave addrMode unset, so mat_offset
 * read it off the stack: the same key resolved as segment-2 or absolute
 * depending on the caller. Model 1949's palette (tlut 0x02000000, texBase
 * 0x60) then resolved to offset 0 through one path and to 96 (0x60 + 0x38)
 * through the other, and mat_offset's bounds check accepted or rejected the
 * key with it. These checks pin the contract the viewer depends on: a
 * segment-2 source resolves 0x02xxxxxx as segBase + low 24 bits. */
static void test_seg2_offsets(void)
{
    uint8_t ram[512];
    GbiMemory mem;
    BtMatSource src;
    BtMatKey k;

    memset(ram, 0, sizeof(ram));
    memset(&mem, 0, sizeof(mem));
    mem.ram = ram;
    mem.ramBase = 0;
    mem.ramSize = sizeof(ram);

    memset(&src, 0, sizeof(src));
    src.mem = &mem;
    src.segBase = 0x60;            /* 1949's texBase */
    src.dataSize = sizeof(ram);
    src.addrMode = BT_MAT_ADDR_SEG2;

    memset(&k, 0, sizeof(k));
    k.tlutAddr = 0x02000000u;
    check(material_palette_offset(&src, &k) == 96,
          "segment-2 palette 0x02000000 resolves to segBase (96)");

    k.texOn = 1;
    k.texAddr = 0x02000020u;
    k.fmt = 2;
    k.siz = 0;
    check(material_texture_offset(&src, &k) == 0x60 + 0x20,
          "segment-2 texels 0x02000020 resolve to segBase + 0x20");

    /* The other mode: an absolute address resolves through ramBase instead,
     * so the same key must not resolve the same way in both modes. */
    src.addrMode = BT_MAT_ADDR_ABSOLUTE;
    k.tlutAddr = 0x100u;
    check(material_palette_offset(&src, &k) == 0x100,
          "absolute mode resolves 0x100 as itself, not segBase + 0x100");
    k.tlutAddr = 0x02000100u;
    check(material_palette_offset(&src, &k) == 0,
          "absolute mode refuses a segment-2 address outside the image");

    /* A zeroed source is segment-2 (BT_MAT_ADDR_SEG2 == 0). */
    memset(&src, 0, sizeof(src));
    src.mem = &mem;
    src.segBase = 0x60;
    src.dataSize = sizeof(ram);
    k.tlutAddr = 0x02000000u;
    check(material_palette_offset(&src, &k) == 96,
          "a zeroed addrMode behaves as segment-2");
}

/* DEC-130: 8-bit CI with the TLUT off reads as I8 (GLideN64 Textures.cpp:533,
 * tlp[G_TT_NONE][8b][CI] = GetI8_RGBA8888). The intro's mask is a CI8 colour
 * image filled with 0xFF and drawn back with alpha (1 - TEXEL0) * PRIM; the
 * palette RAM below holds alpha-0 entries, so a palette decode makes every
 * texel transparent (the dark panel) while I8 makes it alpha 255. */
static void test_ci8_without_tlut(void)
{
    static uint8_t ram[1024];
    GbiMemory mem;
    BtMatSource src;
    BtMatKey k;
    int ok = 0, below = -1, total = -1, rc;

    memset(ram, 0, sizeof(ram));
    memset(ram + 0x100, 0xFF, 16 * 4);   /* 16x4 CI8 texels, all index 0xFF */
    /* ram + 0x200: a 256-entry RGBA16 TLUT of zeros (alpha bit clear). */
    memset(&mem, 0, sizeof(mem));
    mem.ram = ram;
    mem.ramBase = 0x80000000u;
    mem.ramSize = sizeof(ram);
    memset(&src, 0, sizeof(src));
    src.mem = &mem;
    src.dataSize = sizeof(ram);
    src.addrMode = BT_MAT_ADDR_ABSOLUTE;

    memset(&k, 0, sizeof(k));
    k.texOn = 1;
    k.fmt = 2;                 /* G_IM_FMT_CI */
    k.siz = 1;                 /* G_IM_SIZ_8b */
    k.texAddr = 0x00000100u;
    k.tlutAddr = 0x00000200u;
    k.lrs = (16 - 1) << 2;
    k.lrt = (4 - 1) << 2;

    k.tlutMode = 0;            /* G_TT_NONE */
    check(material_key_format(&k, &ok) == (int)TD_I8 && ok,
          "CI8 with the TLUT off decodes as I8");
    rc = material_texture_alpha_stats(&src, &k, 128, &below, &total);
    check(rc == 0 && total == 64 && below == 0,
          "CI8 0xFF with the TLUT off is opaque (I8), not the palette's alpha");

    k.tlutMode = 2;            /* G_TT_RGBA16 */
    check(material_key_format(&k, &ok) == (int)TD_CI8 && ok,
          "CI8 with an RGBA16 TLUT keeps the palette");
    rc = material_texture_alpha_stats(&src, &k, 128, &below, &total);
    check(rc == 0 && total == 64 && below == 64,
          "CI8 with the TLUT on reads the palette's alpha");

    k.siz = 0;                 /* CI4 without TLUT keeps its palette decode */
    k.tlutMode = 0;
    check(material_key_format(&k, &ok) == (int)TD_CI4 && ok,
          "CI4 keeps the CI4 decode");
}

int main(void)
{
    test_resolve_tile();
    test_loadblock_line();
    test_seg2_offsets();
    test_ci8_without_tlut();

    printf("%s: %d check(s), %d failure(s)\n",
           g_failures == 0 ? "PASS" : "FAIL", g_checks, g_failures);
    return g_failures == 0 ? 0 : 1;
}
