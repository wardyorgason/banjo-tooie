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

#define RT_LIGHT_MAX 0xF

typedef struct {
    u8 unk0[RT_LIGHT_MAX];
    s8 flag;
    s16 lo[3];
    s16 hi[3];
    u16 unk1C;
    u16 unk1E;
} RtLightRec;

typedef struct {
    u16 unk0;
    u16 unk2;
} RtLightRec2;

typedef struct {
    u8 unk0[6];
    s16 unk6;
    u8 unk8[4];
} RtLightRec1;

typedef struct {
    void *unk0;
    s16 unk4;
    u16 unk6;
    f32 unk8;
} RtLightHdr;

typedef struct {
    u8 pad0[0x10];
    u16 unk10;
    s16 unk12;
    s32 unk14;
    u8 unk18[];
} RtLightSrc;

void func_80800000_rtlight(RtLightInfo *arg0, s32 arg1, s32 *arg2);
void *rtlight_entrypoint_1(RtLightSrc *arg0, s32 arg1, s32 arg2);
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
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/rt/light/rtlight_entrypoint_1.s")
#else
// NONMATCHING: register choice, stack slots/frame size (8 too big) and scheduling only
void *rtlight_entrypoint_1(RtLightSrc *arg0, s32 arg1, s32 arg2) {
    RtLightHdr *hdr;
    RtLightRec *start;
    RtLightRec *rec;
    RtLightRec *end;
    RtLightRec1 *rec1;
    RtLightRec1 *rec1End;
    RtLightRec2 *src;
    s16 *src2;
    u8 *tbl;
    s32 coords[3];
    s32 i;
    s32 j;

    hdr = heap_alloc(arg0->unk10 * 0x20 + arg0->unk14 * 0xC + 0xC);
    hdr->unk0 = arg0;
    hdr->unk6 = arg0->unk10;
    hdr->unk4 = arg0->unk12;
    hdr->unk8 = 1.0f / arg0->unk12;
    start = (RtLightRec *)(hdr + 1);
    end = (RtLightRec *)((u8 *)hdr + 0xC + arg0->unk10 * 0x20);
    src = (RtLightRec2 *)(arg0->unk18);
    for (rec = start; rec < end; rec++, src++) {
        if (src->unk2 == 0) {
            rec->flag = -1;
        } else {
            for (i = 0; i < RT_LIGHT_MAX; i++) {
                rec->unk0[i] = 0;
            }
            func_80800000_rtlight(hdr->unk0, ((u8 *)rec - (u8 *)start) >> 5, coords);
            for (i = 0; i < 3; i++) {
                rec->lo[i] = coords[i] * arg0->unk12 - 0x14;
                rec->hi[i] = (coords[i] + 1) * arg0->unk12 + 0x14;
            }
            rec->unk1C = src->unk0;
            rec->flag = 0;
            rec->unk1E = src->unk2;
        }
    }
    rec1 = (RtLightRec1 *)rec;
    rec1End = (RtLightRec1 *)((u8 *)rec + arg0->unk14 * 0xC);
    src2 = (s16 *)src;
    tbl = func_800B2190(arg1);
    for (; rec1 < rec1End; rec1++, src2++) {
        rec1->unk6 = *src2;
        for (j = 0; j < 3; j++) {
            rec1->unk8[j] = tbl[*src2 * 0x10 + 0xC + j];
        }
    }
    return hdr;
}
#endif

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