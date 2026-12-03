#include "common.h"
#include "core2/1ED4440.h"

void ml_vec3f_copy(f32 *dst, f32 *src);
s32 func_800C6A7C(f32 *arg0, f32 *arg1, f32 *arg2, s32 arg3);
s32 func_800FB2AC(f32 *arg0, f32 arg1);
void ml_vec3f_assign_value(f32 *dst, f32 x, f32 y, f32 z);
void ml_vec3f_sum(f32 *dst, f32 *a, f32 *b);
void ml_getdiff_vec3f(f32 *dst, f32 *a, f32 *b);
s32 func_800BEF00(f32 *a, f32 *b, f32 *c, s32 d);
f32 ml_vec3f_distance_sq(f32 *a, f32 *b);
s32 func_800C6B78(f32 *a, f32 *b, f32 c, s32 d, s32 e, s32 f);
s32 func_800C6C94(f32 *a, f32 b, f32 *c, s32 d);
void ml_vec3f_set_length(f32 *vec, f32 len);
void ml_vec3f_add(f32 *dst, f32 *src);
void ml_vec3f_subtract(f32 *dst, f32 *src);
void func_800C7A68(f32 *a, f32 b, f32 *c);
void ml_vec3f_getNormalized(f32 *dst, f32 *src);
void func_800EF934(f32 *dst, f32 *src, f32 arg2);
f32 ml_vec3f_dot_product(f32 *a, f32 *b);
extern f32 D_801357C0;

typedef struct {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ u16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ s32 unk8;
} Unk1ED4440_A;

s32 func_800FAB50(f32 *arg0, f32 *arg1, s32 arg2, s32 arg3, f32 arg4) {
    f32 sp34[3];
    f32 sp28[3];
    s32 ret;

    ml_vec3f_copy(sp28, arg1);
    ml_getdiff_vec3f(sp34, sp28, arg0);
    ml_vec3f_set_length(sp34, arg4);
    ml_vec3f_add(sp28, sp34);
    ret = func_800C6A7C(arg0, sp28, arg2, arg3);
    if (ret == 0) {
        return 0;
    }
    ml_vec3f_subtract(sp28, sp34);
    ml_vec3f_copy(arg1, sp28);
    return ret;
}

s32 func_800FABF4(f32 *arg0, f32 *arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5) {
    f32 sp34[3];
    f32 sp28[3];
    s32 ret;

    ml_vec3f_copy(sp34, arg0);
    ml_vec3f_copy(sp28, arg1);
    sp34[1] += arg5;
    sp28[1] += arg5;
    ret = func_800FAB50(sp34, sp28, arg2, arg3, arg4);
    if (ret == 0) {
        return 0;
    }
    sp28[1] -= arg5;
    ml_vec3f_copy(arg1, sp28);
    return ret;
}

typedef struct {
    /* 0x0 */ f32 unk0;
    /* 0x4 */ f32 unk4;
    /* 0x8 */ f32 unk8;
} Unk1ED4440_Vec;

typedef struct {
    /* 0x0 */ f32 unk0;
    /* 0x4 */ f32 unk4;
    /* 0x8 */ s32 unk8;
} Unk1ED4440_B;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4440/func_800FACA0.s")
#else
// NONMATCHING: arg0 is kept in s0 (frame 0x48) instead of being reloaded from its home slot (frame 0x40)
void func_800FACA0(Unk1ED4440_B *arg0, f32 arg1, s32 arg2) {
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_vec3f_copy(sp28, (f32 *)arg0);
    ml_vec3f_copy(sp1C, (f32 *)arg0);
    sp28[1] += 100.0f;
    sp1C[1] -= 500.0f;
    if (func_800C6A7C(sp28, sp1C, sp34, arg2) != 0) {
        if (!(sp34[1] < 0.0f) || (arg0->unk8 << 15) < 0) {
            if (arg0->unk4 < sp1C[1]) {
                arg0->unk4 = sp1C[1];
            }
        }
    }
}
#endif

void func_800FACA0(Unk1ED4440_B *arg0, f32 arg1, s32 arg2);

void func_800FAD68(f32 *arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4) {
    f32 sp34[3];
    f32 sp28[3];
    s32 ret;
    f32 scale;

    ml_vec3f_assign_value(sp28, arg0[0], arg0[1] + arg2, arg0[2]);
    ret = func_800C6C94(sp28, arg1, sp34, arg4);
    if (ret != 0) {
        scale = 1.3f;
        arg0[0] += scale * sp34[0];
        arg0[1] += scale * sp34[1];
        arg0[2] += scale * sp34[2];
        if (arg3 != 0) {
            func_800FACA0((Unk1ED4440_B *)arg0, arg2 + arg1, arg4);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4440/func_800FAE44.s")
#else
// NONMATCHING: register allocation / instruction scheduling only; frame size and all offsets match
void func_800FAE44(f32 *arg0, f32 *arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[2];
    f32 scale;

    scale = 2.0f;
    ml_vec3f_assign_value(sp2C, arg0[0], arg0[1] + arg3, arg0[2]);
    ml_vec3f_copy(arg1, arg0);
    if (func_800C6C94(sp2C, arg2, sp38, arg5) != 0) {
        arg1[0] = sp38[0] * scale + arg0[0];
        arg1[1] = sp38[1] * scale + arg0[1];
        arg1[2] = sp38[2] * scale + arg0[2];
        sp44[0] = sp38[0] * scale + arg0[0];
        sp44[1] = sp38[1] * scale + arg0[1];
        sp44[2] = sp38[2] * scale + arg0[2];
        ml_vec3f_copy(arg0, sp44);
        if (arg4 != 0) {
            func_800FACA0((Unk1ED4440_B *)arg0, arg3 + arg2, arg5);
        }
    }
}
#endif

f32 ml_vec3f_dot_product(f32 *a, f32 *b);

void func_800FAF78(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];
    f32 scale;

    ml_getdiff_vec3f(sp3C, arg1, arg0);
    ml_getdiff_vec3f(sp30, arg3, arg2);
    ml_getdiff_vec3f(sp24, sp3C, sp30);
    scale = -ml_vec3f_dot_product(arg4, sp24);
    if (scale < 5.0f) {
        scale = 5.0f;
    }
    arg1[0] += scale * arg4[0];
    arg1[1] += scale * arg4[1];
    arg1[2] += scale * arg4[2];
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4440/func_800FB040.s")
#else
// NONMATCHING: spill slot is 0x2C instead of 0x28 and its reload is one instruction early
void func_800FB040(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, s32 arg5) {
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 dot1;
    f32 dot2;
    f32 scale;

    ml_getdiff_vec3f(sp6C, arg1, arg0);
    ml_getdiff_vec3f(sp60, arg3, arg2);
    ml_getdiff_vec3f(sp54, sp6C, sp60);
    ml_vec3f_getNormalized(sp3C, sp54);
    func_800EF934(sp30, sp3C, 90.0f);
    dot1 = ml_vec3f_dot_product(arg4, sp3C);
    if (arg5 != 0) {
        dot2 = ml_vec3f_dot_product(arg4, sp30);
        D_801357C0 = dot2;
    }
    if (D_801357C0 < 0.0f) {
        scale = -1.0f;
    } else {
        scale = 1.0f;
    }
    func_800EF934(sp48, arg4, scale * dot1 * 45.0f);
    dot2 = -ml_vec3f_dot_product(sp48, sp54);
    if (dot2 < 5.0f) {
        dot2 = 5.0f;
    }
    arg1[0] += dot2 * sp48[0];
    arg1[1] += dot2 * sp48[1];
    arg1[2] += dot2 * sp48[2];
}
#endif

s32 func_800FB1B0(f32 *arg0, f32 *arg1, s32 arg2) {
    f32 sp24[3];
    f32 sp18[3];

    ml_vec3f_copy(sp18, arg1);
    return func_800C6A7C(arg0, sp18, sp24, arg2);
}

f32 func_800FB1EC(f32 *arg0, f32 arg1, f32 *arg2, s32 arg3) {
    Unk1ED4440_Vec sp24;

    func_800C7A68(arg0, arg1, (f32 *)&sp24);
    if (func_800FB1B0(arg2, (f32 *)&sp24, arg3) == 0) {
        return arg1;
    }
    func_800C7A68(arg0, 1.0f, (f32 *)&sp24);
    if (func_800FB1B0(arg2, (f32 *)&sp24, arg3) == 0) {
        return 1.0f;
    }
    func_800C7A68(arg0, 0.0f, (f32 *)&sp24);
    if (func_800FB1B0(arg2, (f32 *)&sp24, arg3) == 0) {
        return 0.0f;
    }
    return arg1;
}

s32 func_800FB2AC(f32 *arg0, f32 arg1) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];
    s32 v0;

    v0 = 0;
    ml_vec3f_assign_value(sp20, 0.0f, arg1, 0.0f);
    ml_vec3f_sum(sp2C, arg0, sp20);
    ml_getdiff_vec3f(sp38, arg0, sp20);
    v0 = func_800BEF00(sp2C, sp38, sp44, 0x1F00);
    if (v0 != 0) {
        ml_vec3f_copy(arg0, sp38);
    }
    return v0;
}

s32 func_800FB338(f32 *arg0, s32 arg1, s32 *arg2, f32 *arg3) {
    *arg3 = arg0[1];
    return 0;
}

s32 func_800FB350(f32 *arg0, s32 *arg1, f32 *arg2) {
    s32 v0;
    f32 sp18[3];

    *arg1 = 0;
    *arg2 = arg0[1];
    ml_vec3f_copy(sp18, arg0);
    v0 = func_800FB2AC(sp18, 20.0f);
    if (v0 == 0) {
        return 0;
    }
    return func_800FB338(sp18, v0, arg1, arg2);
}

s32 func_800FB3C0(f32 *arg0, f32 *arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    f32 dist;

    dist = ml_vec3f_distance_sq(arg0, arg1);
    if (arg2 * arg2 < dist) {
        return 0;
    }
    return func_800C6B78(arg0, arg1, arg2, arg3, arg4, arg5);
}

s32 func_800FB434(f32 *arg0, f32 *arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 ret;
    f32 sp30[3];
    f32 sp24[3];
    s32 pad;

    ml_vec3f_assign_value(sp30, arg0[0], arg0[1] + arg2, arg0[2]);
    ml_vec3f_assign_value(sp24, arg1[0], arg1[1] + arg2, arg1[2]);
    ret = func_800C6B78(sp30, sp24, arg3, arg4, arg5, arg6);
    if (ret != 0) {
        ml_vec3f_assign_value(arg1, sp24[0], sp24[1] - arg2, sp24[2]);
    }
    return ret;
}

void func_800FB508(Unk1ED4440_A *arg0, Unk1ED4440_A *arg1) {
    arg0->unk0 = arg1->unk0;
    arg0->unk2 = arg1->unk2;
    arg0->unk4 = arg1->unk4;
    arg0->unk8 = arg1->unk8;
    arg0->unk6 = arg1->unk6;
}
