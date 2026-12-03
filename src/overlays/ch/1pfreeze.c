#include "common.h"

extern ActorData D_80800420_ch1pfreeze;
ActorData* ch1pfreeze_entrypoint_0()
{
    return &D_80800420_ch1pfreeze;
}
void func_8080000C_ch1pfreeze(s32 arg0) 
{
}
extern void* actor_getAdditionalMem(Actor*, u32);
extern s32 func_800F7B9C(s32, u32);

void func_80800014_ch1pfreeze(Actor* arg0)
{
    if ((s32)arg0->unk70_10 < 4) {
        func_800F7B9C(*(s32*)actor_getAdditionalMem(arg0, 0), 0xF);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/1pfreeze/func_80800054_ch1pfreeze.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/1pfreeze/func_8080014C_ch1pfreeze.s")

extern void func_808002D0_ch1pfreeze(Actor*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/1pfreeze/func_80800294_ch1pfreeze.s")
#else
// NONMATCHING: result in $v1 not $v0, and the original keeps a redundant b before `li v0,1`
s32 func_80800294_ch1pfreeze(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 ret = 0;

    if (arg1 == 4) {
        func_808002D0_ch1pfreeze(arg0, 4);
        ret = 1;
    }
    return ret;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/1pfreeze/func_808002D0_ch1pfreeze.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/1pfreeze/ch1pfreeze_entrypoint_1.s")
