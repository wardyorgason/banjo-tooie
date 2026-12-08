/* test_tex1: DEC-132, the TEXEL1 tile.
 *
 * GLideN64 binds tile (tile + 1) & 7 as TEXEL1 (gSP.cpp:1807-1808,
 * gDP.cpp:899-900) and reads it from TMEM. bt kept one image address per
 * LOAD tile, so when the game loads two images through tile 7 (the intro
 * story text: a 32x32 RGBA16 gradient for tile 1, then each IA8 glyph for
 * tile 0) only the glyph was left and TEXEL1 fell back to TEXEL0. These
 * checks run the intro's command sequence through the decoder and require:
 *
 *   1. the decoder's TMEM load map resolves tile 1 to the gradient image and
 *      tile 0 to the glyph (gbi_tmem_source);
 *   2. material_tex1_key gives the TEXEL0*TEXEL1 combiner a tex1 at the
 *      gradient, with tile 1's own size and clamp;
 *   3. the game's mip template (one CI4 LOADBLOCK, tiles 2..4 interleaved in
 *      TMEM) chains tiles 3 and 4 for the LOD combiner, each at its TMEM
 *      offset with a line * 8 byte row stride;
 *   4. the combiner and shift-scale helpers follow GLideN64.
 */
#include "gbi_decode.h"
#include "material.h"

#include <stdio.h>
#include <string.h>

static int g_failures;
static int g_checks;

static void check(int ok, const char *what)
{
    ++g_checks;
    if (!ok) {
        ++g_failures;
        printf("FAIL %s\n", what);
    }
}

static uint8_t g_ram[0x4000];

static void put(uint32_t at, uint32_t w0, uint32_t w1)
{
    g_ram[at + 0] = (uint8_t)(w0 >> 24);
    g_ram[at + 1] = (uint8_t)(w0 >> 16);
    g_ram[at + 2] = (uint8_t)(w0 >> 8);
    g_ram[at + 3] = (uint8_t)w0;
    g_ram[at + 4] = (uint8_t)(w1 >> 24);
    g_ram[at + 5] = (uint8_t)(w1 >> 16);
    g_ram[at + 6] = (uint8_t)(w1 >> 8);
    g_ram[at + 7] = (uint8_t)w1;
}

static GbiState g_seen;

static void on_command(void *user, uint8_t opcode, uint32_t w0, uint32_t w1,
                       const GbiState *st)
{
    (void)user; (void)opcode; (void)w0; (void)w1;
    g_seen = *st;       /* the state each command sees; the last is a no-op */
}

static void run_list(void)
{
    GbiCallbacks cb;
    GbiMemory mem;
    GbiDecoder *dec = gbi_create();

    memset(&g_seen, 0, sizeof(g_seen));
    memset(&mem, 0, sizeof(mem));
    mem.ram = g_ram;
    mem.ramBase = 0;
    mem.ramSize = sizeof(g_ram);
    memset(&cb, 0, sizeof(cb));
    cb.command = on_command;
    if (dec != NULL) {
        gbi_run(dec, &mem, 0, &cb);
        gbi_destroy(dec);
    }
}

#define GRADIENT 0x1000u
#define GLYPH    0x2000u
#define MIPBASE  0x3000u

/* The intro story text (cap_40957), addresses moved into the test RAM. */
static void test_story_text(void)
{
    uint32_t at = 0, phys = 0, raw = 0;
    int rowBytes = -1, ok;
    BtMatKey k;

    memset(g_ram, 0, sizeof(g_ram));
    put(at, 0xFD100000u, GRADIENT); at += 8;   /* SETTIMG RGBA16 */
    put(at, 0xF5100100u, 0x07094250u); at += 8;  /* tile 7, tmem 0x100 */
    put(at, 0xF3000000u, 0x073FF100u); at += 8;  /* LOADBLOCK 1024 texels */
    put(at, 0xF5101100u, 0x01094250u); at += 8;  /* tile 1 RGBA16 line 8, clamp, mask 5 */
    put(at, 0xF2000000u, 0x0107C07Cu); at += 8;  /* tile 1 32x32 */
    put(at, 0xFD680017u, GLYPH); at += 8;      /* SETTIMG IA8 width 24 */
    put(at, 0xF5680600u, 0x07080200u); at += 8;  /* tile 7 IA8 line 3, tmem 0 */
    put(at, 0xF4000000u, 0x0705C05Cu); at += 8;  /* LOADTILE 24x24 */
    put(at, 0xF5680600u, 0x00080200u); at += 8;  /* tile 0 */
    put(at, 0xF2000000u, 0x0005C05Cu); at += 8;  /* tile 0 24x24 */
    put(at, 0xE7000000u, 0u); at += 8;          /* G_RDPPIPESYNC: sees it all */
    put(at, 0xDF000000u, 0u);
    run_list();

    check(g_seen.texImagePhys[7] == GLYPH,
          "the load tile keeps only the last image (the glyph)");
    ok = gbi_tmem_source(&g_seen, 1, &phys, &raw, &rowBytes);
    check(ok == 1 && phys == GRADIENT && raw == GRADIENT,
          "tile 1 resolves through TMEM 0x100 to the gradient image");
    check(rowBytes == 64, "tile 1 rows are line 8 * 8 = 64 bytes apart");
    ok = gbi_tmem_source(&g_seen, 0, &phys, &raw, &rowBytes);
    check(ok == 1 && phys == GLYPH && rowBytes == 24,
          "tile 0 resolves through TMEM 0 to the glyph, image rows 24 bytes");

    memset(&k, 0, sizeof(k));
    k.texOn = 1;
    k.tile = 0;
    k.combine[0] = 0xFC117E03u;   /* TEXEL0 * TEXEL1, then COMBINED * PRIM */
    k.combine[1] = 0xFF0FF3FFu;
    k.omH = 0x00902C00u;          /* 2-cycle */
    ok = material_tex1_key(&g_seen, 0, &k);
    check(ok == 1 && k.tex1On == 1, "the TEXEL1 combiner gets a tex1");
    check(k.tex1Addr == GRADIENT, "tex1 is the gradient, not the glyph");
    check(k.tex1Fmt == 0 && k.tex1Siz == 2, "tex1 is RGBA16");
    check(material_texel_dim(k.tex1Uls, k.tex1Lrs) == 32 &&
          material_texel_dim(k.tex1Ult, k.tex1Lrt) == 32, "tex1 is 32x32");
    check(k.tex1Cms == 2 && k.tex1MaskS == 5, "tex1 keeps tile 1's clamp and mask");
    check(k.tex1RowBytes == 0, "packed tile-1 rows need no stride");
    check(k.tex1Levels == 1 && k.tex1Lod == 0, "no LOD for this combiner");

    /* A combiner without TEXEL1 gets none. */
    k.combine[0] = 0xFC129804u;
    k.combine[1] = 0x3F15FFFFu;
    ok = material_tex1_key(&g_seen, 0, &k);
    check(ok == 0 && k.tex1On == 0 && k.tex1Addr == 0,
          "a combiner that reads no TEXEL1 gets no tex1");
}

/* The game's mip template: one CI4 LOADBLOCK at tmem 0, tile 2 32x32 line 2,
 * tile 3 16x16 at tmem 0x40, tile 4 8x8 at tmem 0x41, both line 2. */
static void test_mip_chain(void)
{
    uint32_t at = 0;
    int ok;
    BtMatKey k;

    memset(g_ram, 0, sizeof(g_ram));
    put(at, 0xFD100000u, MIPBASE); at += 8;            /* SETTIMG, 16-bit load */
    put(at, 0xF5100000u, 0x07000000u); at += 8;         /* tile 7, tmem 0 */
    put(at, 0xF3000000u, 0x0717F400u); at += 8;         /* LOADBLOCK, dxt 0x400 */
    put(at, 0xF5400400u, 0x02094250u); at += 8;         /* tile 2 CI4 line 2, tmem 0 */
    put(at, 0xF2000000u, 0x0207C07Cu); at += 8;         /* 32x32 */
    put(at, 0xF5400440u, 0x03010441u); at += 8;         /* tile 3 CI4 line 2, tmem 0x40 */
    put(at, 0xF2000000u, 0x0303C03Cu); at += 8;         /* 16x16 */
    put(at, 0xF5400441u, 0x0400C832u); at += 8;         /* tile 4 CI4 line 2, tmem 0x41 */
    put(at, 0xF2000000u, 0x0401C01Cu); at += 8;         /* 8x8 */
    put(at, 0xD7001202u, 0x80008000u); at += 8;         /* G_TEXTURE tile 2, level 2 */
    put(at, 0xE7000000u, 0u); at += 8;          /* G_RDPPIPESYNC: sees it all */
    put(at, 0xDF000000u, 0u);
    run_list();

    check(g_seen.texTile == 2 && g_seen.texLevels == 2, "G_TEXTURE tile 2, level 2");
    memset(&k, 0, sizeof(k));
    k.texOn = 1;
    k.tile = 2;
    k.combine[0] = 0xFC269804u;   /* lerp(TEXEL0, TEXEL1, LOD_FRACTION) */
    k.combine[1] = 0x1F14FFFFu;
    k.omH = 0x0099AC00u;          /* 2-cycle, G_TL_LOD, G_TD_CLAMP */
    ok = material_tex1_key(&g_seen, 2, &k);
    check(ok == 1 && k.tex1On == 1, "the mip combiner gets a tex1");
    check(k.tex1Addr == MIPBASE + 0x200u, "tex1 is tile 3, 0x40 words into the block");
    check(k.tex1RowBytes == 16, "tile 3 rows are line 2 * 8 = 16 bytes apart");
    check(k.tex1Lod == 1 && k.tex1TileLod == 1 && k.tex1MaxTile == 2,
          "LOD on, G_TL_LOD tile selection, uMaxTile = level 2");
    check(k.tex1Levels == 2, "tex1 chains tiles 3 and 4");
    check(k.tex1LvAddr[0] == MIPBASE + 0x208u && k.tex1LvRow[0] == 16,
          "tile 4 starts at word 0x41 with a 16-byte row stride");
    check(k.tex1ShiftS == 1 && k.tex1ShiftT == 1, "tile 3 keeps its shift");
}

static void test_helpers(void)
{
    const uint32_t story[2] = { 0xFC117E03u, 0xFF0FF3FFu };
    const uint32_t mip[2] = { 0xFC269804u, 0x1F14FFFFu };
    const uint32_t texPrimEnv[2] = { 0xFC129804u, 0x3F15FFFFu };

    check(material_combiner_uses_texel1(story, 1u) == 1, "story text reads TEXEL1");
    check(material_combiner_uses_texel1(mip, 1u) == 1, "mip lerp reads TEXEL1");
    check(material_combiner_uses_texel1(texPrimEnv, 1u) == 0,
          "TEX_PRIM_ENV reads no TEXEL1");
    check(material_combiner_uses_texel1(story, 2u) == 0, "COPY reads no combiner");
    check(material_combiner_uses_lod(mip, 1u) == 1, "mip lerp reads LOD_FRACTION");
    check(material_combiner_uses_lod(story, 1u) == 0, "story text reads no LOD");
    check(material_shift_scale(0) == 1.0f, "shift 0 = 1");
    check(material_shift_scale(1) == 0.5f, "shift 1 = 1/2");
    check(material_shift_scale(10) == 1.0f / 1024.0f, "shift 10 = 1/1024");
    check(material_shift_scale(15) == 2.0f, "shift 15 = 2");
    check(material_shift_scale(11) == 32.0f, "shift 11 = 32");
}

int main(void)
{
    test_story_text();
    test_mip_chain();
    test_helpers();
    printf("test_tex1: %d checks, %d failures\n", g_checks, g_failures);
    return g_failures ? 1 : 0;
}
