#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/swappy/func_80800000_chswappy.s")

extern void func_80101FDC(Actor*, u32);
extern void _subaddieDll_entrypoint_4(Actor*, u32);

void func_808000B0_chswappy(Actor* arg0, s32 arg1)
{
    func_80101FDC(arg0, arg1);
    switch (arg1)
    {
        case 1:
            _subaddieDll_entrypoint_4(arg0, 0);
        case 2:
            break;
        case 3:
            break;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/swappy/func_80800108_chswappy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/swappy/func_80800234_chswappy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/swappy/func_80800300_chswappy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/swappy/func_808003DC_chswappy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/swappy/chswappy_entrypoint_0.s")

extern ActorData D_808006D4_chswappy;
ActorData* chswappy_entrypoint_1()
{
    return &D_808006D4_chswappy;
}
