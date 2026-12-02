#include "core2/1E76880.h"
#include "ba/yaw.h"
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

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76880/func_8009D2F0.s")

void func_8009D3A8(PlayerState *self, s32 arg1)
{
    func_8009D2F0(self, arg1, 1.0f);
}
