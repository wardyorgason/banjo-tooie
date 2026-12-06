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

typedef struct {
    /* 0x0 */ u8 pad0[8];
    /* 0x8 */ s32 unk8;
} UnkBEF00;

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEE770/func_80114FA4.s")
#else
// NONMATCHING: the three float literals relocate against .rodata instead of the late_rodata labels
// D_80126600/D_80126604/D_80126608 (earlier float users in this file are still pragmas); the index*5
// comes out as multu instead of sll+addu; frame 0x40 vs 0x48 with the array at sp+0x34 vs sp+0x30;
// and register choice (v0 where the original has v1 for the loop counter).
void func_80114FA4(s32 arg0, Unk80124A50* arg1)
{
    s32 sp30[3];
    s32 i;
    f32 ratio;
    f32 scale;
    u32 t;

    if (arg1->unkC != 0 && arg1->unkE != 0)
    {
        if (arg1->unk8 > 3000.0f)
        {
            ratio = 1.0f;
        }
        else
        {
            ratio = arg1->unk8 * 0.00033333333f;
        }
        scale = ratio * 0.4f;
        for (i = 0; i < 3; i++)
        {
            t = D_80124A50[arg1->unk4 * 5 + i + 1];
            sp30[i] = (s32)((f32)t + (f32)(s32)-t * scale);
        }
        t = D_80124A50[arg1->unk4 * 5 + 4];
        func_800B99CC(arg0, (s32)((f32)t * ratio + (f32)t), (f32*)sp30);
    }
}
#endif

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEE770/func_801151C4.s")
#else
// NONMATCHING: stack layout (original r at sp+0x28, h sp+0x30, v sp+0x34, p sp+0x40, q sp+0x4C;
// mine in the reverse order), 10000.0f relocates against .rodata instead of late_rodata D_8012660C,
// float register choice (f4 vs f18), and the original's unreachable dead `sb zero,0xC(s0)` tail.
void func_801151C4(Unk80124A50* arg0)
{
    s32 r;
    f32 h;
    f32 v[3];
    f32 p[3];
    f32 q[3];
    u8 c;

    r = func_8010FF80(arg0->unk0);
    func_800CA7E4(r, p);
    if (func_800BEAAC(p, &h) == 0)
    {
        ml_vec3f_assign_value(v, p[0], p[1] + 10000.0f, p[2]);
        {
            UnkBEF00* o = (UnkBEF00*)func_800BEF00(p, v, q, 0x1F00);
            if (o != NULL)
            {
                c = 0;
                if (o->unk8 & 0x20000)
                {
                    c = 1;
                }
                arg0->unkC = c;
            }
            else
            {
                arg0->unkC = 0;
            }
        }
    }
    else
    {
        UnkBEF00* o;
        v[0] = p[0];
        v[1] = p[1] + 1000.0f;
        v[2] = p[2];
        o = (UnkBEF00*)func_800BEF00(p, v, q, 0x1F00);
        if (o == NULL || (o->unk8 & 0x20000) == 0)
        {
            v[1] = h;
        }
        if (p[1] <= v[1])
        {
            arg0->unkC = 1;
        }
        else
        {
            arg0->unkC = 0;
        }
    }
    if (arg0->unkC != 0)
    {
        arg0->unk8 = v[1] - p[1];
        func_80114EEC(arg0, r);
    }
}
#endif

void func_80115324(void* arg0, void* arg1)
{
    *(void**)arg0 = arg1;
    defrag(arg0);
}
