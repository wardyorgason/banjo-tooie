#include "common.h"

void *func_800DE448(f32 *position, f32 *arg1, f32 scale, f32 *arg3, s32 arg4);
f32 func_800DF428(f32);
void func_800DF830(s32);
void func_800DF3E0();
void func_800DF7E8(u8);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void func_800E24F8(s32, s32, s32);
void func_800E2588(u32);
s32 func_800BFC34(s32 arg0);
s32 func_800BFC94(s32 arg0);
s32 func_800D2F20(void);
void func_800E249C(s32);
void func_800E24C0(s32);
s32 func_800AF5A8(s32);
void func_800E2AA4(s32, s32, s32, s32, f32 *, f32 *);

void func_800BFAD0(s32 arg0, f32 *arg1, f32 *arg2, f32 arg3, s32 arg4) {
    s32 sp24;

    sp24 = func_800BFC34(arg4);
    func_800DF428((f32)func_800D2F20());
    func_800DF470(1);
    func_800DF830(1);
    func_800DF3E0();
    func_800DF7E8(func_800D731C(arg4));
    func_800DE448(arg1, arg2, arg3, NULL, sp24);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E993C0/func_800BFB58.s")
#else
// NONMATCHING: the colour-index select branches the opposite way (bnez/li 1 first vs beqz/li 3 first), same values
void func_800BFB58(s32 arg0, f32 *arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    f32 sp2C[3];
    s32 r;

    r = func_800BFC94(arg3);
    ml_vec3f_assign_value(sp2C, arg2, arg2, arg2);
    func_800E249C(func_800D2F20());
    func_800E24C0(1);
    func_800E24F8(0xFF - (arg4 << 4), 0xFF - (arg5 << 4), 0xFF - (arg6 << 4));
    func_800E2588(((func_800AF5A8(r) & 0xB00) == 0) ? 3 : 1);
    func_800E2AA4(arg0, r, arg8, arg7, arg1, sp2C);
}
#endif

s32 func_800BFC34(s32 arg0)
{
    return asset_load(arg0);
}

void func_800BFC54()
{
    func_800D6B0C();
}

void func_800BFC74()
{
    func_800D62E4();
}

s32 func_800BFC94(s32 arg0)
{
    return asset_load(arg0);
}

void func_800BFCB4(void) {
}

void func_800BFCBC(void) {
}

void func_800BFCC4(s32 arg0) {
}
