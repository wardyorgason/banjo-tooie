#include "common.h"

extern ActorData D_808000B0_chlavafall;
ActorData* chlavafall_entrypoint_0()
{
    return &D_808000B0_chlavafall;
}
void func_8080000C_chlavafall(Actor *arg0) {
    arg0->unk7A_14 = 2;
}

extern s32 func_800F6AA4(s32);
extern s32 func_800F79DC(s32, s32, Unk80132ED0*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/fall/func_80800020_chlavafall.s")
#else
// NONMATCHING: branch-likely (bnel) vs bnez for the 0x24>>22 test, frame 0x18 vs 0x20 with arg2 spilled
// to 0x20(sp) instead of 0x1C(sp), and the original has an extra unreachable `b; li v0,1` tail. Same loads,
// shifts, constants, the two calls in the same order, and every store.
s32 func_80800020_chlavafall(Actor *arg0, s32 arg1, ActorData *arg2) {
    if (arg1 == 0x3E) {
        if ((*(u32 *)((u8 *)arg2 + 0x24) >> 22) == 0) {
            if (func_800F6AA4((u32)*(u16 *)((u8 *)arg2 + 0x1A) >> 5) == 0) {
                func_800F79DC((u32)*(u16 *)((u8 *)arg2 + 0x1A) >> 5, 4, arg0->unk0);
            }
        }
        return 1;
    }
    return 0;
}
#endif
