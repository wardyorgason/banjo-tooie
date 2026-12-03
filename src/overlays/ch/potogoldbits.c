#include "common.h"

extern s32 _chswitch_entrypoint_7(Actor*, s32);
extern void _chswitch_entrypoint_8(Actor*, s32);
extern s32 _chswitch_entrypoint_10(Actor*, s32, s32);

void func_80800000_chpotogoldbits(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, 0xA2D);
    _chswitch_entrypoint_8(arg0, 0x601);
}

s32 func_80800030_chpotogoldbits(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 7) {
        event_sendToActorsOfType(0x408, 7, 0);
        return 1;
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}

extern ActorData D_80800920_chpotogoldbits;
ActorData* chpotogoldbits_entrypoint_0()
{
    return &D_80800920_chpotogoldbits;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldbits/func_8080007C_chpotogoldbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldbits/func_80800188_chpotogoldbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldbits/func_80800618_chpotogoldbits.s")

void chpotogoldbits_entrypoint_1(Actor* arg0, s32 arg1)
{
    event_sendToActorsOfType(0x408, 8, 0);
}

extern ActorData D_80800988_chpotogoldbits;
ActorData* chpotogoldbits_entrypoint_2()
{
    return &D_80800988_chpotogoldbits;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldbits/func_80800810_chpotogoldbits.s")

extern ActorData D_808009D0_chpotogoldbits;
ActorData* chpotogoldbits_entrypoint_3()
{
    return &D_808009D0_chpotogoldbits;
}
