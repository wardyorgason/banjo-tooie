#include "core2/1E76880.h"
#include "ba/yaw.h"
#include "ba/roll.h"
#include "core1/1E2B200.h"
#include "core2/1E6F080.h"
#include "core2/1E75710.h"
#include "core2/1ECB0F0.h"
#include "ba/stick.h"
#include "core2/1ECA640.h"
#include "core2/1ECB9F0.h"

typedef struct ba_unknown_FC_s {
    s32 unk0;
    f32 unk4;
} ba_unknown_FC_s;

s32 func_8009CF90() 
{
    return 0x8;
}

void func_8009CF98(PlayerState *self)
{
    yaw_init(self);
    self->unkFC->unk4 = 0.0f;
    self->unkFC->unk0 = 0;
    func_8009D2D8(self, 1);
}

void func_8009CFD8(PlayerState *self, f32 arg1)
{
    self->unkFC->unk4 = arg1;
}

extern f32 D_80125350;

void func_8009CFE8(PlayerState *self)
{
    f32 x;
    f32 t;

    x = bastick_getX(self);
    if (D_80125350 < mlAbsF(x)) {
        t = func_800F1344(x, 0.0f, 1.0f, 1.0f, 6.0f);
    } else {
        t = 0.0f;
    }
    yaw_setIdeal(self, yaw_getIdeal(self) + t);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76880/func_8009D088.s")

void func_8009D2D8(PlayerState *self, s32 arg1)
{
    self->unkFC->unk0 = arg1;
}

s32 func_8009D2E4(PlayerState *self)
{
    return self->unkFC->unk0;
}

void func_8009D2F0(PlayerState *self, s32 arg1, f32 arg2)
{
    f32 sp34[3];
    f32 sp28[3];

    if (!(func_80096628(self) & 2)) {
        func_800963C0(self, sp34);
        if (arg1) {
            func_800F1B78(sp28, sp34, ml_normalizeAngle_f(yaw_get(self) + 180.0f), arg2);
        } else {
            func_800F1B78(sp28, sp34, yaw_get(self), arg2);
        }
        func_8009BF5C(self, sp28[0]);
        baroll_setIdeal(self, sp28[2]);
    }
}

void func_8009D3A8(PlayerState *self, s32 arg1)
{
    func_8009D2F0(self, arg1, 1.0f);
}
