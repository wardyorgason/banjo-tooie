#include "common.h"

typedef struct {
    s16 unk0;
    u8 pad2[2];
    s32 unk4;
    u8 unk8;
    u8 pad9[4];
    u8 unkD;
    u8 padE[4];
    u8 unk12;
    u8 unk13;
    u8 unk14;
    u8 unk15;
    u8 pad16[0xE];
} StatusDllData;

extern StatusDllData D_8012B3FC;

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/statusDll/gcstatusDll_entrypoint_0.s")

void gcstatusDll_entrypoint_1(s32 arg0) {
    D_8012B3FC.unk4 = arg0;
}

void gcstatusDll_entrypoint_2(s32 arg0) {
    D_8012B3FC.unk8 = arg0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/statusDll/gcstatusDll_entrypoint_3.s")

void gcstatusDll_entrypoint_4(s32 arg0) {
    D_8012B3FC.unkD = arg0;
}

void gcstatusDll_entrypoint_5(s32 arg0) {
    D_8012B3FC.unk12 = arg0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/statusDll/gcstatusDll_entrypoint_6.s")

void gcstatusDll_entrypoint_7(s32 arg0) {
    D_8012B3FC.unk13 = arg0;
}

void gcstatusDll_entrypoint_8(s32 arg0) {
    D_8012B3FC.unk14 = arg0;
}

void gcstatusDll_entrypoint_9(s32 arg0) {
    D_8012B3FC.unk15 = arg0;
}

s32 gcstatusDll_entrypoint_10(void) {
    return D_8012B3FC.unk8;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/statusDll/gcstatusDll_entrypoint_11.s")

s32 gcstatusDll_entrypoint_12(void) {
    return D_8012B3FC.unk4;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/statusDll/gcstatusDll_entrypoint_13.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/statusDll/gcstatusDll_entrypoint_14.s")

s32 gcstatusDll_entrypoint_15(void) {
    return D_8012B3FC.unk12;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/statusDll/gcstatusDll_entrypoint_16.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/statusDll/gcstatusDll_entrypoint_17.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/statusDll/gcstatusDll_entrypoint_18.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/statusDll/gcstatusDll_entrypoint_19.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/statusDll/gcstatusDll_entrypoint_20.s")
