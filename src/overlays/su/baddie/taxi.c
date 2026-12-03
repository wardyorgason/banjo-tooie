#include "common.h"
#include "su/baddieDll.h"
#include "su/baddiefade.h"
#include "core2/1EC8070.h"
#include "core2/1EC3810.h"
#include "su/baddieaudioquick.h"
#include "core2/1E93440.h"
#include "core2/1EE5DF0.h"
#include "core2/1ECB0F0.h"
#include "core2/1E691A0.h"
#include "core2/1ECB9F0.h"

void *func_8010410C(void);
void func_800CB6B4(s32, f32 *, s32, s32);
void func_800DFF64(Actor *, s32, f32 *);
void func_801078DC(Actor *, void *);
s32 func_800CB4D0(s32, void *, s32);
void func_800CB764(s32, f32 *, s32, s32, s32);
void func_800CB70C(s32);

extern s16 D_80800DB4_subaddietaxi[];
extern s32 D_80800D50_subaddietaxi[];
extern s32 D_80800D74_subaddietaxi[];

typedef struct {
    u8 pad0[0x20];
    s16 unk20;
} Unk80800B74_subaddietaxi;

typedef struct {
    u8 pad0[0x34];
    f32 unk34;
} Unk80800AC4_subaddietaxi;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x30];
    s32 unk48;
    u8 pad4C[0x2A];
    u16 unk76;
} Unk80800C00_subaddietaxi;

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_1.s")

s32 func_80800220_subaddietaxi(Actor *arg0, f32 arg1) {
    f32 sp24[3];
    f32 yaw;
    f32 temp;

    func_8010D254(sp24);
    temp = func_800F1DF4(sp24, arg0->position);
    yaw = func_80090010();
    return mlAbsF(func_800F1DCC(yaw, temp)) < arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_2.s")

void subaddietaxi_entrypoint_3(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_5.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_6.s")
#else
// NONMATCHING: the float read back from the home slot lands in $f12 instead of $f0
typedef struct {
    f32 v;
} SubaddietaxiF32Arg;

void subaddietaxi_entrypoint_6(Actor *arg0, SubaddietaxiF32Arg arg1) {
    f32 sp1C[3];

    ml_vec3f_assign_value(sp1C, arg1.v, arg1.v, arg1.v);
    func_800DFF64(arg0, 0x12, sp1C);
}
#endif

typedef struct {
    f32 unk0[3];
    u8 padC[0xC];
    f32 unk18;
} Unk8080057C_subaddietaxi;

Actor *func_80106790(Unk80132ED0 *);
AnimCtrl *func_80104248(Actor *);
void func_8008AEE4(AnimCtrl *, s32);
void func_8008AF04(AnimCtrl *, s32);
void _subaddiefade_entrypoint_1(Actor *, s32);
extern void _subaddietaxi_entrypoint_6();

void subaddietaxi_entrypoint_7(Unk80132ED0 *arg0) {
    Actor *self;
    Unk8080057C_subaddietaxi *p;
    AnimCtrl *anim;
    f32 one;

    self = func_80106790(arg0);
    p = func_8010410C();
    anim = func_80104248(self);
    ml_vec3f_copy(p->unk0, self->position);
    p->unk18 = self->scale;
    func_8008AEE4(anim, (s32)_subaddietaxi_entrypoint_6);
    one = 1.0f;
    func_8008AF04(anim, *(s32 *)&one);
    _subaddiefade_entrypoint_1(self, 0xFF);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_8.s")

void subaddietaxi_entrypoint_9(Actor *arg0, s32 arg1) {
    if (arg0->unk64_17) {
        return;
    }
    func_800CB6B4(arg1, arg0->position, ((Unk80800C00_subaddietaxi *)arg0)->unk48, map_getCurrent());
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_10.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_11.s")

s32 subaddietaxi_entrypoint_12(Actor *arg0, s32 arg1) {
    return ((Unk80800AC4_subaddietaxi *)arg0)->unk34 == 0.0f;
}

s32 subaddietaxi_entrypoint_13(Actor *arg0, s32 arg1, s32 *arg2, s32 arg3) {
    s32 ret;
    Unk80800C00_subaddietaxi *self = (Unk80800C00_subaddietaxi *)arg0;

    ret = func_800CB4D0(arg1, (void *)arg2, arg3);
    if (ret) {
        func_800CB764(arg1, arg0->position, self->unk48, map_getCurrent(), (u32)self->unk76 >> 7);
        func_800CB70C(arg1);
    }
    ((Actor *)self)->unk14 = 0x420021;
    return ret;
}

void subaddietaxi_entrypoint_14(Actor *arg0, s32 arg1) {
    ((Unk80800B74_subaddietaxi *)func_8010410C())->unk20 = 0;
    _subaddieDll_entrypoint_4(arg0, 1);
}

s32 subaddietaxi_entrypoint_15(Actor *arg0, s32 arg1) {
    func_801078DC(arg0, (u8 *)func_8010410C() + 0x20);
    if (_subaddiefade_entrypoint_0(arg0) == 0xFF) {
        _subaddieDll_entrypoint_4(arg0, 0);
        return 1;
    }
    return 0;
}

void func_80800C00_subaddietaxi(Actor *arg0) {
    func_800BBCB8(arg0->position, arg0->position, 1.0f, 6, &D_80800D74_subaddietaxi);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800D50_subaddietaxi);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_16.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/func_80800CF0_subaddietaxi.s")
