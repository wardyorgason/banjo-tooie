#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A5DB0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A5EC4.s")

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct4_8011A380;

extern Struct4_8011A380 D_8011A380;
extern Struct4_8011A380 D_8011A390;
void func_800DF580(s32 *, s32 *);
void func_800DF830(s32);

void func_800A61D4(void)
{
    Struct4_8011A380 sp28;
    Struct4_8011A380 sp18;

    sp28 = D_8011A380;
    sp18 = D_8011A390;
    func_800DF580((s32 *)&sp28, (s32 *)&sp18);
    func_800DF830(3);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A6250.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A69F0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A6B24.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A6DAC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A6EF4.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A6FF0.s")
#else
// NONMATCHING: only t-register numbers and the placement of the two `sb` stores differ
typedef struct {
    u8 pad0[0x65];
    u8 unk65_0 : 3;
    u8 unk65_4 : 1;
} ActorBytes65;

typedef struct {
    u8 pad0[0x74];
    u8 unk74_7 : 1;
    u8 unk74_6 : 1;
} ActorBytes74;

typedef struct {
    u8 pad0[0x74];
    u32 unk74_31 : 1;
    u32 unk74_30 : 1;
    u32 unk74_29 : 1;
} ActorBit74;

void character_getCoords(s32, f32 *);
f32 character_getGroundHeight(s32);
s32 func_800F8874(s32);

void func_800A6FF0(Actor *arg0)
{
    f32 temp_f0;
    s32 idx;

    character_getCoords(arg0->unk74_7, arg0->position);
    temp_f0 = character_getGroundHeight(arg0->unk74_7);
    idx = arg0->unk74_7;
    *(f32 *)((u8 *)arg0 + 0x24) = temp_f0;
    ((ActorBytes65 *)arg0)->unk65_4 = ((ActorBit74 *)arg0)->unk74_29;
    ((ActorBytes74 *)arg0)->unk74_6 = func_800F8874(idx);
}
#endif

void func_800F7364(s32);

void func_800A7088(Actor *arg0)
{
    func_800F7364(arg0->unk74_7);
}

void func_800A70B0()
{
    func_800FFA88();
}

Actor *func_80106790(Unk80132ED0 *);

void func_800A70D0(s32 arg0, s32 arg1)
{
    Actor *temp_v0;

    temp_v0 = func_80106790((Unk80132ED0 *)arg0);
    temp_v0->unk74_7 = arg1;
}

void func_800A7108(s32 arg0, f32 arg1)
{
    Actor *temp_v0;

    temp_v0 = func_80106790((Unk80132ED0 *)arg0);
    temp_v0->unk58 = arg1;
}

void func_800A7130(s32 arg0, s32 arg1)
{
    Actor *temp_v0;

    temp_v0 = func_80106790((Unk80132ED0 *)arg0);
    temp_v0->unk64_16 = arg1;
}

extern ActorData D_8011A3A0;

ActorData* func_800A7168(void)
{
    return &D_8011A3A0;
}
