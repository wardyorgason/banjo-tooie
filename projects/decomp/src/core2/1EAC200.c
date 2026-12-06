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

s32 func_800A89F8(void);
s32 func_800A9478(s32);
s32 func_800A93E4(s32);
s32 func_8010FFD8(s32);
void func_800E3CB8(f32 *, f32 *);
s32 ml_clamp_i(s32, s32, s32);
s32 character_existsAtIndex(s32);
void func_800D2CC4(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC200/func_800D2A44.s")
#else
// NONMATCHING: frame 0x68 not 0x58 (gfx/index/arg spill slots differ), &D_8012B320 is
// rematerialised with lui/addiu for each sh store instead of reusing one $a2 base, the
// s-field test uses c.lt.s+bc1tl instead of c.lt.s+bc1fl, f-register numbers differ, and the
// gfx pointer load is hoisted above the float block
s32 func_800A89F8(void);
s32 func_800A9478(s32);
s32 func_800A93E4(s32);
s32 func_8010FFD8(s32);
void func_800E3CB8(f32 *, f32 *);
s32 ml_clamp_i(s32, s32, s32);
s32 character_existsAtIndex(s32);
void func_800D2CC4(void);

void func_800D2A44(GraphicsBuffers *arg0)
{
    s32 idx;
    f32 x;
    f32 y;
    f32 u;
    f32 s;
    f32 t;
    f32 k;
    f32 fa;
    f32 fb;
    f32 q;
    s32 i0;
    s32 i1;
    s32 r0;
    s32 r1;
    s32 v;
    u8 *base;
    u8 *e;
    Gfx *gfx;

    if (D_8012B320.unk0 == 0)
    {
        return;
    }
    idx = func_800A9478(func_800A89F8());
    if (character_existsAtIndex(idx))
    {
        v = func_8010FFD8(func_800A93E4(idx));
    }
    else
    {
        v = 1;
    }
    base = (u8 *)&D_8012B320;
    if (base[0x18] != 0 && v != 0)
    {
        v = 1;
    }
    else
    {
        if (base[4] == 0 || v != 0)
        {
            return;
        }
    }
    func_800E3CB8(&x, &y);
    e = base + v * 20;
    if (y == x)
    {
        return;
    }
    u = y - x;
    D_8012B320.r = *(s16 *)(e + 6);
    D_8012B320.g = *(s16 *)(e + 8);
    D_8012B320.b = *(s16 *)(e + 0xA);
    D_8012B320.a = *(s16 *)(e + 0xC);
    s = *(f32 *)(e + 0x10);
    t = *(f32 *)(e + 0x14);
    i0 = 0;
    i1 = 0;
    if (!(y < s))
    {
        k = (y + y) / u;
        fa = (1.0f - x / s) * k - 1.0f;
        fb = (1.0f - x / t) * k - 1.0f;
        q = 1.0f / (fb - fa);
        i0 = (s32)(256.0f * q);
        i1 = (s32)(-256.0f * fa * q);
    }
    gfx = arg0->gfx++;
    gfx->words.w0 = 0xDB080000;
    r0 = ml_clamp_i(i0, -0x7FFF, 0x7FFF);
    r1 = ml_clamp_i(i1, -0x7FFF, 0x7FFF);
    gfx->words.w1 = (r0 << 16) | (r1 & 0xFFFF);
    func_800D2CC4();
}
#endif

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
                p = (s16 *)(start + (i * max[1] + j + k * max[0]) * 8);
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
