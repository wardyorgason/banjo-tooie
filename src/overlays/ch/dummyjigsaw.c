#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dummyjigsaw/func_80800000_chdummyjigsaw.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dummyjigsaw/func_80800128_chdummyjigsaw.s")
#else
// NONMATCHING: result in v1 vs v0, sw a2 hoisted before the bne delay slot, return path merged
s32 func_80800128_chdummyjigsaw(Actor* arg0, s32 arg1, u32 arg2)
{
    s32 ret = 0;

    if (arg1 == 0x3E)
    {
        if (arg0->unk64_20)
        {
            func_800FFA88(arg0->unk0);
            ret = 1;
        }
    }
    return ret;
}
#endif

extern ActorData D_80800190_chdummyjigsaw;
ActorData* chdummyjigsaw_entrypoint_0()
{
    return &D_80800190_chdummyjigsaw;
}
