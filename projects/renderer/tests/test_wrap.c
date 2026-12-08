/*
 * test_wrap: DEC-124 -- per-axis tile wrap (clamp / mask-wrap / mirror).
 *
 * The fault: bt bound one sampler from the tile's cms to BOTH axes
 * (src/gfx_sokol.c), and the frame path bound a plain repeat sampler for
 * every draw, so a cms=0/cmt=2 tile (S repeat, T clamp) wrapped T where the
 * N64 and GLideN64 clamp it at the tile window. GLideN64 maps per axis in its
 * shader, clampWrapMirror; the replay builds the Accurate path
 * (Config.cpp:52 keeps enableInaccurateTextureCoordinates = 0), so the rule
 * is glsl_CombinerProgramBuilderAccurate.cpp:1119-1134 with the enables from
 * glsl_CombinerProgramUniformFactoryAccurate.cpp:296-302:
 *
 *   local = coord - lo                 // tile-relative texels (uTexOffset = fuls)
 *   if (clamp || mask == 0) local = clamp(local, 0, hi - lo)   // hi = lo + width-1
 *   if (mask > 0) {
 *       if (mirror && mod(local, 2*size) >= size) local = mod(-local - 1, size)
 *       local = mod(local, size)
 *   }
 *   return lo + local
 *
 * This checks the CPU twin (material_wrap_texel) and the per-axis state the
 * material carries (material_tile_wrap).
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

#include "material.h"
#include "bt_gfx.h"

static int failures;

static void check(int ok, const char *name)
{
    printf("  %-64s %s\n", name, ok ? "ok" : "FAIL");
    if (!ok) {
        failures++;
    }
}

static int nearf(float a, float b)
{
    return fabsf(a - b) < 0.0001f;
}

int main(void)
{
    BtMatKey key;
    float win[4];
    uint8_t clamp[2], mirror[2], mask[2];

    /* --- per-axis state from cms/cmt --------------------------------------- */
    memset(&key, 0, sizeof key);
    key.uls = 0; key.ult = 0; key.lrs = 252; key.lrt = 124;  /* 64x32 texels */
    key.cms = 0;            /* S: repeat (wrap) */
    key.cmt = 2;            /* T: clamp */
    key.maskS = 6; key.maskT = 5;

    material_tile_wrap(&key, win, clamp, mirror, mask);
    printf("  window=%.1f,%.1f,%.1f,%.1f clamp=%d,%d mirror=%d,%d mask=%d,%d\n",
           win[0], win[1], win[2], win[3], clamp[0], clamp[1],
           mirror[0], mirror[1], mask[0], mask[1]);
    check(nearf(win[0], 0.0f) && nearf(win[1], 0.0f) &&
          nearf(win[2], 63.0f) && nearf(win[3], 31.0f),
          "window is the 10.2 bounds in texels (0,0)-(63,31)");
    check(clamp[0] == 0 && clamp[1] == 1,
          "cms=0/cmt=2 gives clamp S=0, clamp T=1 (T clamps, S does not)");
    check(mirror[0] == 0 && mirror[1] == 0, "no mirror bits set");
    check(mask[0] == 6 && mask[1] == 5, "mask passes through per axis");

    /* A cms=cmt=2 tile (all clamp) and a mirror tile. */
    key.cms = 2; key.cmt = 2;
    material_tile_wrap(&key, win, clamp, mirror, mask);
    check(clamp[0] == 1 && clamp[1] == 1, "cms=cmt=2 clamps both axes");
    key.cms = 1; key.cmt = 0;
    material_tile_wrap(&key, win, clamp, mirror, mask);
    check(clamp[0] == 0 && mirror[0] == 1, "cms=1 (G_TX_MIRROR) mirrors S");
    check(clamp[1] == 0 && mirror[1] == 0, "cmt=0 leaves T unwrapped");

    /* --- the texel mapping ------------------------------------------------- */
    /* clamp: a coordinate past the window lands on the edge texel */
    printf("  clamp: wrap_texel(100,0,31,1,0,5)=%.3f  wrap_texel(-5,0,31,1,0,5)=%.3f\n",
           material_wrap_texel(100.0f, 0.0f, 31.0f, 1, 0, 5),
           material_wrap_texel(-5.0f, 0.0f, 31.0f, 1, 0, 5));
    check(nearf(material_wrap_texel(100.0f, 0.0f, 31.0f, 1, 0, 5), 31.0f),
          "clamp: 100 past hi 31 -> 31 (the edge texel)");
    check(nearf(material_wrap_texel(-5.0f, 0.0f, 31.0f, 1, 0, 5), 0.0f),
          "clamp: -5 below lo 0 -> 0");
    check(nearf(material_wrap_texel(17.0f, 0.0f, 31.0f, 1, 0, 5), 17.0f),
          "clamp: an in-window coordinate is unchanged");

    /* wrap: the tile-relative coordinate mod the mask size */
    printf("  wrap: wrap_texel(100,0,31,0,0,5)=%.3f  wrap_texel(33,0,31,0,0,5)=%.3f\n",
           material_wrap_texel(100.0f, 0.0f, 31.0f, 0, 0, 5),
           material_wrap_texel(33.0f, 0.0f, 31.0f, 0, 0, 5));
    check(nearf(material_wrap_texel(100.0f, 0.0f, 31.0f, 0, 0, 5), 4.0f),
          "wrap: 100 mod 32 -> 4");
    check(nearf(material_wrap_texel(33.0f, 0.0f, 31.0f, 0, 0, 5), 1.0f),
          "wrap: 33 mod 32 -> 1");

    /* The wrap is anchored at the tile origin: a tile at uls = 16 texels
     * (window 64) wraps 100 to 16 + (100-64) mod 32 = 68, not 100 mod 32.
     * glsl_CombinerProgramUniformFactoryFast.cpp:214-227 subtracts fuls. */
    printf("  tile-relative wrap: wrap_texel(100,64,95,0,0,5)=%.3f\n",
           material_wrap_texel(100.0f, 64.0f, 95.0f, 0, 0, 5));
    check(nearf(material_wrap_texel(100.0f, 64.0f, 95.0f, 0, 0, 5), 68.0f),
          "wrap: tile at 64 wraps 100 -> 68 (anchored at the tile origin)");

    /* no mask: GLideN64 clamps at the tile edge whatever cms/cmt says
     * (aTexClampEn = masks == 0 ? 1 : clamps,
     * glsl_CombinerProgramUniformFactoryAccurate.cpp:296-302) */
    printf("  mask 0: wrap_texel(40,0,15,0,0,0)=%.3f  wrap_texel(-3,0,15,0,0,0)=%.3f\n",
           material_wrap_texel(40.0f, 0.0f, 15.0f, 0, 0, 0),
           material_wrap_texel(-3.0f, 0.0f, 15.0f, 0, 0, 0));
    check(nearf(material_wrap_texel(40.0f, 0.0f, 15.0f, 0, 0, 0), 15.0f),
          "mask 0: 40 past the edge 15 -> 15 (clamped, not wrapped)");
    check(nearf(material_wrap_texel(-3.0f, 0.0f, 15.0f, 0, 0, 0), 0.0f),
          "mask 0: -3 below the edge -> 0");

    /* mirror: the second half of each 2*size period is reflected about the
     * texel grid, mod(-local - 1, size) (Accurate builder:1124-1126) */
    printf("  mirror: wrap_texel(8,0,31,0,1,5)=%.3f  wrap_texel(40,0,31,0,1,5)=%.3f  wrap_texel(20,0,31,0,1,5)=%.3f\n",
           material_wrap_texel(8.0f, 0.0f, 31.0f, 0, 1, 5),
           material_wrap_texel(40.0f, 0.0f, 31.0f, 0, 1, 5),
           material_wrap_texel(20.0f, 0.0f, 31.0f, 0, 1, 5));
    check(nearf(material_wrap_texel(8.0f, 0.0f, 31.0f, 0, 1, 5), 8.0f),
          "mirror: 8 in the first half stays 8");
    /* 40 mod 64 = 40, in the second half (>= 32): mod(-40 - 1, 32) = 23 */
    check(nearf(material_wrap_texel(40.0f, 0.0f, 31.0f, 0, 1, 5), 23.0f),
          "mirror: 40 reflects to 23 (mod(-41, 32))");
    check(nearf(material_wrap_texel(20.0f, 0.0f, 31.0f, 0, 1, 5), 20.0f),
          "mirror: 20 (first half) is unchanged");
    check(nearf(material_wrap_texel(104.0f, 64.0f, 95.0f, 0, 1, 5), 87.0f),
          "mirror: tile at 64, 104 -> 87 (tile-relative reflect)");

    /* --- the material carries the same per-axis state ---------------------- */
    {
        BtMaterialDesc d;
        BtTex none = { 0 };

        memset(&key, 0, sizeof key);
        key.uls = 0; key.ult = 0; key.lrs = 252; key.lrt = 124;
        key.cms = 0; key.cmt = 2;
        key.maskS = 6; key.maskT = 5;
        material_build(&d, &key, none, none, 0);
        printf("  material: clamp=%d,%d mirror=%d,%d window=%.1f,%.1f,%.1f,%.1f\n",
               d.uvClamp[0], d.uvClamp[1], d.uvMirror[0], d.uvMirror[1],
               d.texWindow[0], d.texWindow[1], d.texWindow[2], d.texWindow[3]);
        check(d.uvClamp[0] == 0 && d.uvClamp[1] == 1,
              "material_build: cms=0/cmt=2 clamps only T");
        check(d.uvMirror[0] == 0 && d.uvMirror[1] == 0, "material_build: no mirror");
        check(d.uvMask[0] == 6 && d.uvMask[1] == 5, "material_build: per-axis masks");
        check(nearf(d.texWindow[2], 63.0f) && nearf(d.texWindow[3], 31.0f),
              "material_build: window in texels (63,31 lower right)");

        /* DEC-124: the RDP texture filter is otherModeH bits 12-13
         * (G_MDSFT_TEXTFILT, GBI.h:286). G_TF_POINT (0) makes GLideN64 bind
         * FILTER_NEAREST (Textures.cpp:1888-1889); bt must flag that so the
         * backend picks its NEAREST sampler. G_TF_BILERP (2) keeps linear. */
        key.omH = 0x00800C00u;          /* filter bits 12-13 = 0 */
        material_build(&d, &key, none, none, 0);
        printf("  material: omH=%08X pointFilter=%d\n", key.omH, d.pointFilter);
        check(d.pointFilter == 1, "material_build: omH filter 0 (G_TF_POINT) sets pointFilter");

        key.omH = 0x0099AC00u | (2u << 12);   /* G_TF_BILERP */
        material_build(&d, &key, none, none, 0);
        printf("  material: omH=%08X pointFilter=%d\n", key.omH, d.pointFilter);
        check(d.pointFilter == 0, "material_build: omH filter 2 (G_TF_BILERP) clears pointFilter");

        /* DEC-129: a blended decal (ZMODE_DEC + FORCE_BL, alpha blender in
         * cycle 2: the game's 0x0C184DD8) is classed translucent but must
         * keep the decal depth bias; an opaque z-buffered mode must not. */
        key.omH = 0x00100000u | (2u << 12);   /* 2-cycle, bilerp */
        key.omL = 0x0C184DD8u;
        material_build(&d, &key, none, none, 0);
        printf("  material: omL=%08X blend=%d zDecal=%d\n", key.omL,
               (int)d.blend, d.zDecal);
        check(d.blend == BT_BLEND_ALPHA && d.zDecal == 1,
              "material_build: blended ZMODE_DEC keeps the decal bias");
        key.omL = 0x0C192078u;
        material_build(&d, &key, none, none, 0);
        check(d.zDecal == 0, "material_build: ZMODE_OPA has no decal bias");
    }

    if (failures) {
        fprintf(stderr, "test_wrap: %d check(s) failed\n", failures);
        return 1;
    }
    puts("test_wrap: all checks passed");
    return 0;
}
