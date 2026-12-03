#include "common.h"

#include "ba/spin.h"
#include "ba/fpctrl.h"
#include "ba/yaw.h"
#include "ba/timer.h"
#include "ba/anim.h"

#include "core1/1E2B200.h"
#include "core2/1E67DA0.h"
#include "core2/1E6B900.h"
#include "core2/1E6E870.h"
#include "core2/1E75620.h"
#include "core2/1E75710.h"
#include "core2/1E75920.h"
#include "core2/1E76CC0.h"
#include "core2/1E78BF0.h"
#include "core2/1E7BFA0.h"
#include "core2/1E7D460.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECA640.h"
#include "ba/physics.h"
#include "ba/react.h"
#include "ba/roll.h"

void _ncba1p_entrypoint_4(PlayerState *, s32);
s32 func_800A32EC(PlayerState *);

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[2];
    f32 unk4;
} BaSpinState;

typedef struct {
    u8 pad0[0x118];
    BaSpinState *unk118;
} BaSpinLocal;

s32 baspin_entrypoint_0() 
{
    return 0x8;
}

void baspin_entrypoint_1(PlayerState *self) 
{
    if (((BaSpinLocal *)self)->unk118->unk1 == 1) {
        if (_bafpctrl_entrypoint_4(self) == 3) {
            _ncba1p_entrypoint_4(func_800A4CA8(self), 1);
        }
    }
    func_8009BD88(self);
    func_8008E95C(self);
    func_800951B4(self);
    yaw_setIdeal(self, func_80092BE8(self));
    yaw_applyIdeal(self);
    func_800931AC(self, 1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/spin/baspin_entrypoint_2.s")
#else
// NONMATCHING: only the register of the final state-pointer load differs (t2/t3 vs v0/t2)
void baspin_entrypoint_2(PlayerState *self, s32 arg1, f32 arg2, s32 arg3, s32 arg4) {
    f32 sp4C;
    f32 sp40[3];
    f32 sp34[3];
    BaSpinState *p;

    ((BaSpinLocal *)self)->unk118->unk1 = arg4;
    ((BaSpinLocal *)self)->unk118->unk0 = arg3;
    _bareact_entrypoint_1(self, func_80099A58(self));
    baanim_playForDuration_once(self, arg1, arg2);
    if (func_800A32EC(self) != 3) {
        func_8009D9D4(self);
    }
    player_getCoords(self, sp40);
    func_800A32C4(self, sp34);
    func_800F1E6C(sp34, sp40, &sp4C);
    yaw_setIdeal(self, sp4C);
    yaw_applyIdeal(self);
    baroll_setIdeal(self, 0.0f);
    func_8009BF5C(self, 0.0f);
    ((BaSpinLocal *)self)->unk118->unk4 = yaw_get(self);
    func_800931AC(self, 3);
    func_8009328C(self, ((BaSpinLocal *)self)->unk118->unk4);
    baphysics_set_target_horizontal_velocity(self, _bareact_entrypoint_4(self));
    baphysics_set_target_yaw(self, sp4C);
    baphysics_set_horizontal_velocity(self, sp4C, baphysics_get_target_horizontal_velocity(self));
    func_8009FFD8(self, 1, 1, 2, 3);
    func_8008E944(self);
    func_8009514C(self);
    _batimer_set(self, 0xB, 1.5f);
    p = ((BaSpinLocal *)self)->unk118;
    if (p->unk1 == 1) {
        if (_bafpctrl_entrypoint_4(self) == 3) {
            _ncba1p_entrypoint_4(func_800A4CA8(self), 0);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/spin/baspin_entrypoint_3.s")
#else
// NONMATCHING: stack slot offsets (52/48 vs 48/44), register choice, branch-likely, ret spilled
s32 baspin_entrypoint_3(PlayerState *self) {
    f32 sp30;
    f32 sp2C;
    s32 ret;
    BaSpinState *p;

    p = ((BaSpinLocal *)self)->unk118;
    sp30 = p->unk4 + 360.0f * (f32)p->unk0 + 180.0f;
    sp2C = ml_map_f(_batimer_get(self, 0xB), 0.0f, 1.5f, 1.0f, 0.0f) * 90.0f;
    sp2C = func_80013970(sp2C) * sp30;
    func_8009328C(self, sp2C);
    p = ((BaSpinLocal *)self)->unk118;
    if (p->unk1 == 1) {
        if (_bafpctrl_entrypoint_4(self) == 3) {
            yaw_setIdeal(self, sp2C);
            yaw_applyIdeal(self);
        }
    }
    _batimer_decrement(self, 0xB);
    if (baanim_isAt(self, 0.5f)) {
        func_800951B4(self);
    }
    ret = 1;
    if (_batimer_get(self, 0xB) == 0.0f && baanim_isStopped(self)) {
        ret = 2;
    }
    return ret;
}
#endif
