#include "common.h"

f32 func_800C6920(s32, f32, f32, s32);
s32 map_getCurrent(void);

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

s32 func_808010A0_chquicksandbaddy(u8 *arg0)
{
    switch (map_getCurrent()) {
    case 0xB9:
    case 0xC4:
        arg0[0] = 0xC8;
        arg0[1] = 0xA0;
        arg0[2] = 0x32;
        return 1;
    case 0x100:
    case 0x10F:
    case 0x15C:
        arg0[0] = 0xB4;
        arg0[1] = 0xB4;
        arg0[2] = 0xB4;
        return 1;
    case 0x106:
        arg0[0] = 0x32;
        arg0[1] = 0xA0;
        arg0[2] = 0x32;
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quicksandbaddy/func_80801154_chquicksandbaddy.s")

extern ActorData D_808013D8_chquicksandbaddy;
ActorData* chquicksandbaddy_entrypoint_1()
{
    return &D_808013D8_chquicksandbaddy;
}
