#include "common.h"

f32 func_800C6920(s32, f32, f32, s32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quicksandbaddy/func_80800000_chquicksandbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quicksandbaddy/func_80800140_chquicksandbaddy.s")

f32 func_80800CC0_chquicksandbaddy(Actor *arg0)
{
    f32 ret;

    ret = func_800C6920((s32)arg0->position, 500.0f, -500.0f, 0) + arg0->unk54;
    return ret;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quicksandbaddy/func_80800CFC_chquicksandbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quicksandbaddy/func_80800DBC_chquicksandbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quicksandbaddy/chquicksandbaddy_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quicksandbaddy/func_80800FC8_chquicksandbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quicksandbaddy/func_808010A0_chquicksandbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quicksandbaddy/func_80801154_chquicksandbaddy.s")

extern ActorData D_808013D8_chquicksandbaddy;
ActorData* chquicksandbaddy_entrypoint_1()
{
    return &D_808013D8_chquicksandbaddy;
}
