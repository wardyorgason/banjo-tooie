#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u16 unkC;
    u16 unkE;
} RtLightInfo;

typedef struct {
    u16 unk0;
    u16 unk2;
} RtLightEntry;

typedef struct {
    RtLightInfo *unk0;
    f32 unk8;
    u16 unk10;
    s16 unk12;
    s32 unk14;
    RtLightEntry unk18[];
} RtLightData;

void func_80800000_rtlight(RtLightInfo *arg0, s32 arg1, s32 *arg2);
void *rtlight_entrypoint_1(RtLightData *arg0, s32 arg1, s32 arg2);
void func_8080036C_rtlight(RtLightData *arg0, f32 *arg1, f32 arg2, u8 **arg3, s32 *arg4);
void func_80800544_rtlight(s32 arg0, s32 *arg1);
void func_808005AC_rtlight(s32 arg0, s32 *arg1);

extern void *heap_alloc(s32 size);
extern u8 *func_800B2190(s32 arg0);
extern void func_800C8800(s32 arg0, f32 *arg1);
extern void func_800C8898(s32 arg0, f32 *arg1);
extern u8 D_80135550[];
extern u8 *D_801357A8;

void func_80800000_rtlight(RtLightInfo *arg0, s32 arg1, s32 *arg2) {
    arg2[2] = arg1 / arg0->unkE;
    arg2[1] = (arg1 % arg0->unkE) / arg0->unkC;
    arg2[0] = (arg1 % arg0->unkE) % arg0->unkC;
    arg2[0] += arg0->unk0;
    arg2[1] += arg0->unk2;
    arg2[2] += arg0->unk4;
}

void rtlight_entrypoint_0(void* arg0) 
{
    heap_free(arg0);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/rt/light/rtlight_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/rt/light/func_8080036C_rtlight.s")

void func_80800544_rtlight(s32 arg0, s32 *arg1) {
    f32 sp1C[3];

    func_800C8800(arg0, sp1C);
    arg1[0] = sp1C[0];
    arg1[1] = sp1C[1];
    arg1[2] = sp1C[2];
}

void func_808005AC_rtlight(s32 arg0, s32 *arg1) {
    f32 sp1C[3];

    func_800C8898(arg0, sp1C);
    arg1[0] = sp1C[0] * 256.0f;
    arg1[1] = sp1C[1] * sp1C[1];
    arg1[2] = sp1C[2] * 16384.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/rt/light/rtlight_entrypoint_2.s")