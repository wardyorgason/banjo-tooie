#include "common.h"

/* prototypes for this unit */
s32 func_800B53A4(s32);
void func_800EEC30(f32*, f32, f32, f32);
void func_800BA930(s32, s32, s32, s32, s32, s32, s32);
void func_800BA450(s32, s32, s32, s32, s32, s32, s32);
void func_800BA22C(s32, s32);
s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
void ml_vec3f_apply_scale(f32*, f32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familyfx/chdinofamilyfx_entrypoint_0.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familyfx/func_80800A28_chdinofamilyfx.s")
#else
// NONMATCHING: only stack slot offsets (locals 4 bytes higher) and the lwc1 order differ
void func_80800A28_chdinofamilyfx(s32 arg0, f32 arg1, s32 arg2, s32 arg3)
{
    f32 sp40[3];
    f32 sp34[3];
    s32 handle;

    handle = func_800B53A4(arg2);
    func_800EEC30(sp40, 10.0f, arg1, 200.0f);
    func_800EEC30(sp34, 25.0f, arg1, 300.0f);
    func_800BA930(handle, (s16)(s32)sp40[0], (s16)(s32)sp40[1], (s16)(s32)sp40[2],
                  (s32)sp34[0], (s32)sp34[1], (s32)sp34[2]);
    ml_vec3f_apply_scale(sp40, -0.5f);
    ml_vec3f_apply_scale(sp34, -0.5f);
    func_800BA450(handle, (s16)(s32)sp40[0], -200, (s16)(s32)sp40[2],
                  (s32)sp34[0], -400, (s32)sp34[2]);
    func_800BABB8(handle, (f32*)arg0, NULL, 1.0f, (s32*)arg3);
    func_800BA22C(handle, arg2);
}
#endif
