#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[0x12];
} GcTransitionEntry;

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
} GcTransitionMapEntry;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 pad9[0x13];
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 unk1D;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ f32 unk24;
} GcTransition;

extern GcTransitionEntry D_80800CB0_gctransitionDll[];
extern GcTransitionEntry D_80800EA4_gctransitionDll[];
extern GcTransitionMapEntry D_8080105C_gctransitionDll[];

s32 map_getCurrent(void);
f32 func_800A8AF0(s32);
u8 func_800E6A00(void);
void func_808000D8_gctransitionDll(GcTransition *this, s32 arg1, GcTransitionEntry *arg2);

GcTransitionEntry *func_80800000_gctransitionDll(s32 arg0) {
    GcTransitionEntry *e;

    for (e = D_80800CB0_gctransitionDll; e->unk0 != 0; e++) {
        if (arg0 == e->unk0) {
            return e;
        }
    }
    return NULL;
}

GcTransitionMapEntry *func_8080004C_gctransitionDll(s32 arg0) {
    GcTransitionMapEntry *e;

    for (e = D_8080105C_gctransitionDll; e->unk0 != 0; e++) {
        if (arg0 == e->unk0) {
            return e;
        }
    }
    return e;
}

void func_80800098_gctransitionDll(GcTransition *this, f32 *arg1) {
    *arg1 *= func_800A8AF0(this->unk0) * 0.75f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/transitionDll/func_808000D8_gctransitionDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/transitionDll/gctransitionDll_entrypoint_0.s")

void gctransitionDll_entrypoint_1(GcTransition *this) {
    GcTransitionEntry *e;

    e = func_80800000_gctransitionDll(func_8080004C_gctransitionDll(map_getCurrent())->unk2);
    func_808000D8_gctransitionDll(this, e->unk1, e);
}

s32 gctransitionDll_entrypoint_2(GcTransition *this) {
    return this->unk1C == 1;
}

s32 gctransitionDll_entrypoint_3(GcTransition *this) {
    return this->unk1C != 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/transitionDll/gctransitionDll_entrypoint_4.s")

void gctransitionDll_entrypoint_5(GcTransition *this) {
    func_808000D8_gctransitionDll(this, 1, NULL);
}

void gctransitionDll_entrypoint_6(GcTransition *this) {
    GcTransitionEntry *e;

    e = func_80800000_gctransitionDll(func_8080004C_gctransitionDll(map_getCurrent())->unk3);
    func_808000D8_gctransitionDll(this, e->unk1, e);
}

void gctransitionDll_entrypoint_7(GcTransition *this, s32 arg1) {
    func_808000D8_gctransitionDll(this, D_80800EA4_gctransitionDll[arg1].unk1, &D_80800EA4_gctransitionDll[arg1]);
}

void gctransitionDll_entrypoint_8(GcTransition *this, s32 arg1) {
    this->unk8 = 0;
    this->unk20 = 0;
    this->unk0 = arg1;
    this->unk1C = 0;
    this->unk24 = 0.0f;
    this->unk1D = func_800E6A00();
    func_808000D8_gctransitionDll(this, 1, NULL);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/transitionDll/gctransitionDll_entrypoint_9.s")
