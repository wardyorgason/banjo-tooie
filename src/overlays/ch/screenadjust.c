#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/screenadjust/func_80800000_chscreenadjust.s")

void _glglobalsettings_entrypoint_5(s32*, s32*);

s32 func_8080016C_chscreenadjust(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 sp1C;
    s32 sp18;

    if (arg1 == 0x95) {
        _glglobalsettings_entrypoint_5(&sp1C, &sp18);
        *(f32*)((u8*)arg0 + 0x18) = sp1C;
        *(f32*)((u8*)arg0 + 0x1C) = sp18;
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/screenadjust/func_808001E0_chscreenadjust.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/screenadjust/func_8080037C_chscreenadjust.s")

extern ActorData D_80800430_chscreenadjust;
ActorData* chscreenadjust_entrypoint_0()
{
    return &D_80800430_chscreenadjust;
}
