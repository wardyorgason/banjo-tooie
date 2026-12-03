#include "common.h"

void func_800C8B84(s32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/dance/func_80800000_chjigsawdance.s")

void func_808000AC_chjigsawdance(Actor* arg0)
{
    if (arg0->unk6C_0 != 0)
    {
        func_800C8B84(arg0->unk6C_0);
        arg0->unk6C_0 = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/dance/func_808000F0_chjigsawdance.s")

void chjigsawdance_entrypoint_0(Actor* arg0, s32 arg1)
{
    arg0->unk50 = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/dance/chjigsawdance_entrypoint_1.s")

extern ActorData D_80800488_chjigsawdance;
ActorData* chjigsawdance_entrypoint_2()
{
    return &D_80800488_chjigsawdance;
}
