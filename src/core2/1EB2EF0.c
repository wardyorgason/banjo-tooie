#include "core2/1EB2EF0.h"
#define LENGTH_SQ_VEC4F(v) (v[0]*v[0] + v[1]*v[1] + v[2]*v[2] + v[3]*v[3])

extern f32 func_80013970(f32);
extern f32 func_80013A7C(f32);

//vec4f_copy
void func_800D9600(f32 dst[4], f32 src[4]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

void func_800D9624(f32 dst[4], f32 src[4]) {
    s32 i;

    for (i = 0; i < 3; i++) {
        dst[i] = -src[i];
    }
    dst[3] = src[3];
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB2EF0/func_800D965C.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB2EF0/func_800D97E8.s")
#else
// NONMATCHING: result accumulator in $v1 instead of $v0, plus a trailing move v0,v1
s32 func_800D97E8(f32 arg0[4], f32 arg1[4]) {
    return (arg0[0] == arg1[0]) && (arg0[1] == arg1[1]) && (arg0[2] == arg1[2])
        && (arg0[3] == arg1[3]);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB2EF0/func_800D9888.s")
#else
// NONMATCHING: 1e-05f loads from .rodata instead of late_rodata D_80125D20, which also puts
// the common subexpression (1.0f - arg3) in different registers/stack slots; code otherwise equivalent
void func_800D9888(f32 arg0[4], f32 arg1[4], f32 arg2[4], f32 arg3) {
    f32 dot;
    f32 angle;
    f32 sinA;
    f32 w1;
    f32 w2;

    dot = arg1[0] * arg2[0] + arg1[1] * arg2[1] + arg1[2] * arg2[2] + arg1[3] * arg2[3];
    if (1e-05f < 1.0f + dot) {
        if (1e-05f < 1.0f - dot) {
            angle = func_80013A7C(dot);
            sinA = func_80013970(angle);
            if (sinA == 0.0f) {
                w2 = 1.0f - arg3;
                w1 = arg3;
            } else {
                w2 = func_80013970((1.0f - arg3) * angle) / sinA;
                w1 = func_80013970(arg3 * angle) / sinA;
            }
        } else {
            w2 = 1.0f - arg3;
            w1 = arg3;
        }
    } else {
        arg0[0] = -arg1[1];
        arg0[1] = arg1[0];
        arg0[2] = -arg1[3];
        arg0[3] = arg1[2];
        w2 = func_80013970((1.0f - arg3) * 90.0f);
        w1 = func_80013970(arg3 * 90.0f);
        arg0[0] = arg0[0] * w1 + w2 * arg1[0];
        arg0[1] = arg0[1] * w1 + w2 * arg1[1];
        arg0[2] = arg0[2] * w1 + w2 * arg1[2];
        return;
    }
    arg0[0] = arg2[0] * w1 + w2 * arg1[0];
    arg0[1] = arg2[1] * w1 + w2 * arg1[1];
    arg0[2] = arg2[2] * w1 + w2 * arg1[2];
    arg0[3] = arg2[3] * w1 + w2 * arg1[3];
}
#endif

void func_800D9AD4(f32 arg0[4], f32 arg1[4], f32 arg2[4], f32 arg3) {
    f32 var_f0;
    f32 var_f2;
    f32 sp20[4];

    sp20[0] = arg1[0] - arg2[0];
    sp20[1] = arg1[1] - arg2[1];
    sp20[2] = arg1[2] - arg2[2];
    sp20[3] = arg1[3] - arg2[3];
    var_f0 = LENGTH_SQ_VEC4F(sp20);

    sp20[0] = arg1[0] + arg2[0];
    sp20[1] = arg1[1] + arg2[1];
    sp20[2] = arg1[2] + arg2[2];
    sp20[3] = arg1[3] + arg2[3];
    var_f2 = LENGTH_SQ_VEC4F(sp20);

    if (var_f0 <= var_f2) {
        func_800D9888(arg0, arg1, arg2, arg3);
        return;
    }
    sp20[0] = -arg2[0];
    sp20[1] = -arg2[1];
    sp20[2] = -arg2[2];
    sp20[3] = -arg2[3];
    func_800D9888(arg0, arg1, sp20, arg3);
}

void func_800D9C34(s32 *arg0) {
    arg0[0] = 0;
    arg0[1] = 0;
    arg0[2] = 0;
    arg0[3] = 0x3F800000;
}

int func_800D9C4C(f32 arg0[4]) {
    return ((arg0[0] == 0.0f)
        && (arg0[1] == 0.0f)
        && (arg0[2] == 0.0f)
        && (arg0[3] == 1.0f));
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB2EF0/func_800D9CE8.s")
