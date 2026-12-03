#include "common.h"

void func_800E8830(u8, f32*);
void func_800E87E0(u8);

void func_80800000_chlighthalo(u8* arg0)
{
    u8 v = arg0[0x34];

    if (v) {
        func_800E8830(v, (f32*)(arg0 + 4));
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/light/halo/func_80800030_chlighthalo.s")
#else
// NONMATCHING: only register numbers differ (v0/a1 vs a1/a2)
void func_80800030_chlighthalo(u8* arg0)
{
    s32 v = arg0[0x34];

    if (v != 0) {
        func_800E87E0(v);
        arg0[0x34] = 0;
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/light/halo/func_80800068_chlighthalo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/light/halo/func_80800448_chlighthalo.s")

void func_80800630_chlighthalo(s32 arg0) 
{
}
extern ActorData D_808006A8_chlighthalo;
ActorData* chlighthalo_entrypoint_0()
{
    return &D_808006A8_chlighthalo;
}
