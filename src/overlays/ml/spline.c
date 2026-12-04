#include "common.h"

f32 ml_vec3f_magnitude(f32 *);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
f32 mlAbsF(f32);

void mlspline_entrypoint_0(f32, u8, f32 *, f32 *);
void mlspline_entrypoint_1(f32, u8, f32 *, f32 *);
void mlspline_entrypoint_2(f32, u8, f32 *, f32 *);
void mlspline_entrypoint_3(f32, u8, f32 *, f32 *);
void mlspline_entrypoint_6(f32, u8, f32 *, f32 *);
void mlspline_entrypoint_7(f32, u8, f32 *, f32 *);
f32 func_8080145C_mlspline(void *, u8, f32 *, void *, f32);
f32 func_80801488_mlspline(f32 *, s32, f32, f32, s32, f32, s32);
f32 mlspline_entrypoint_11(s32, f32 *, f32, f32, s32);
f32 mlspline_entrypoint_12(s32, f32 *, f32, f32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_0.s")
#else
// NONMATCHING: src/dst registers swapped (v1/a0) and instruction order
void mlspline_entrypoint_0(f32 arg0, u8 arg1, f32 *arg2, f32 *arg3) {
    f32 *src;
    f32 *dst;
    s32 i;

    src = arg2;
    dst = arg3;
    for (i = 0; i < 3; i++) {
        dst[i] = (src[i + 3] - src[i]) * arg0 + src[i];
    }
}
#endif

void mlspline_entrypoint_1(f32 arg0, u8 arg1, f32 *arg2, f32 *arg3) {
    f32 a;
    f32 b;

    a = arg2[0];
    b = arg2[1];
    *arg3 = (b - a) * arg0 + a;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_2.s")

void mlspline_entrypoint_3(f32 arg0, u8 arg1, f32 *arg2, f32 *arg3) {
    f32 a = arg2[0];
    f32 b = arg2[1];
    f32 c = arg2[2];

    *arg3 = (((c + a) - (b + b)) * (arg0 + arg0) + ((4.0f * b - 3.0f * a) - c)) * arg0 + a;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_5.s")

void mlspline_entrypoint_6(f32 arg0, u8 arg1, f32 *arg2, f32 *arg3) {
    ml_getdiff_vec3f(arg3, arg2 + 3, arg2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_7.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_9.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_10.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/func_8080145C_mlspline.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/func_80801488_mlspline.s")

f32 mlspline_entrypoint_11(s32 arg0, f32 *arg1, f32 arg2, f32 arg3, s32 arg4) {
    f32 res;

    res = func_80801488_mlspline(arg1, arg0, arg2, arg3, 0x800, 0.001f, arg4);
    return mlAbsF(res);
}

f32 mlspline_entrypoint_12(s32 arg0, f32 *arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5) {
    f32 res;

    res = func_80801488_mlspline(arg1, arg0, arg2, arg3, arg4, 0.001f, arg5);
    return mlAbsF(res);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_13.s")
