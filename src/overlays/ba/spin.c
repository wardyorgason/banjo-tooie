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
#include "core2/1E7D460.h"
#include "core2/1ECA640.h"

void _ncba1p_entrypoint_4(PlayerState *, s32);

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/spin/baspin_entrypoint_2.s")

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
