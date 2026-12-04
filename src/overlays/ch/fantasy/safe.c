#include "common.h"

#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1EDB4D0.h"
#include "gl/cutDll.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ u8 pad2C[0x08];
    /* 0x34 */ f32 unk34;
    /* 0x38 */ u8 pad38[0x10];
    /* 0x48 */ f32 unk48;
    /* 0x4C */ u8 pad4C[0x04];
    /* 0x50 */ f32 unk50;
    /* 0x54 */ f32 unk54;
    /* 0x58 */ f32 unk58;
    /* 0x5C */ u8 pad5C[0x1D];
    /* 0x79 */ u8 unk79;
} ChFantasySafeActor;

extern f32 D_80800998_chfantasysafe[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/safe/func_80800000_chfantasysafe.s")
#else
// NONMATCHING: only the flag-result spill slots differ (32/36(sp) here vs 36/44(sp)); same calls in the same order
void func_80800000_chfantasysafe(Actor *arg0)
{
    ChFantasySafeActor *self;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    f32 v;

    self = (ChFantasySafeActor *)arg0;
    ml_vec3f_assign_value(arg0->position, 4539.4f, -748.6f, 2277.6f);
    if (_glcutDll_entrypoint_20() != 0)
    {
        self->unk79 = self->unk79 & 0xFF0F;
        self->unk28 = 0;
        self->unk34 = 0.0f;
        self->unk24 = 0.0f;
        self->unk50 = 0.0f;
        self->unk54 = 0.0f;
        self->unk58 = 0.0f;
        self->unk48 = 228.0f;
        func_80101FDC(arg0, 6);
        return;
    }
    if (flag_getValue(0x38D) != 0)
    {
        self->unk48 = 360.0f;
        self->unk50 = 0.0f;
        self->unk54 = 110.0f;
        func_80101FDC(arg0, 5);
        return;
    }
    d = (flag_getValue(0x38B) != 0) ? 1 : 0;
    b = (flag_getValue(0x38A) != 0) ? 1 : 0;
    c = (flag_getValue(0x389) != 0) ? 1 : 0;
    a = (flag_getValue(0x38C) != 0) ? 1 : 0;
    v = D_80800998_chfantasysafe[a + c + b + d];
    self->unk34 = v;
    self->unk24 = v;
    self->unk50 = v;
    self->unk54 = 0.0f;
    self->unk48 = 228.0f;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/safe/func_808001A0_chfantasysafe.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/safe/func_80800630_chfantasysafe.s")

extern ActorData D_80800AA0_chfantasysafe;
ActorData* chfantasysafe_entrypoint_0()
{
    return &D_80800AA0_chfantasysafe;
}
extern ActorData D_80800AE8_chfantasysafe;
ActorData* chfantasysafe_entrypoint_1()
{
    return &D_80800AE8_chfantasysafe;
}
