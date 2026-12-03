#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hagstraindoor/func_80800000_chhagstraindoor.s")

void func_80103140(Actor*, u16, u16);
s32 _chdoor_entrypoint_1(Actor*, s32, s32);

void func_808000D4_chhagstraindoor(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x95) {
        func_80103140(arg0, (arg0->unk74_7 == 0x32) ? 0x94F : 0x950, 0);
    }
    _chdoor_entrypoint_1(arg0, arg1, arg2);
}

extern ActorData D_80800150_chhagstraindoor;
ActorData* chhagstraindoor_entrypoint_0()
{
    return &D_80800150_chhagstraindoor;
}
