#include "common.h"

void ml_vec3f_copy(f32 *dst, f32 *src);
s32 func_800C6A7C(f32 *arg0, f32 *arg1, f32 *arg2, s32 arg3);

typedef struct {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ u16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ s32 unk8;
} Unk1ED4440_A;

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4440/func_800FAB50.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4440/func_800FABF4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4440/func_800FACA0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4440/func_800FAD68.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4440/func_800FAE44.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4440/func_800FAF78.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4440/func_800FB040.s")

void func_800FB1B0(f32 *arg0, f32 *arg1, s32 arg2) {
    f32 sp24[3];
    f32 sp18[3];

    ml_vec3f_copy(sp18, arg1);
    func_800C6A7C(arg0, sp18, sp24, arg2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4440/func_800FB1EC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4440/func_800FB2AC.s")

s32 func_800FB338(f32 *arg0, s32 arg1, s32 arg2, f32 *arg3) {
    *arg3 = arg0[1];
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4440/func_800FB350.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4440/func_800FB3C0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4440/func_800FB434.s")

void func_800FB508(Unk1ED4440_A *arg0, Unk1ED4440_A *arg1) {
    arg0->unk0 = arg1->unk0;
    arg0->unk2 = arg1->unk2;
    arg0->unk4 = arg1->unk4;
    arg0->unk8 = arg1->unk8;
    arg0->unk6 = arg1->unk6;
}
