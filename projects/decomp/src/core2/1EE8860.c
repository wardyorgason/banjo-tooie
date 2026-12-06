#include "common.h"

s32 func_800DF8D4(void *);
s32 func_800DF8F8(void *);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_set_length(f32 *, f32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void ml_vec3f_cross_product(f32 *, f32 *, f32 *);
void ml_vec3f_normalizeMagnitude(f32 *);
void ml_vec3f_copy(f32 *, f32 *);
void func_800192FC(f32 *, f32 *);
s32 func_800DF8CC(s32 *);
s32 func_800DF8B4(s32 *);
s32 func_80100480(s32, s32);
void func_800F24D0(s32 *, f32 *, f32 *);
void func_801164E0(f32 *, u8 *, f32 *, f32 *, s32);
void func_8011649C(f32 *, f32 *, s32);

extern s32 D_80137210;
extern f32 D_80137214[];
extern f32 D_80137220[];
extern f32 D_8013722C[];
extern u8 D_80137238;

void func_8010EF70(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_80137210 = arg0;
    D_80137238 = func_800DF8D4((void *)arg0);
    ml_getdiff_vec3f(D_80137214, (f32 *)func_800DF8F8((void *)arg0), (f32 *)arg3);
    ml_vec3f_set_length(D_80137214, -1.0f);
    ml_vec3f_assign_value(D_8013722C, 0.0f, 1.0f, 0.0f);
    ml_vec3f_cross_product(D_80137220, D_8013722C, D_80137214);
    ml_vec3f_normalizeMagnitude(D_80137220);
    ml_vec3f_cross_product(D_8013722C, D_80137214, D_80137220);
    ml_vec3f_normalizeMagnitude(D_8013722C);
    if (D_80137238 == 0) {
        func_800192FC(D_8013722C, D_8013722C);
        func_800192FC(D_80137220, D_80137220);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE8860/func_8010F070.s")
#else
// NONMATCHING: registers and stack slots only (arg2 not kept in $s4, frame shifted 4 bytes)
void func_8010F070(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 sp6C;
    f32 sp50[3];
    f32 sp44[3];
    f32 var_f18;
    s32 temp_v1;
    s32 var_s1;
    s32 var_s2;
    u32 temp_s0;
    u32 temp_s3;
    u32 var_s0;

    sp6C = (*arg1 * 4) + func_800DF8CC((s32 *)D_80137210);
    temp_v1 = *arg1;
    temp_s0 = (temp_v1 * 0x10) + func_800DF8B4((s32 *)D_80137210) + 0x18;
    temp_s3 = (arg2 * 0x10) + temp_s0;
    *arg1 = temp_v1 + arg2;
    var_s1 = func_80100480(2, arg2);
    var_s2 = func_80100480(1, arg2);
    if (D_80137238 != 0) {
        func_800F24D0(arg0, sp50, D_80137220);
        ml_vec3f_normalizeMagnitude(sp50);
        func_800F24D0(arg0, sp44, D_8013722C);
        ml_vec3f_normalizeMagnitude(sp44);
    } else {
        ml_vec3f_copy(sp50, D_80137220);
        ml_vec3f_copy(sp44, D_8013722C);
    }
    func_801164E0(sp50, (u8 *)sp6C, (f32 *)var_s1, (f32 *)var_s2, arg2);
    func_8011649C(sp44, (f32 *)var_s1, arg2);
    if (temp_s0 < temp_s3) {
        var_s0 = temp_s0 + 0x10;
        var_f18 = *(f32 *)var_s2 * 992.0f;
        if (var_s0 < temp_s3) {
            do {
                var_s0 += 0x10;
                var_s1 += 0xC;
                var_s2 += 4;
                *(s16 *)(var_s0 - 0x18) = (s16)(s32)(var_f18 + 992.0f);
                *(s16 *)(var_s0 - 0x16) = (s16)(s32)((*(f32 *)(var_s1 - 0xC) * 992.0f) + 992.0f);
                var_f18 = *(f32 *)var_s2 * 992.0f;
            } while (var_s0 < temp_s3);
        }
        var_s1 += 0xC;
        var_s2 += 4;
        *(s16 *)(var_s0 - 0x8) = (s16)(s32)(var_f18 + 992.0f);
        *(s16 *)(var_s0 - 0x6) = (s16)(s32)((*(f32 *)(var_s1 - 0xC) * 992.0f) + 992.0f);
    }
}
#endif

void func_8010F270(void) {
    D_80137210 = 0;
}
