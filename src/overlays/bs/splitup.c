#include "bs/splitup.h"
#include "ba/anim.h"
#include "ba/duo.h"
#include "ba/timer.h"
#include "core2/1E77A20.h"
#include "core2/1ECD170.h"
#include "core2/1E7BFA0.h"
#include "core2/1E6B900.h"
#include "ba/stick.h"
#include "core2/1E78BF0.h"
#include "ba/physics.h"
#include "ba/packctrl.h"
#include "ba/yaw.h"
#include "core2/1E79FD0.h"
#include "core2/1E76CC0.h"

extern s32 D_80800700_bssplitup[];
extern s32 D_80800710_bssplitup[];
extern s32 D_80800720_bssplitup[];
extern s32 D_80800730_bssplitup[];
extern s32 D_80800740_bssplitup[];

void _baduo_entrypoint_16(PlayerState *);
void func_8080012C_bssplitup(PlayerState *, s32);

void bssplitup_entrypoint_0(PlayerState *self) {
    player_setTransformation(self, 0xA);
    _bapackctrl_entrypoint_5(self, 3);
    baanim_playForDuration_onceSmooth(self, 0xA2, 2.2f);
    func_8009FFD8(self, 1, 1, 3, 2);
    func_8009B94C(self, NULL);
    func_8009BA9C(self, NULL);
}

void bssplitup_entrypoint_1(PlayerState *self) {
    s32 next_state = 0;

    if (baanim_isStopped(self)) {
        next_state = 1;
        if (character_getActiveIndex() != self->unk184) {
            func_800F457C(self, 2);
        }
    }
    bs_setState(self, next_state);
}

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

void bssplitup_entrypoint_4(PlayerState *self) {
    player_setTransformation(self, 0xB);
    func_800A38F0(self, 0, 0);
    func_80092778(self);
    bastick_func_8009F258(self);
    self->unk15C.word = 0;
    func_8080012C_bssplitup(self, 1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/splitup/bssplitup_entrypoint_5.s")

void bssplitup_entrypoint_6(PlayerState *self) {
    _baduo_entrypoint_7(self, 3);
    func_800F8EE4(self->unk184);
}

s32 bssplitup_entrypoint_7(s32 idx) {
    return D_80800710_bssplitup[idx];
}

void bssplitup_entrypoint_8(PlayerState *self) {
    baanim_playForDuration_loopSmooth(self, 0x6F, 5.5f);
    func_8009FFD8(self, 1, 1, 3, 2);
    func_8009B94C(self, NULL);
    func_8009BA9C(self, NULL);
    _batimer_set(self, 0, 0.1f);
}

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

void bssplitup_entrypoint_12(PlayerState *self) {
    baanim_playForDuration_once(self, 0x296, 0.8f);
    func_8009FFD8(self, 1, 1, 3, 2);
    func_8009B94C(self, NULL);
    baphysics_set_horizontal_velocity(self, ml_normalizeAngle_f(yaw_get(self) + 180.0f), 800.0f);
    func_800A0CF4(self, 1);
    func_8009DF18(self, 0x3EA, 1.0f, 0x6D60);
}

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

void bssplitup_entrypoint_16(PlayerState *self) {
    baanim_playForDuration_once(self, 0x292, 0.8f);
    func_8009FFD8(self, 1, 1, 3, 2);
    func_8009B94C(self, NULL);
    baphysics_set_horizontal_velocity(self, yaw_get(self), 800.0f);
    func_800A0CF4(self, 1);
    func_8009DF18(self, 0x3EA, 1.0f, 0x6D60);
}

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
