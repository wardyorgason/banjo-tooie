#include "common.h"
#include "core2/1EB5980.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EE5DF0.h"
#include "core2/1E99980.h"
#include "core2/1EDAEA0.h"
#include "core2/1EB5E70.h"
#include "gc/dialogcamera.h"

extern f32 D_808003B8_chstoneballcoach[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcoa/func_80800000_chstoneballcoach.s")
#else
// NONMATCHING: case dispatch laid out differently (default inline vs inverted last compare)
s32 func_80800000_chstoneballcoach(Actor* arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x1F:
            func_801015D0(arg0);
            func_800DF744(3, 1);
            return 1;
        case 0x2E:
            *(u8*)((u8*)arg0 + 0x72) = (*(u8*)((u8*)arg0 + 0x72) & 0xFF03) | 4;
            return 1;
        case 0x52:
            _gcdialogcamera_entrypoint_3(D_808003B8_chstoneballcoach, arg0->scale);
            return 1;
        default:
            return 0;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcoa/func_80800090_chstoneballcoach.s")
#else
// NONMATCHING: only the register numbers of the 0x74 load/or differ (t1/t2 vs t2/t3)
void func_80800090_chstoneballcoach(Actor* arg0, s32 arg1, s32 arg2) {
    u8 b;
    u8 a;

    if (arg1 != 0) {
        func_800C05B8(arg1, arg2, arg0->position, arg0->unk0, 0, 0, 0x34);
        a = *(u8*)((u8*)arg0 + 0x72);
        b = *(u8*)((u8*)arg0 + 0x74);
        *(u8*)((u8*)arg0 + 0x72) = (a & 0xFF03) | 8;
        *(u8*)((u8*)arg0 + 0x74) = b | 0x40;
    }
}
#endif

void func_80800100_chstoneballcoach(Actor* arg0) {
    arg0->unk54 = func_8010CD28(arg0);
    if (func_80102CF4(arg0, 1.0f) == 0) {
        func_80102B2C(arg0, 1.0f);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcoa/func_80800140_chstoneballcoach.s")

void func_8080035C_chstoneballcoach(Actor* arg0) {
    func_80101EE4(arg0, rand_f());
}

extern ActorData D_808003D4_chstoneballcoach;
ActorData* chstoneballcoach_entrypoint_0()
{
    return &D_808003D4_chstoneballcoach;
}
