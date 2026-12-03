#include "common.h"
#include "memory.h"
#include "core1/heap.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1E82660.h"
#include "core2/1EE92B0.h"
#include "core2/1EA3AA0.h"

typedef struct {
    /* 0x0 */ void* unk0;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ f32 unk8;
    /* 0xC */ u8 unkC;
    /* 0xD */ u8 unkD;
    /* 0xE */ u8 unkE;
    /* 0xF */ u8 padF;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ u8 pad14[0xC];
} Unk80124A50;

extern u8 D_80124A50[]; // 5-byte-stride table of tags used by func_80114E80
extern s16 D_80124A58[];
extern f32 D_80126600;
extern f32 D_80126604;
extern f32 D_80126608;
extern f32 D_8012660C;

extern f32 func_80013970(f32);
extern s32 func_800EA068(s32);
extern s32 func_80110840(s32);
extern s32 func_800BEAAC(f32*, f32*);
extern s32 func_800BEF00(f32*, f32*, f32*, s32);
extern s32 func_8010FF80(void*);
extern void func_800B99CC(s32, s32, f32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEE770/func_80114E80.s")
#else
// NONMATCHING: register choice (a1/a2 base, t7 reload of the base) and loop test placement
s32 func_80114E80(s32 arg0)
{
    u8* base;
    u8* p;
    u8 v;

    base = D_80124A50;
    p = base;
    if (*p != 0)
    {
        v = *p;
        for (;;)
        {
            if (arg0 == v)
            {
                return (s32)(p - base) / 5;
            }
            p += 5;
            v = *p;
            if (v == 0)
            {
                break;
            }
        }
    }
    return (s32)(p - base) / 5;
}
#endif

void func_800C4B90(s32, f32, f32);

void func_80114EEC(Unk80124A50* arg0, s32 arg1)
{
    s32 pad;
    f32 sp28;
    f32 sp24;

    sp24 = func_80013970(arg0->unk10) * 1.5f;
    sp28 = func_80013970(arg0->unk10 * 1.5f) * 1.5f;
    if (func_800EA068(0x20) == 0)
    {
        func_800C4B90(func_800A940C(func_80110840((s32)func_80110014((s32)arg0->unk0))), sp24, sp28);
        arg0->unkD = 1;
        arg0->unk10 = arg0->unk10 + 2.0f;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEE770/func_80114FA4.s")

u8 func_801150F0(Unk80124A50* arg0)
{
    return arg0->unkC;
}

void func_801150F8(void* arg0) 
{
    heap_free(arg0);
}
Unk80124A50* func_80115118(void* arg0)
{
    Unk80124A50* s0;
    s16* v1;
    s16 map;

    s0 = heap_alloc(0x14);
    s0->unk0 = arg0;
    s0->unk4 = func_80114E80(map_getCurrent());
    s0->unkC = 0;
    s0->unkD = 0;
    s0->unkE = 1;
    s0->unk10 = 0.0f;
    map = (s16)map_getCurrent();
    v1 = D_80124A58;
    if (*v1 != 0)
    {
        do
        {
            if (map == *v1)
            {
                s0->unkE = 0;
                break;
            }
            v1++;
        } while (*v1 != 0);
    }
    return s0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEE770/func_801151C4.s")

void func_80115324(void* arg0, void* arg1)
{
    *(void**)arg0 = arg1;
    defrag(arg0);
}
