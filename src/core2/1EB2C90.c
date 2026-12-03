#include "core2/1EB2C90.h"

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB2C90/func_800D93A0.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB2C90/func_800D9470.s")
#else
// NONMATCHING: only register allocation and saved-fpr spills differ (no frame in original)
void func_800D9470(f32 arg0[4], f32 arg1[4], f32 arg2[4]) {
    f32 q1_0;
    f32 q1_1;
    f32 q1_2;
    f32 q1_3;
    f32 q2_0;
    f32 q2_1;
    f32 q2_2;
    f32 q2_3;
    f32 temp_f16;
    f32 temp_f18;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f24;

    q1_0 = arg1[0];
    q1_1 = arg1[1];
    q1_2 = arg1[2];
    q1_3 = arg1[3];
    q2_0 = arg2[0];
    q2_1 = arg2[1];
    q2_2 = arg2[2];
    q2_3 = arg2[3];

    temp_f16 = q1_0 * q2_3;
    temp_f18 = q1_1 * q2_2;
    temp_f20 = q1_2 * q2_1;
    temp_f24 = (temp_f16 + temp_f18) - temp_f20;
    temp_f22 = q1_3 * q2_0;
    arg0[0] = temp_f24 + temp_f22;

    temp_f16 = q1_1 * q2_3;
    temp_f18 = q1_0 * q2_2;
    temp_f20 = q1_2 * q2_0;
    temp_f24 = (temp_f16 - temp_f18) + temp_f20;
    temp_f22 = q1_3 * q2_1;
    arg0[1] = temp_f24 + temp_f22;

    temp_f16 = q1_0 * q2_1;
    temp_f18 = q1_1 * q2_0;
    temp_f20 = q1_2 * q2_3;
    temp_f24 = (temp_f16 - temp_f18) + temp_f20;
    temp_f22 = q1_3 * q2_2;
    arg0[2] = temp_f24 + temp_f22;

    temp_f16 = q1_0 * q2_0;
    temp_f18 = q1_1 * q2_1;
    temp_f20 = q1_2 * q2_2;
    temp_f24 = (temp_f16 + temp_f18) + temp_f20;
    temp_f22 = q1_3 * q2_3;
    arg0[3] = temp_f22 - temp_f24;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB2C90/func_800D952C.s")
