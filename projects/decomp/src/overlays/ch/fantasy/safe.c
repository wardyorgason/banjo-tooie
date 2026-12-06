#include "common.h"

#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1EDB4D0.h"
#include "core2/1EB45C0.h"
#include "core2/1EB5E70.h"
#include "core2/1EDAEA0.h"
#include "ca/pod.h"
#include "gl/cutDll.h"
#include "core2/1EB2840.h"
#include "core2/1ECA640.h"
#include "core2/1ED4E30.h"
#include "core2/1EBA250.h"
#include "core2/1EDC7B0.h"
#include "su/baddiedialog.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"

extern void func_800C3F48(u32);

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
    /* 0x5C */ u8 pad5C[0x10];
    /* 0x6C */ u8 pad6C[0x02];
    /* 0x6E */ u16 unk6E;
    /* 0x70 */ u8 pad70[0x09];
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

typedef struct {
    f32 a;
    f32 b;
    u8 c;
} ChFantasySafeKey;

extern s32 D_808009AC_chfantasysafe;
extern s32 D_808009D4_chfantasysafe;
extern s32 D_808009DC_chfantasysafe;
extern s32 D_808009F4_chfantasysafe;
extern s32 D_808009FC_chfantasysafe;
extern ChFantasySafeKey D_80800A08_chfantasysafe[];
extern s32 D_80800A98_chfantasysafe;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/safe/func_808001A0_chfantasysafe.s")
#else
// NONMATCHING: frame 88 vs 72 and spill slots, table index arithmetic via shifts instead of multu, .rodata vs jtbl label
void func_808001A0_chfantasysafe(Actor *arg0)
{
    ChFantasySafeActor *self;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 sp40;
    u32 i;
    ChFantasySafeKey *p;
    f32 v;
    f32 t;
    s32 r;

    self = (ChFantasySafeActor *)arg0;
    switch (arg0->unk70_10) {
    case 1:
        _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_808009DC_chfantasysafe, (s32)&D_808009AC_chfantasysafe, 5);
        break;
    case 2:
        if (timer_reachedZero_dupe(&self->unk58)) {
            d = (flag_getValue(0x38B) != 0) ? 1 : 0;
            b = (flag_getValue(0x38A) != 0) ? 1 : 0;
            c = (flag_getValue(0x389) != 0) ? 1 : 0;
            a = (flag_getValue(0x38C) != 0) ? 1 : 0;
            if (a + c + b + d >= 3) {
                self->unk58 = 1.0f;
                func_80101FDC(arg0, 3);
                sp40 = 0x10;
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x13DD, 0, arg0->position, 0);
            } else {
                func_80101FDC(arg0, 1);
                sp40 = 0xE;
            }
            flag_setValueTrue(arg0->unk6C_0 + 0x389);
            _subaddieaudioloop_entrypoint_2(arg0);
            func_800FC6B0(sp40);
            v = self->unk24;
            self->unk34 = v;
            self->unk50 = v;
        } else {
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, (u32*)&D_808009F4_chfantasysafe);
            self->unk50 = ml_map_f(self->unk58, 2.0f, 0.0f, self->unk34, self->unk24);
        }
        break;
    case 3:
        self->unk54 = ml_map_f(self->unk58, 1.0f, 0.0f, 0.0f, 110.0f);
        if (timer_reachedZero_dupe(&self->unk58)) {
            self->unk54 = 110.0f;
            self->unk58 = 3.0f;
            func_80101FDC(arg0, 4);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808009D4_chfantasysafe);
        }
        break;
    case 4:
        if (timer_reachedZero_dupe(&self->unk58)) {
            func_80101FDC(arg0, 5);
            flag_setValueTrue(0x38D);
            _subaddieaudioloop_entrypoint_2(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808009D4_chfantasysafe);
        } else {
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, (u32*)&D_808009FC_chfantasysafe);
        }
        self->unk48 = ml_map_f(self->unk58, 3.0f, 0.0f, 228.0f, 360.0f);
        break;
    case 5:
        func_80103110(arg0, 0);
        break;
    case 6:
        timer_countUp(&self->unk58);
        i = self->unk28;
        p = &D_80800A08_chfantasysafe[i];
        if (p[1].a < self->unk58) {
            self->unk28 = i + 1;
            if (p[1].b == 0.0f) {
                func_800C3F48(0x66538CA0);
                func_800C3F48(0x4CB38CA1);
            } else {
                func_800C3F48(0x66538CA1);
            }
            self->unk79 = (D_80800A08_chfantasysafe[self->unk28].c << 4) | (self->unk79 & 0xFF0F);
            p = &D_80800A08_chfantasysafe[self->unk28];
        }
        t = func_800F12D4(self->unk58, p->a, p[1].a, p->b, p[1].b);
        self->unk48 = ml_mapNormal_f(t, 228.0f, 360.0f);
        self->unk54 = ml_mapNormal_f(t, 0.0f, 110.0f);
        self->unk50 = ml_mapNormal_f(t, 0.0f, 360.0f);
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, (u32*)&D_80800A98_chfantasysafe);
        break;
    }
    r = func_8010262C(arg0->unk0, 2);
    if (r != 0) {
        func_800E0AFC((Unkfunc_800E0960_1 *)r, 0x2A, 1.0f, 0.0f, 0.0f, self->unk54);
        func_800E0AFC((Unkfunc_800E0960_1 *)r, 0x2B, 1.0f, 0.0f, 0.0f, self->unk50);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/safe/func_80800630_chfantasysafe.s")
#else
// NONMATCHING: only register allocation, stack slots and basic-block order differ; every call is the same and in the same order
s32 func_80800630_chfantasysafe(Actor *arg0, s32 arg1, s32 arg2)
{
    ChFantasySafeActor *self;
    s32 idx;
    s32 flags;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    f32 v;

    self = (ChFantasySafeActor *)arg0;
    if (arg1 == 0x1F)
    {
        func_801015D0(arg0);
        if (_glcutDll_entrypoint_20() != 0)
        {
            func_800DF744(1, (((u32)self->unk79 >> 4) & 1) ? 1 : 0);
            func_800DF744(2, (((u32)self->unk79 >> 4) & 2) ? 1 : 0);
            func_800DF744(3, (((u32)self->unk79 >> 4) & 4) ? 1 : 0);
            func_800DF744(4, (((u32)self->unk79 >> 4) & 8) ? 1 : 0);
            return 1;
        }
        func_800DF744(1, (flag_getValue(0x389) != 0) ? 1 : 0);
        func_800DF744(2, (flag_getValue(0x38A) != 0) ? 1 : 0);
        func_800DF744(3, (flag_getValue(0x38B) != 0) ? 1 : 0);
        func_800DF744(4, (flag_getValue(0x38C) != 0) ? 1 : 0);
        return 1;
    }
    if (arg1 != 0x49)
    {
        return 0;
    }
    idx = arg2 - 0x51;
    flags = (func_800DB9B0() != 0 ? 0x100 : 0) | 0x810;
    if (idx >= 4 || idx < 0)
    {
        return 0;
    }
    self->unk58 = 2.0f;
    func_80101FDC(arg0, 2);
    self->unk6E = (self->unk6E & 0xFE00) | (idx & 0x1FF);
    v = D_80800998_chfantasysafe[idx];
    self->unk50 = v;
    self->unk34 = v;
    self->unk24 = D_80800998_chfantasysafe[idx + 1];
    d = (flag_getValue(0x38B) != 0) ? 1 : 0;
    b = (flag_getValue(0x38A) != 0) ? 1 : 0;
    c = (flag_getValue(0x389) != 0) ? 1 : 0;
    a = (flag_getValue(0x38C) != 0) ? 1 : 0;
    if (a + c + b + d >= 3)
    {
        _capod_entrypoint_13(arg0->unk0, NULL, 0, flags);
        return 1;
    }
    _capod_entrypoint_13(arg0->unk0, NULL, 2, flags);
    return 1;
}
#endif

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
