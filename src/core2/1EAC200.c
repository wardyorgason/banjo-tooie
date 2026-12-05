#include "common.h"
#include "memory.h"
#include "core1/heap.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 pad5[0x13];
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 pad19[0x13];
    /* 0x2C */ s16 r;
    /* 0x2E */ s16 g;
    /* 0x30 */ s16 b;
    /* 0x32 */ s16 a;
} Struct_8012B320;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
} Struct_8011B530;

typedef struct {
    s16 *unk0;
    s32 unk4;
} Struct_8012B360;

extern Struct_8012B320 D_8012B320;
extern Struct_8011B530 D_8011B530[];
extern Struct_8012B360 D_8012B360;

s32 map_getCurrent(void);

void func_800D2910(s32, u8 *);

void func_800D2910(s32 arg0, u8 *arg1)
{
    u8 *base;
    u8 *p;
    s32 idx;

    base = (u8 *)&D_8012B320;
    idx = arg0 * 20;
    p = base + idx;
    p[4] = 1;
    *(s16 *)(p + 6) = arg1[0xC];
    *(s16 *)(p + 8) = arg1[0xD];
    *(s16 *)(p + 0xA) = arg1[0xE];
    *(s16 *)(p + 0xC) = arg1[0xF];
    *(f32 *)(p + 0x10) = *(f32 *)(arg1 + 4);
    *(f32 *)(p + 0x14) = *(f32 *)(arg1 + 8);
    base[0] = base[0] + 1;
}

void func_800D2970(void)
{
    u8 *b;

    b = (u8 *)&D_8012B320;
    b[0x18] = 0;
    b[0x4] = 0;
    b[0x1] = 0;
    b[0x0] = 0;
}

void func_800D298C(void)
{
    Struct_8011B530 *p;
    s32 cur;

    p = D_8011B530;
    cur = map_getCurrent();
    D_8012B320.unk1 = D_8012B320.unk0 = 0;
    D_8012B320.unk4 = D_8012B320.unk18 = 0;
    for (; p->unk0 != -1; p++)
    {
        if (p->unk0 == cur)
        {
            if (p->unk2 & 1)
            {
                func_800D2910(0, (u8 *)p);
            }
            if (p->unk2 & 2)
            {
                func_800D2910(1, (u8 *)p);
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC200/func_800D2A44.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC200/func_800D2C54.s")
#else
// NONMATCHING: temp register numbers in the colour packing differ by one (maybe `(r & 0xFF) << 24`)
void func_800D2C54(Gfx **arg0)
{
    Gfx *gfx;

    if (D_8012B320.unk1 == 0)
    {
        gfx = (*arg0)++;
        gfx->words.w0 = 0xF8000000;
        gfx->words.w1 = (D_8012B320.a & 0xFF) | (D_8012B320.r << 24) | ((D_8012B320.g & 0xFF) << 16) | ((D_8012B320.b & 0xFF) << 8);
        D_8012B320.unk1 = 1;
    }
}
#endif

void func_800D2CC4(void)
{
    D_8012B320.unk1 = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC200/func_800D2CD0.s")
#else
// NONMATCHING: frame 0x70 not 0x58 and s2-s5 saved as well (the three loop limits stay in
// registers here); the clear loop indexes bytes (addiu v0,v0,2) instead of scaling (sll v1,1);
// the func_800E9D68 null test is beqz not beqzl; back-edges use bnez+nop
void func_800BE52C(s32 *, s32 *);
void func_800BE58C(s32 *, s32 *);
s16 *func_800E9D68(s16 *);
s32 func_800E9DC4(s16 *);

void func_800D2CD0(void)
{
    s32 min[3];
    s32 max[3];
    s32 start;
    s32 end;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s16 *p;

    func_800BE58C(min, max);
    n = min[1];
    D_8012B360.unk4 = n;
    D_8012B360.unk0 = (s16 *)heap_alloc(n * 2);
    for (i = 0; i < D_8012B360.unk4; i++)
    {
        D_8012B360.unk0[i] = 0;
    }
    func_800BE52C(&start, &end);
    for (k = 0; k < min[1]; k++)
    {
        for (j = 0; j < min[0]; j++)
        {
            for (i = 0; i < min[2]; i++)
            {
                p = (s16 *)(start + (k * max[0] + j + i * max[1]) * 8);
                if (func_800E9D68(p) != 0)
                {
                    D_8012B360.unk0[k] += func_800E9DC4(p);
                }
            }
        }
    }
}
#endif

void func_800D2E4C(void)
{
    if (D_8012B360.unk0 != NULL)
    {
        heap_free(D_8012B360.unk0);
        D_8012B360.unk0 = NULL;
    }
    D_8012B360.unk4 = 0;
}

s32 func_800D2E90(s32 arg0)
{
    if (arg0 < 0 || arg0 >= D_8012B360.unk4)
    {
        return 0;
    }
    return D_8012B360.unk0[arg0] ? 1 : 0;
}

void func_800D2EE4(void)
{
    if (D_8012B360.unk0 != NULL)
    {
        D_8012B360.unk0 = defrag(D_8012B360.unk0);
    }
}
