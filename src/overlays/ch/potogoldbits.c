#include "common.h"

extern s32 _chswitch_entrypoint_7(Actor*, s32);
extern void _chswitch_entrypoint_8(Actor*, s32);

void func_80800000_chpotogoldbits(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, 0xA2D);
    _chswitch_entrypoint_8(arg0, 0x601);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldbits/func_80800030_chpotogoldbits.s")

extern ActorData D_80800920_chpotogoldbits;
ActorData* chpotogoldbits_entrypoint_0()
{
    return &D_80800920_chpotogoldbits;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldbits/func_8080007C_chpotogoldbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldbits/func_80800188_chpotogoldbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldbits/func_80800618_chpotogoldbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldbits/chpotogoldbits_entrypoint_1.s")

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
