#include "common.h"
#include "su/baddieDll.h"
#include "su/baddiefade.h"
#include "core2/1EC8070.h"
#include "core2/1EC3810.h"
#include "su/baddieaudioquick.h"
#include "core2/1E93440.h"

void *func_8010410C(void);
void func_800CB6B4(s32, f32 *, s32, s32);
void func_800DFF64(Actor *, s32, f32 *);
void func_801078DC(Actor *, void *);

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
    u8 pad0[0x20];
    s16 unk20;
    u8 pad22[0x26];
    s32 unk48;
} Unk80800C00_subaddietaxi;

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/func_80800220_subaddietaxi.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_2.s")

void subaddietaxi_entrypoint_3(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_5.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_6.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_7.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_13.s")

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
