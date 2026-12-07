/* test_texgen: DEC-96 -- gbi_texgen_st against GLideN64's formula.
 *
 * gSPProcessVertex (GLideN64 gSP.cpp:888-916) computes, with LookAt enabled
 * (the decoder's default, RSP.cpp:214-215: lookat[0] = (0,1,0),
 * lookat[1] = (1,0,0)), for a vertex normal n in view space:
 *
 *   x = dot(lookat_axis0, n),  y = dot(lookat_axis1, n)
 *   G_TEXTURE_GEN_LINEAR: st = acosf(-d) * 325.94931f        (gSP.cpp:910)
 *   otherwise:            st = (d + 1) * 512                 (gSP.cpp:913)
 *
 * bt stores the result as raw S11.5 (the same units a vertex's st field
 * holds), i.e. 32x GLideN64's texel values (see gbi_decode.c). The checks:
 *   - identity modelview, normal (0,0,127): both axes are perpendicular to
 *     the normal, so d = 0 for both, and both raw coords are (0+1)*512*32
 *     = 16384 (hard-coded);
 *   - the same vertex with G_TEXTURE_GEN_LINEAR gives exactly
 *     acosf(-0)*325.94931*32 per coordinate (computed in this file and
 *     compared, plus asserted to be 16384 within a unit of rounding);
 *   - the non-linear form clamps: a normal parallel to an axis gives
 *     (1+1)*512*32 = 32768, one past int16, and must come back as 32767;
 *   - with lookatEnable off the GLideN64 else-branch (gSP.cpp:897-903)
 *     forward-transforms the normal instead, so s/t swap roles for a
 *     y-pointing normal.
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

#include "gbi_decode.h"

static int failures;

static void check(int ok, const char *name)
{
    printf("  %-58s %s\n", name, ok ? "ok" : "FAIL");
    if (!ok) {
        failures++;
    }
}

int main(void)
{
    static const float identity[16] = {
        1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1
    };
    GbiState st;
    GbiVtx v;
    int16_t out[2];
    int16_t wantLinear;

    memset(&st, 0, sizeof st);
    memset(&v, 0, sizeof v);

    /* Defaults exactly as gbi_reset leaves them (GLideN64 RSP.cpp:214-215). */
    st.lookat[0][1] = 1.0f;
    st.lookat[1][0] = 1.0f;
    st.lookatEnable = 1;
    st.geometryMode = 0x00040000u;      /* G_TEXTURE_GEN, not LINEAR */
    v.rgba[0] = 0; v.rgba[1] = 0; v.rgba[2] = 127;   /* n = (0,0,1) */

    gbi_texgen_st(&st, identity, &v, out);
    printf("  texgen non-linear, n=(0,0,127), default lookat: s=%d t=%d (want 16384,16384)\n",
           out[0], out[1]);
    check(out[0] == 16384 && out[1] == 16384,
          "non-linear texgen: perpendicular normal gives 16384/16384");

    /* Same vertex, G_TEXTURE_GEN_LINEAR: the acos form (gSP.cpp:910). */
    st.geometryMode = 0x00040000u | 0x00080000u;
    gbi_texgen_st(&st, identity, &v, out);
    wantLinear = (int16_t)lrintf(acosf(-0.0f) * 325.94931f * 32.0f);
    printf("  texgen linear, n=(0,0,127): s=%d t=%d (formula=%d, ~16384)\n",
           out[0], out[1], wantLinear);
    check(out[0] == wantLinear && out[1] == wantLinear,
          "linear texgen matches acosf(-d)*325.94931f*32 per gSP.cpp:910");
    check(out[0] >= 16383 && out[0] <= 16385,
          "linear texgen at d=0 is 16384 within rounding");

    /* Non-linear clamp: n points along lookat[0] -> d = 1 -> (1+1)*512*32
     * = 32768, one past int16; must clamp to 32767. t stays 16384. */
    st.geometryMode = 0x00040000u;
    v.rgba[0] = 0; v.rgba[1] = 127; v.rgba[2] = 0;   /* n = (0,1,0) */
    gbi_texgen_st(&st, identity, &v, out);
    printf("  texgen clamp, n=(0,127,0): s=%d t=%d (want 32767,16384)\n",
           out[0], out[1]);
    check(out[0] == 32767 && out[1] == 16384,
          "non-linear texgen clamps 32768 to int16 max");

    /* LookAt off: GLideN64 gSP.cpp:897-903 forward-transforms the normal and
     * takes x,y as its first two components, so for n = (0,1,0) s = x = 0
     * and t = y = 1 -> 32768 -> clamped to 32767: the roles swap. */
    st.lookatEnable = 0;
    gbi_texgen_st(&st, identity, &v, out);
    printf("  texgen lookat-off, n=(0,127,0): s=%d t=%d (want 16384,32767)\n",
           out[0], out[1]);
    check(out[0] == 16384 && out[1] == 32767,
          "lookat-off texgen forward-transforms the normal (gSP.cpp:897-903)");

    if (failures) {
        fprintf(stderr, "%d checks failed\n", failures);
        return 1;
    }
    puts("test_texgen: all checks passed");
    return 0;
}