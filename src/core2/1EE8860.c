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
void func_801164E0(f32 *, s32, s32 *, s32 *, s32);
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

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE8860/func_8010F070.s")

void func_8010F270(void) {
    D_80137210 = 0;
}
