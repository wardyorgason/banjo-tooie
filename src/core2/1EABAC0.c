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

Struct_8011AFB0 *func_800D21D0(arg0)
s32 arg0;
{
    return &D_8011AFB0[arg0 - 0xC0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EABAC0/func_800D21F0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EABAC0/func_800D225C.s")

s32 func_800D22C8(s32 arg0)
{
    return *D_8011B460[arg0][0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EABAC0/func_800D22E0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EABAC0/func_800D2398.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EABAC0/func_800D23E8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EABAC0/func_800D2438.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EABAC0/func_800D2498.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EABAC0/func_800D24E8.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EABAC0/func_800D28A0.s")

u32 func_800D28E8(s32 arg0)
{
    return func_800D21D0(arg0)->unk2;
}
