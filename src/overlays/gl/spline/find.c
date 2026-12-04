#include "common.h"
#include "core1/1E32FE0.h"
#include "core2/1EC8070.h"

typedef struct {
    u8 pad0[0x184];
    s16 unk184;
    s32 unk188;
} GlSplineFindUnk;

typedef struct {
    u8 pad0[2];
    u8 unk2;
    u8 pad3[0x11];
    f32 unk14[1][3];
} GlSplineFindSpline;

GlSplineFindUnk *func_800D7400(void);
s32 _gccubesearch_entrypoint_2(s32, s32 *);
s32 glsplinefind_entrypoint_2(s32 *arg0);
s32 glsplinefind_entrypoint_3(f32 *arg0);

s32 glsplinefind_entrypoint_0(s32 arg0, f32 *arg1) {
    s32 sp1C[3];

    if (!_gccubesearch_entrypoint_2(arg0, sp1C)) {
        return -1;
    }
    ml_vec3i_to_vec3f(arg1, sp1C);
    return glsplinefind_entrypoint_2(sp1C);
}

s32 glsplinefind_entrypoint_1(s32 arg0) {
    s32 sp1C[3];

    if (!_gccubesearch_entrypoint_2(arg0, sp1C)) {
        return -1;
    }
    return glsplinefind_entrypoint_2(sp1C);
}

s32 glsplinefind_entrypoint_2(s32 *arg0) {
    f32 sp1C[3];

    ml_vec3i_to_vec3f(sp1C, arg0);
    return glsplinefind_entrypoint_3(sp1C);
}

s32 glsplinefind_entrypoint_3(f32 *arg0) {
    GlSplineFindUnk *s;
    GlSplineFindSpline *spline;
    s32 i;
    s32 j;
    s32 n;

    s = func_800D7400();
    for (i = 0; i < s->unk188; i++) {
        spline = func_8001B798(((s16 *)func_8001B798(s->unk184))[i]);
        n = spline->unk2;
        for (j = 0; j < n; j++) {
            if (ml_vec3f_is_equal(arg0, spline->unk14[j])) {
                return i;
            }
        }
    }
    return -1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/find/glsplinefind_entrypoint_4.s")
#else
// NONMATCHING: the two f32[3] temporaries sit at sp+0x5C/sp+0x50 instead of sp+0x58/sp+0x4C (4 bytes high)
s32 glsplinefind_entrypoint_4(s32 *arg0, s32 *arg1) {
    GlSplineFindUnk *s;
    GlSplineFindSpline *spline;
    f32 sp58[3];
    f32 sp4C[3];
    f32 *pt;
    s32 i;
    s32 j;
    s32 n;

    s = func_800D7400();
    ml_vec3i_to_vec3f(sp58, arg0);
    ml_vec3i_to_vec3f(sp4C, arg1);
    for (i = 0; i < s->unk188; i++) {
        spline = func_8001B798(((s16 *)func_8001B798(s->unk184))[i]);
        n = spline->unk2;
        pt = spline->unk14[0];
        for (j = 0; j < n; j++) {
            if (ml_vec3f_is_equal(sp58, pt) && ml_vec3f_is_equal(sp4C, pt + 3)) {
                return i;
            }
            pt += 3;
        }
    }
    return -1;
}
#endif
