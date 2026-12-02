#include "common.h"

s32 func_8080002C_fxsplash25d(f32* arg0);
void func_800BA22C(s32, s32);
void fxsplash25d_entrypoint_0(f32* arg0) {
    func_800BA22C(func_8080002C_fxsplash25d(arg0), 1);
}

extern s32 D_80800110_fxsplash25d[];
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void func_800FB350(f32*, s32*, f32*);
void func_800E3980(f32*);
void ml_getdiff_vec3f(f32*, f32*, f32*);
void ml_vec3f_set_length(f32 vec[3], f32 target_length);
void ml_vec3f_add(f32[3], f32[3]);
s32 func_800B5BE4(s32);
void func_800BA660(s32, s32, s16);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
s32 func_8080002C_fxsplash25d(f32* arg0) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp28;
    s32 sp24;
    s32 sp20;

    ml_vec3f_copy(sp2C, arg0);
    func_800FB350(sp2C, &sp20, &sp28);
    sp2C[1] = sp28 + 14.0f;
    func_800E3980(sp38);
    ml_getdiff_vec3f(sp44, sp38, sp2C);
    sp44[1] = 0.0f;
    ml_vec3f_set_length(sp44, 20.0f);
    ml_vec3f_add(sp2C, sp44);
    sp24 = func_800B5BE4(4);
    if (sp20) {
        func_800BA660(sp24, sp20, (s16)sp2C[1]);
    }
    return func_800BABB8(sp24, sp2C, NULL, 1.0f, D_80800110_fxsplash25d);
}
