#include "core2/1EABAC0.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad3;
    s16 unk4;
    s16 unk6;
    f32 unk8;
} Struct_8011AFB0;

typedef struct {
    s32 count;
    u8 *list;
} Struct_8011B45C;

extern Struct_8011AFB0 D_8011AFB0[];
extern Struct_8011AFB0 D_8011B3F4[];
extern Struct_8011B45C D_8011B45C[];
extern u8 *D_8011B460[][2];
extern s16 D_8012B2C0[];
extern s16 D_8012B320[];

s32 func_800D21F0(s32, s32);
s32 func_800D225C(s32);
s32 func_800D22C8(s32);
s32 func_800D22E0(Struct_8011AFB0 *, s32);
void func_800FAA74(s32);

Struct_8011AFB0 *func_800D21D0(arg0)
s32 arg0;
{
    return &D_8011AFB0[arg0 - 0xC0];
}

s32 func_800D21F0(s32 arg0, s32 arg1)
{
    u8 *p;
    u8 *end;
    s32 v;

    p = D_8011B45C[arg1].list;
    end = p + D_8011B45C[arg1].count;
    while (p < end)
    {
        v = *p++;
        if (arg0 == D_8012B2C0[v])
        {
            return v;
        }
    }
    return -1;
}

s32 func_800D225C(s32 arg0)
{
    u8 *p;
    u8 *end;
    s32 v;

    p = D_8011B45C[arg0].list;
    end = p + D_8011B45C[arg0].count;
    while (p < end)
    {
        v = *p++;
        if (D_8012B2C0[v] == -1)
        {
            return v;
        }
    }
    return -1;
}

s32 func_800D22C8(s32 arg0)
{
    return *D_8011B460[arg0][0];
}

s32 func_800D22E0(Struct_8011AFB0 *arg0, s32 arg1)
{
    s32 sp24;
    s32 slot;

    sp24 = 0;
    slot = func_800D21F0(arg1, arg0->unk0);
    if (slot < 0)
    {
        slot = func_800D225C(arg0->unk0);
    }
    if (slot < 0)
    {
        slot = func_800D22C8(arg0->unk0);
    }
    if (slot >= 0)
    {
        sp24 = func_800FA708((s32)arg0->unk8, slot, arg0->unk1, arg0->unk2);
        if (sp24)
        {
            func_800FA9B4(slot, arg0->unk6);
            D_8012B2C0[slot] = arg1;
        }
    }
    return sp24;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EABAC0/func_800D2398.s")
#else
// NONMATCHING: temp registers ($a0/$v1 vs original $v0/$t7) and trailing move v0,a0
s32 func_800D2398(Struct_8011AFB0 *arg0, s32 arg1)
{
    s32 slot;
    s32 ret;

    slot = func_800D21F0(arg1, arg0->unk0);
    ret = (slot >= 0);
    if (ret) {
        ret = !func_800FA8E8(slot, arg0->unk1);
    }
    return ret;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EABAC0/func_800D23E8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EABAC0/func_800D2438.s")

void func_800D2498(s32 arg0, s32 arg1, s32 arg2)
{
    Struct_8011AFB0 *temp_v0;

    temp_v0 = func_800D21D0(arg0);
    temp_v0->unk4 = arg1;
    temp_v0->unk8 = arg1;
    temp_v0->unk6 = arg2;
    func_800D22E0(temp_v0, arg0);
}

s32 func_800D24E8(s32 arg0, s32 arg1, s32 arg2)
{
    s32 ret;
    Struct_8011AFB0 *temp_v0;

    temp_v0 = func_800D21D0(arg0);
    if (temp_v0->unk4 < 0)
    {
        func_800D2498(arg0, arg1, arg2);
    }
    else
    {
        temp_v0->unk4 = arg1;
        temp_v0->unk6 = arg2;
        ret = func_800D22E0(temp_v0, arg0);
        if (ret == 0)
        {
            temp_v0->unk8 = temp_v0->unk4;
        }
        return ret;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EABAC0/func_800D2574.s")

void func_800D2748(s32 arg0, s32 arg1)
{
    func_800D21D0(arg0)->unk1 = arg1;
}

void func_800D2770(s32 arg0, s32 arg1)
{
    Struct_8011AFB0 *temp_v0;

    temp_v0 = func_800D21D0(arg0);
    temp_v0->unk4 = arg1;
    temp_v0->unk8 = arg1;
}

s32 func_800D27A4(s32 arg0)
{
    return func_800D21D0(arg0)->unk1;
}

s32 func_800D27C8(s32 arg0)
{
    return func_800D21F0(arg0, func_800D21D0(arg0)->unk0);
}

s32 func_800D27F4(s32 arg0)
{
    return func_800D23E8(func_800D21D0(),arg0);
}

void func_800D2820(s32 arg0)
{
    func_800D2398(func_800D21D0(),arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EABAC0/func_800D284C.s")

s32 func_800D28A0(s32 arg0)
{
    s32 slot;

    slot = func_800D21F0(arg0, func_800D21D0(arg0)->unk0);
    if (slot >= 0)
    {
        func_800FAA74(slot);
        return 1;
    }
    return 0;
}

u32 func_800D28E8(s32 arg0)
{
    return func_800D21D0(arg0)->unk2;
}
