#include "common.h"

typedef struct {
    u8* unk0;
    u8 unk4[0x20];
    s32 unk24;
    u8 unk28[0x1C];
    u8* unk44;
} GcCubeDll;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubeDll/gccubeDll_entrypoint_0.s")
#else
// NONMATCHING: frame 0x810 vs 0x808 (count at 0x34 vs 0x2C), addu operand order
void _gspropsDll_entrypoint_0(s16*, s32*, s32*);
void _gspropsDll_entrypoint_1(s32*, s32);

void gccubeDll_entrypoint_0(GcCubeDll* arg0)
{
    s32 list[500];
    s32 count;
    s32 i;
    u8* p;

    for (i = 0; i < 500; i++) {
        list[i] = 0;
    }
    count = 0;
    p = arg0->unk0;
    while (p < arg0->unk0 + arg0->unk24 * 8) {
        _gspropsDll_entrypoint_0((s16*)p, list, &count);
        p += 8;
    }
    _gspropsDll_entrypoint_1(list, count);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubeDll/func_808000B8_gccubeDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubeDll/func_80800230_gccubeDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubeDll/func_808003A0_gccubeDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubeDll/gccubeDll_entrypoint_1.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubeDll/gccubeDll_entrypoint_2.s")
#else
// NONMATCHING: register allocation only (t-regs vs v0, t1 vs t8)
void func_800E9C44();
void heap_free();

void gccubeDll_entrypoint_2(GcCubeDll* arg0)
{
    u8* p = arg0->unk0;
    u8* end = arg0->unk0 + arg0->unk24 * 8;

    while (p < end) {
        func_800E9C44(p);
        end = arg0->unk0 + arg0->unk24 * 8;
        p += 8;
    }
    func_800E9C44((u8*)arg0 + 0x34);
    heap_free(arg0->unk0);
    arg0->unk0 = NULL;
    heap_free(arg0->unk44);
    arg0->unk44 = NULL;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubeDll/gccubeDll_entrypoint_3.s")

void func_80800230_gccubeDll(s32*, s32);
void _gsmaker_entrypoint_16(void*, s32);
void func_80800868_gccubeDll(s32, s32);

void gccubeDll_entrypoint_4(s32 arg0, s32 arg1)
{
    func_80800230_gccubeDll((s32*)arg1, 0);
    _gsmaker_entrypoint_16((void*)arg1, 1);
    func_80800868_gccubeDll(arg0, arg1);
}

void func_800CE308();

void func_80800868_gccubeDll(s32 arg0, s32 arg1)
{
    func_800CE308();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubeDll/gccubeDll_entrypoint_5.s")
#else
// NONMATCHING: frame 0x28 vs 0x20, register allocation, blez vs blezl
void _gccollectDll_entrypoint_8(s16*);

void gccubeDll_entrypoint_5(GcCubeDll* arg0)
{
    s32 i;
    u8* base;

    base = arg0->unk0;
    for (i = 0; i < arg0->unk24; i++) {
        _gccollectDll_entrypoint_8((s16*)(base + i * 8));
        base = arg0->unk0;
    }
}
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} GcCubeEntry;

void func_800CBA20();
void func_800CB9FC();
void func_800CBA44();
void _gspropsDll_entrypoint_2(GcCubeEntry*, s32);

void gccubeDll_entrypoint_6(GcCubeDll* arg0)
{
    s32 i;

    for (i = 0; i < arg0->unk24; i++) {
        _gspropsDll_entrypoint_2(&((GcCubeEntry*)arg0->unk0)[i], 0);
    }
    func_800CBA20();
    for (i = 0; i < arg0->unk24; i++) {
        _gspropsDll_entrypoint_2(&((GcCubeEntry*)arg0->unk0)[i], 1);
    }
    func_800CB9FC();
    func_800CBA44();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubeDll/gccubeDll_entrypoint_7.s")
#else
// NONMATCHING: start/end spill at sp+0x34/0x30 vs sp+0x30/0x2C
typedef struct {
    u8 pad0[0x10];
    u32 unk10_21 : 11;
    u32 pad21 : 21;
} LocalGcCubeProp;

void func_800BE52C(s16**, s16**);
Prop* func_800E9D68(s16*);
u32 func_800E9D90(s16*);

s32 gccubeDll_entrypoint_7(void)
{
    s16* start;
    s16* end;
    Prop* p;
    u32 pend;
    s32 max;

    max = 0;
    func_800BE52C(&start, &end);
    for (; start < end; start += 4) {
        p = func_800E9D68(start);
        pend = func_800E9D90(start);
        for (; (u32)p < pend; p++) {
            if (max < ((LocalGcCubeProp*)p)->unk10_21) {
                max = ((LocalGcCubeProp*)p)->unk10_21;
            }
        }
    }
    return max;
}
#endif
