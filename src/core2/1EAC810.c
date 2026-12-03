#include "common.h"

extern s32 func_800BDC5C(void);

s32 func_800D2F20(void) {
    return func_800BDC5C() * 4;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D2F44.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D3104.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D34A0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D3524.s")

extern u8 D_8011B562[];

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D3574.s")

u8 func_800D35BC(s32 arg0) {
    return D_8011B562[arg0 * 8];
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D35D0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D36A8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D36C4.s")

extern s32 func_800D6C34(s32);

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 pad2;
    /* 0x4 */ u32 unk4;
} Struct_8011B560;

extern Struct_8011B560 D_8011B560[];

s32 func_800D3724(s32 arg0) {
    s32 ret;

    if (D_8011B560[arg0].unk4 != 0) {
        ret = func_800D6C34(D_8011B560[arg0].unk0);
    } else {
        ret = 1;
    }
    return ret;
}
