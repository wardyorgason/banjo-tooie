#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A5DB0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A5EC4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A61D4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A6250.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A69F0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A6B24.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A6DAC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A6EF4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A6FF0.s")

void func_800F7364(s32);

void func_800A7088(Actor *arg0)
{
    func_800F7364(arg0->unk74_7);
}

void func_800A70B0()
{
    func_800FFA88();
}

Actor *func_80106790(Unk80132ED0 *);

void func_800A70D0(s32 arg0, s32 arg1)
{
    Actor *temp_v0;

    temp_v0 = func_80106790((Unk80132ED0 *)arg0);
    temp_v0->unk74_7 = arg1;
}

void func_800A7108(s32 arg0, f32 arg1)
{
    Actor *temp_v0;

    temp_v0 = func_80106790((Unk80132ED0 *)arg0);
    temp_v0->unk58 = arg1;
}

void func_800A7130(s32 arg0, s32 arg1)
{
    Actor *temp_v0;

    temp_v0 = func_80106790((Unk80132ED0 *)arg0);
    temp_v0->unk64_16 = arg1;
}

extern ActorData D_8011A3A0;

ActorData* func_800A7168(void)
{
    return &D_8011A3A0;
}
