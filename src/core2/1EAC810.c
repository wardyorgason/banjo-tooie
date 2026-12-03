#include "common.h"

extern s32 func_800BDC5C(void);

s32 func_800D2F20(void) {
    return func_800BDC5C() * 4;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D2F44.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D3104.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D34A0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D3524.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D3574.s")

extern u8 D_8011B562[];

u8 func_800D35BC(s32 arg0) {
    return D_8011B562[arg0 * 8];
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D35D0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D36A8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D36C4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D3724.s")
