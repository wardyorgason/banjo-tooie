#include "bs/splitup.h"
#include "ba/anim.h"
#include "ba/duo.h"
#include "ba/timer.h"
#include "core2/1E77A20.h"

extern s32 D_80800700_bssplitup[];
extern s32 D_80800710_bssplitup[];
extern s32 D_80800720_bssplitup[];
extern s32 D_80800730_bssplitup[];
extern s32 D_80800740_bssplitup[];

void _baduo_entrypoint_16(PlayerState *);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/splitup/bssplitup_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/splitup/bssplitup_entrypoint_1.s")

void bssplitup_entrypoint_2(PlayerState *self) {
    _baduo_entrypoint_7(self, 3);
    if (bs_getNextState(self) != 0x5A) {
        _sudialog_entrypoint_0(0x4F5, 0xC);
    }
}

s32 bssplitup_entrypoint_3(s32 idx) {
    return D_80800700_bssplitup[idx];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/splitup/func_8080012C_bssplitup.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/splitup/bssplitup_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/splitup/bssplitup_entrypoint_5.s")

void bssplitup_entrypoint_6(PlayerState *self) {
    _baduo_entrypoint_7(self, 3);
    func_800F8EE4(self->unk184);
}

s32 bssplitup_entrypoint_7(s32 idx) {
    return D_80800710_bssplitup[idx];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/splitup/bssplitup_entrypoint_8.s")

void bssplitup_entrypoint_9(PlayerState *self) {
    s32 next_state = 0;

    if (_batimer_decrement(self, 0)) {
        _baduo_entrypoint_16(self);
        next_state = 0xB9;
    }
    bs_setState(self, next_state);
}

void bssplitup_entrypoint_10(s32 arg0) {}

s32 bssplitup_entrypoint_11(s32 idx) {
    return D_80800720_bssplitup[idx];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/splitup/bssplitup_entrypoint_12.s")

void bssplitup_entrypoint_13(PlayerState *self) {
    s32 next_state = 0;

    if (baanim_isStopped(self)) {
        next_state = 1;
    }
    bs_setState(self, next_state);
}

void bssplitup_entrypoint_14(s32 arg0)
{
    func_800A0CF4(arg0,0);
}

s32 bssplitup_entrypoint_15(s32 idx) {
    return D_80800730_bssplitup[idx];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/splitup/bssplitup_entrypoint_16.s")

void bssplitup_entrypoint_17(PlayerState *self) {
    s32 next_state = 0;

    if (baanim_isStopped(self)) {
        next_state = 1;
    }
    bs_setState(self, next_state);
}

void bssplitup_entrypoint_18(s32 arg0)
{
    func_800A0CF4(arg0,0);
}

s32 bssplitup_entrypoint_19(s32 idx) {
    return D_80800740_bssplitup[idx];
}
