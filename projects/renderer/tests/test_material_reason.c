/* test_material_reason: DEC-87, the material trace's two pure helpers.
 *
 *   material_combiner_uses_texel: the eight named model combiners in
 *     material_combiner, and a few other pairs, must agree with whether the
 *     F3DEX2 colour/alpha muxes select TEXEL0/TEXEL1.
 *   material_get_texture_reason: every early return reports its
 *     BT_TEXREASON_*, so the viewer's census can name why a texture is
 *     missing. Uses an in-memory GbiMemory, so no GL is needed.
 */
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

/* The eight pairs in material_combiner (src/material.c), with whether each
 * reads a texel. SHADE_PRIM_ENV is pure vertex colour; the rest sample TEXEL0
 * or TEXEL1. */
static void test_combiner_uses_texel(void)
{
    static const struct {
        uint32_t w0, w1;
        const char *name;
        int texel;
    } t[] = {
        { 0xFC129804u, 0x3F15FFFFu, "TEX_PRIM_ENV", 1 },
        { 0xFC62FE04u, 0x3F15F9FFu, "SHADE_PRIM_ENV", 0 },
        { 0xFC269804u, 0x1F14FFFFu, "MIP_LERP", 1 },
        { 0xFC129604u, 0x3F15FFFFu, "TEX_PRIM_ENV_PRIM_A", 1 },
        { 0xFC1299FFu, 0x3F15FE3Fu, "TEX_PRIM_ENV_ALT", 1 },
        { 0xFC219804u, 0x1F14FFFFu, "TEX1_PRIM_LERP", 1 },
        { 0xFC62FE04u, 0x3F15F7FFu, "SHADE_PRIM_ENV_PRIM_A", 0 },
        { 0xFC269604u, 0x1F14FFFFu, "MIP_LERP_PRIM_A", 1 }
    };
    size_t i;

    for (i = 0; i < sizeof(t) / sizeof(t[0]); i++) {
        uint32_t c[2];
        char msg[96];
        int got;

        c[0] = t[i].w0;
        c[1] = t[i].w1;
        got = material_combiner_uses_texel(c);
        snprintf(msg, sizeof(msg), "combiner %s (%08x/%08x) texel=%d want %d",
                 t[i].name, (unsigned)t[i].w0, (unsigned)t[i].w1, got, t[i].texel);
        check(got == t[i].texel, msg);
        /* The table's name must be the one material_combiner gives. */
        {
            BtMatKey k;
            memset(&k, 0, sizeof(k));
            k.combine[0] = t[i].w0;
            k.combine[1] = t[i].w1;
            check(material_combiner(&k) != BT_CC_CUSTOM ||
                  i >= 8, msg);   /* every pair above is in the table */
        }
    }

    /* Two pairs outside the table: a plain 1-cycle texture combine, and a
     * fill combine (G_CC_PRIMITIVE / G_AC_THRESHOLD) that reads no texel. */
    {
        uint32_t tex[2] = { 0xFC127E24u, 0xFFFFF3F9u }; /* TEXEL0 * SHADE */
        uint32_t fill[2] = { 0xFCFFFFFFu, 0xFFFE793Cu }; /* PRIMITIVE, no texel */
        check(material_combiner_uses_texel(tex), "1-cycle texel combine reads a texel");
        check(!material_combiner_uses_texel(fill), "fill combine reads no texel");
    }
}

/* A small big-endian RAM image: a 16-entry RGBA16 palette at 0x100 and the
 * CI4 texel data at 0x20, both well inside the image. The palette is not at 0:
 * material.c treats a zero offset as "no palette", the same as an absent one. */
static uint8_t g_ram[0x400];

static void setup_ram(void)
{
    int i;

    memset(g_ram, 0, sizeof(g_ram));
    /* 16 RGBA16 palette entries: 0xF801 = red opaque, others distinct. */
    for (i = 0; i < 16; i++) {
        g_ram[0x100 + i * 2 + 0] = (uint8_t)(0xF8u);
        g_ram[0x100 + i * 2 + 1] = (uint8_t)(0x01u | (i << 1));
    }
    /* CI4 texels at 0x20: 8 bytes = 16 indices. */
    for (i = 0; i < 16; i++) {
        g_ram[0x20 + i / 2] = (uint8_t)((g_ram[0x20 + i / 2] & 0x0F) |
                                        ((i & 0x0F) << 4));
    }
}

static void make_source(BtMatSource *src, GbiMemory *mem)
{
    memset(mem, 0, sizeof(*mem));
    mem->ram = g_ram;
    mem->ramBase = 0;
    mem->ramSize = sizeof(g_ram);
    mem->wordSwapped = 0;
    memset(src, 0, sizeof(*src));
    src->mem = mem;
    src->segBase = 0;
    src->dataSize = sizeof(g_ram);
    src->addrMode = BT_MAT_ADDR_SEG2;
}

static void test_reasons(void)
{
    BtMatSource src;
    GbiMemory mem;
    BtTexCache cache;
    BtMatKey k;
    BtTex pal;
    int cut = 0, reason = -1;

    setup_ram();
    make_source(&src, &mem);

    /* off: G_TEXTURE off, and an address of 0. */
    memset(&cache, 0, sizeof(cache));
    memset(&k, 0, sizeof(k));
    k.texOn = 0;
    k.texAddr = 0x02000020u;
    pal = material_get_texture_reason(&cache, &src, &k, &pal, &cut, &reason);
    check(pal.id == 0 && reason == BT_TEXREASON_OFF, "G_TEXTURE off reports off");

    k.texOn = 1;
    k.texAddr = 0;
    reason = -1;
    pal = material_get_texture_reason(&cache, &src, &k, &pal, &cut, &reason);
    check(pal.id == 0 && reason == BT_TEXREASON_OFF, "no image address reports off");

    /* addr: not a segment-2 address in the viewer's mode. */
    k.texAddr = 0x80000020u;
    reason = -1;
    pal = material_get_texture_reason(&cache, &src, &k, &pal, &cut, &reason);
    check(pal.id == 0 && reason == BT_TEXREASON_ADDR, "non-segment-2 address reports addr");

    /* addr: segment 2, but past the image. */
    k.texAddr = 0x02000FF0u;
    reason = -1;
    pal = material_get_texture_reason(&cache, &src, &k, &pal, &cut, &reason);
    check(pal.id == 0 && reason == BT_TEXREASON_ADDR, "address past the image reports addr");

    /* format: fmt 1 (YUV) and siz 2 are not a pair texdec decodes. */
    k.texAddr = 0x02000020u;
    k.fmt = 1;
    k.siz = 0;
    reason = -1;
    pal = material_get_texture_reason(&cache, &src, &k, &pal, &cut, &reason);
    check(pal.id == 0 && reason == BT_TEXREASON_FORMAT, "fmt 1 reports format");
    k.fmt = 0;
    k.siz = 0;   /* RGBA siz 0 is not a texdec format */
    reason = -1;
    pal = material_get_texture_reason(&cache, &src, &k, &pal, &cut, &reason);
    check(pal.id == 0 && reason == BT_TEXREASON_FORMAT, "RGBA siz 0 reports format");

    /* ci-no-tlut: a CI4 texture with no palette. */
    k.fmt = 2;
    k.siz = 0;
    k.uls = 0; k.ult = 0;
    k.lrs = (4 - 1) << 2;   /* 4x4 */
    k.lrt = (4 - 1) << 2;
    k.tlutAddr = 0;
    reason = -1;
    pal = material_get_texture_reason(&cache, &src, &k, &pal, &cut, &reason);
    check(pal.id == 0 && reason == BT_TEXREASON_CI_TLUT, "CI4 without a palette reports ci-no-tlut");

    /* tlut-addr: the palette is outside the image. */
    k.tlutAddr = 0x02000FF0u;
    reason = -1;
    pal = material_get_texture_reason(&cache, &src, &k, &pal, &cut, &reason);
    check(pal.id == 0 && reason == BT_TEXREASON_TLUT_ADDR,
          "palette outside the image reports tlut-addr");

    /* A good CI4 key is not counted as a failure: the reason is ok. The
     * decode needs GL (bt_tex_create), so only run this check when the test
     * is built without a backend; the reason is still ok on the CPU path. */
    k.tlutAddr = 0x02000100u;
    k.tlutCount = 16;
    k.tlutMode = 2;
    reason = -1;
    (void)material_get_texture_reason(&cache, &src, &k, &pal, &cut, &reason);
    check(reason == BT_TEXREASON_OK || reason == BT_TEXREASON_GPU,
          "a decodable CI4 key reports ok (or gpu without a backend)");
}

/* DEC-118: the game installs the model's texture table in segments 13, 14 and
 * 15 as well as 2 (func_800DE498 writes gSPSegment for 0xDB060034/38/3C), all
 * at texBase. 2190 uses only 0xD/0xE/0xF; before DEC-118 every one of its
 * textures was reported "addr". Segment 0x5 (and any other non-texture
 * segment) must still be rejected. */
static void test_texture_segments(void)
{
    BtMatSource src;
    GbiMemory mem;
    BtTexCache cache;
    BtMatKey k;
    BtTex pal;
    int cut = 0, reason = -1;

    setup_ram();
    make_source(&src, &mem);

    memset(&k, 0, sizeof(k));
    k.texOn = 1;
    k.fmt = 2;              /* CI4 texels at 0x20 */
    k.siz = 0;
    k.uls = 0; k.ult = 0;
    k.lrs = (4 - 1) << 2;   /* 4x4 */
    k.lrt = (4 - 1) << 2;
    k.tlutAddr = 0x02000100u;
    k.tlutCount = 16;
    k.tlutMode = 2;

    /* Segment 0xF resolves like segment 2: same low 24 bits, same offset. */
    k.texAddr = 0x0F000020u;
    check(material_texture_offset(&src, &k) == 0x20u,
          "segment 0xF resolves to texBase + low 24 bits");
    memset(&cache, 0, sizeof(cache));
    pal = material_get_texture_reason(&cache, &src, &k, &pal, &cut, &reason);
    check(reason == BT_TEXREASON_OK || reason == BT_TEXREASON_GPU,
          "segment 0xF texture reports ok (or gpu without a backend)");

    /* Segment 0xD, the same. */
    k.texAddr = 0x0D000020u;
    check(material_texture_offset(&src, &k) == 0x20u,
          "segment 0xD resolves to texBase + low 24 bits");
    memset(&cache, 0, sizeof(cache));
    reason = -1;
    pal = material_get_texture_reason(&cache, &src, &k, &pal, &cut, &reason);
    check(reason == BT_TEXREASON_OK || reason == BT_TEXREASON_GPU,
          "segment 0xD texture reports ok (or gpu without a backend)");

    /* Segment 0x5 is not a texture segment: rejected. */
    k.texAddr = 0x05000020u;
    check(material_texture_offset(&src, &k) == 0u,
          "segment 0x5 is not a texture segment");
    memset(&cache, 0, sizeof(cache));
    reason = -1;
    pal = material_get_texture_reason(&cache, &src, &k, &pal, &cut, &reason);
    check(pal.id == 0 && reason == BT_TEXREASON_ADDR,
          "segment 0x5 texture reports addr");
}

/* DEC-118: the cut-out rule. GLideN64 discards a texel only when CVG_X_ALPHA
 * is set (glsl_CombinerProgramBuilder.cpp:290: "if (uCvgXAlpha != 0 && alpha2 <
 * 0.125) discard"), so ALPHA_CVG_SEL alone must not cut out. 0x0C192078 (the
 * game's zbuffered ALPHA_CVG_SEL mode, bits 0x1000 clear) is opaque; setting
 * CVG_X_ALPHA (0x0C193078) cuts out at 0.125 (alphaRef 0x20). */
static void test_cvg_alpha_cutout(void)
{
    BtMatKey k;
    int ref = -1, bl = -1;

    memset(&k, 0, sizeof(k));
    k.omL = 0x0C192078u;      /* Z_CMP|Z_UPD|ALPHA_CVG_SEL, no CVG_X_ALPHA */
    check(material_render_class(&k, &ref, &bl) != RM_CUTOUT,
          "cvg-alpha 0x0C192078 (ALPHA_CVG_SEL only) is not cut-out");
    check(ref == 0, "cvg-alpha 0x0C192078 has no alpha reference");

    k.omL = 0x0C193078u;      /* the same with CVG_X_ALPHA set */
    ref = -1; bl = -1;
    check(material_render_class(&k, &ref, &bl) == RM_CUTOUT,
          "cvg-alpha 0x0C193078 (CVG_X_ALPHA|ALPHA_CVG_SEL) is cut-out");
    check(ref == 0, "cvg-alpha 0x0C193078 cuts at the 0.125 default, not the blend alpha");

    /* material_build turns the class into a blend and a reference: the cut-out
     * case is an alpha test at 0x20 (0.125), the ALPHA_CVG_SEL-only case an
     * opaque write. material_class_for demotes a cut-out class whose texture
     * has no holes (cutoutMask 0) to opaque, so the cut-out build is checked
     * with a cut-out mask, as a textured surface that needs it has. */
    {
        BtMaterialDesc d;
        BtTex noTex = { 0 };

        memset(&k, 0, sizeof(k));
        k.omL = 0x0C192078u;
        memset(&d, 0, sizeof(d));
        material_build(&d, &k, noTex, noTex, 0);
        check(d.blend == BT_BLEND_OPAQUE && d.alphaRef == 0,
              "cvg-alpha 0x0C192078 builds an opaque material");

        k.omL = 0x0C193078u;
        memset(&d, 0, sizeof(d));
        material_build(&d, &k, noTex, noTex, 0);
        check(d.blend == BT_BLEND_OPAQUE && d.alphaRef == 0,
              "cvg-alpha 0x0C193078 with a hole-free texture is demoted to opaque");
        memset(&d, 0, sizeof(d));
        material_build(&d, &k, noTex, noTex, 1);
        check(d.blend == BT_BLEND_ALPHATEST && d.alphaRef == 0x20,
              "cvg-alpha 0x0C193078 builds an alpha test at 0x20 (0.125)");
    }
}

/* DEC-126: material_z_compare mirrors GLideN64's isDepthCompareEnabled
 * (gDP.cpp:41-45). Model 1702's group 0 draws with Z_CMP set but G_ZBUFFER
 * clear (geometryMode 0x00200004, othermodeL 0x0C192078, othermodeH
 * 0x00100000 = 2 cycles): side A runs no depth test and keeps the display
 * list's draw order; bt used to depth-arbitrate anyway, so later-drawn white
 * faces held pixels side A painted over. */
static void test_z_compare_gate(void)
{
    BtMatKey k;
    BtMaterialDesc d;
    BtTex noTex = { 0 };

    memset(&k, 0, sizeof(k));
    k.omH = 0x00100000u;             /* cycle type 1 = G_CYC_2CYCLE */
    k.omL = 0x0C192078u;             /* Z_CMP|Z_UPD, ZSRCSEL = ZS_PIXEL */
    k.geomode = 0x00200004u;         /* G_SHADE|G_CLIPPING, no G_ZBUFFER */
    check(material_z_compare(&k) == 0,
          "Z_CMP without G_ZBUFFER runs no depth test (GLideN64 gDP.cpp:41-45)");
    memset(&d, 0, sizeof(d));
    material_build(&d, &k, noTex, noTex, 0);
    check(d.zTest == 0 && d.zWrite == 0,
          "1702 group 0 (no G_ZBUFFER) builds zTest=0 zWrite=0");

    k.geomode |= 1u;                 /* G_ZBUFFER set */
    check(material_z_compare(&k) == 1,
          "Z_CMP with G_ZBUFFER runs the depth test");
    memset(&d, 0, sizeof(d));
    material_build(&d, &k, noTex, noTex, 0);
    check(d.zTest == 1 && d.zWrite == 1,
          "G_ZBUFFER with Z_CMP|Z_UPD builds zTest=1 zWrite=1");

    k.geomode &= ~1u;
    k.omL |= 0x00000004u;            /* G_MDSFT_ZSRCSEL = G_ZS_PRIM */
    check(material_z_compare(&k) == 1,
          "ZS_PRIM depth source runs the depth test without G_ZBUFFER");

    k.omL = 0x0C192070u;             /* Z_UPD but no Z_CMP */
    check(material_z_compare(&k) == 0,
          "Z_UPD without Z_CMP runs no depth test");

    k.omL = 0x0C192078u;
    k.geomode |= 1u;
    k.omH = 0x00200000u;             /* cycle type 2 = G_CYC_COPY */
    check(material_z_compare(&k) == 0,
          "COPY cycle runs no depth test (cycleType > G_CYC_2CYCLE)");
    k.omH = 0x00300000u;             /* cycle type 3 = G_CYC_FILL */
    check(material_z_compare(&k) == 0,
          "FILL cycle runs no depth test (cycleType > G_CYC_2CYCLE)");
}

/* DEC-129: the depth compare function follows GLideN64's _updateDepthCompare
 * (GraphicsDrawer.cpp:118-138): ZMODE_OPA and ZMODE_XLU test LESS, ZMODE_INTER
 * and ZMODE_DEC test LEQUAL. Model 1819's two-sided billboard draws its front
 * and then its back face over the same three vertices with 0x0C184270
 * (ZMODE_OPA); with LEQUAL the darker back face won. */
static void test_z_less(void)
{
    BtMatKey k;
    BtMaterialDesc d;
    BtTex noTex = { 0 };

    memset(&k, 0, sizeof(k));
    k.omH = 0x00100000u;
    k.geomode = 0x00200005u;         /* 1819: G_ZBUFFER|G_SHADE|G_CLIPPING */
    k.omL = 0x0C184270u;             /* 1819: ZMODE_OPA, Z_CMP|Z_UPD, FORCE_BL */
    check(material_z_less(&k) == 1, "ZMODE_OPA tests LESS (1819)");
    memset(&d, 0, sizeof(d));
    material_build(&d, &k, noTex, noTex, 0);
    check(d.zTest == 1 && d.zLess == 1, "1819 builds zTest=1 zLess=1");

    k.omL = (0x0C184270u & ~0x00000C00u) | 0x00000800u;   /* ZMODE_XLU */
    check(material_z_less(&k) == 1, "ZMODE_XLU tests LESS");
    k.omL = (0x0C184270u & ~0x00000C00u) | 0x00000400u;   /* ZMODE_INTER */
    check(material_z_less(&k) == 0, "ZMODE_INTER tests LEQUAL");
    k.omL = 0x0C184270u | 0x00000C00u;                    /* ZMODE_DEC */
    check(material_z_less(&k) == 0, "ZMODE_DEC tests LEQUAL");
    memset(&d, 0, sizeof(d));
    material_build(&d, &k, noTex, noTex, 0);
    check(d.zLess == 0, "a decal builds zLess=0");

    k.omL = 0x0C184270u | 0x00000004u;                    /* G_ZS_PRIM */
    k.primDepth = 1.0f;
    check(material_z_less(&k) == 0, "ZS_PRIM at depth 1.0 tests LEQUAL (\"Max\")");
    k.primDepth = 0.5f;
    check(material_z_less(&k) == 1, "ZS_PRIM below 1.0 tests LESS");
}

/* DEC-125: the fading N64 logo draws with othermodeL 0x0C1841F8 (FORCE_BL,
 * IM_RD, Z_CMP|Z_UPD, AA, cycle 2 = IN*A + MEM*(1-A)) and G_ZBUFFER set.
 * GLideN64 writes depth for it (GraphicsDrawer.cpp:106-109: depth mask =
 * depthUpdate, blend not checked), so the nearer faces hide the farther ones
 * drawn later. bt used to drop the write for every translucent draw. */
static void test_xlu_depth_update(void)
{
    BtMatKey k;
    BtMaterialDesc d;
    BtTex noTex = { 0 };

    memset(&k, 0, sizeof(k));
    k.omH = 0x0098AC00u;             /* 2 cycles, as captured */
    k.omL = 0x0C1841F8u;
    k.geomode = 0x00000001u;         /* G_ZBUFFER */
    memset(&d, 0, sizeof(d));
    material_build(&d, &k, noTex, noTex, 0);
    check(d.blend == BT_BLEND_ALPHA,
          "N64 logo fade 0x0C1841F8 builds an alpha-blended material");
    check(d.zTest == 1 && d.zWrite == 1,
          "translucent Z_CMP|Z_UPD writes depth (GraphicsDrawer.cpp:106-109)");

    k.omL = 0x0C184250u;             /* the logo's second pass: Z_CMP only */
    memset(&d, 0, sizeof(d));
    material_build(&d, &k, noTex, noTex, 0);
    check(d.zTest == 1 && d.zWrite == 0,
          "translucent Z_CMP without Z_UPD tests but does not write depth");

    /* The intro lattice: 0x0C184271 = the same blender, Z_CMP|Z_UPD and
     * G_AC_THRESHOLD, blend colour 0x00000080. GLideN64 alpha-tests it at the
     * blend alpha (glsl_CombinerProgramUniformFactoryCommon.cpp:446-448). bt
     * keeps the test but writes no depth for it (material.c, DEC-125 limit). */
    k.omH = 0x0099AC00u;
    k.omL = 0x0C184271u;
    k.blend[3] = 0x80;
    memset(&d, 0, sizeof(d));
    material_build(&d, &k, noTex, noTex, 0);
    check(d.blend == BT_BLEND_ALPHA && d.zWrite == 0 && d.alphaRef == 0x80,
          "translucent G_AC_THRESHOLD keeps the blend-alpha test (0x80)");
}

int main(void)
{
    test_combiner_uses_texel();
    test_reasons();
    test_texture_segments();
    test_cvg_alpha_cutout();
    test_z_compare_gate();
    test_z_less();
    test_xlu_depth_update();

    printf("%s: %d check(s), %d failure(s)\n",
           g_failures == 0 ? "PASS" : "FAIL", g_checks, g_failures);
    return g_failures == 0 ? 0 : 1;
}
