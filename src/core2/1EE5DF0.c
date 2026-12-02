#include "common.h"

#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1EE27C0.h"
#include "core2/1E691A0.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC9740.h"
#include "core2/1EDC070.h"
#include "core2/1EB45C0.h"

extern s32 D_80136F60;
extern s32 D_80136F64;
typedef struct {
    f32 pos[3];
    s16 unkC;
    s16 unkE;
} Struct_80136F50;

extern Struct_80136F50 D_80136F50;
extern s16 D_80136F5C;
extern s16 D_80136F5E;
extern s32 D_80136F8C;

f32 sqrtf(f32);
s32 func_8010C710(Actor *);
void func_8010C878(Actor *, f32 *, f32);
s32 func_80102844(Actor *, f32, s32, f32 *);
f32 func_80103F38(Actor *, f32 *);
s32 func_8010D23C();
void func_8010D600(f32 *);
s32 func_800CC338(f32 *, s32, s32);
s32 func_80090150();
s32 func_8008FF6C();
void func_8010D6E0(Actor *, f32 *, f32, f32);
void func_8010C788(f32 *, f32, f32, f32);

s32 func_8010C500(Actor *arg0)
{
    if (arg0->unk70_25 == 0)
    {
        return 1;
    }
    return func_800CC338(D_80136F50.pos, arg0->unk70_25 - 1, arg0->unk70_4 - 1) != -1;
}

s32 func_8010C550(Actor *arg0, u32 arg1)
{
    f32 sp1C[3];

    if (arg0->unk70_25 == 0)
    {
        return 1;
    }
    character_getCoords(arg1, sp1C);
    return func_800CC338(sp1C, arg0->unk70_25 - 1, arg0->unk70_4 - 1) != -1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010C5C0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010C668.s")

s32 func_8010C710(Actor *arg0)
{
    f32 sp1C[3];

    ml_getdiff_vec3f(sp1C, arg0->position, D_80136F50.pos);
    return ml_vec3f_dot_product(sp1C, sp1C);
}

s32 func_8010C754(Actor *arg0)
{
    return sqrtf(func_8010C710(arg0));
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010C788.s")

void func_8010C820(Actor *arg0, s32 arg1, s32 arg2)
{
    func_8010C788(arg0->position, (f32)arg1, 0.0f, (f32)(arg2 + 30));
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010C878.s")

void func_8010C908(Actor *arg0, f32 *arg1)
{
    func_8010C878(arg0, arg1, func_8010A40C(arg0));
}

void func_8010C93C(Actor *arg0, f32 *arg1, f32 arg2)
{
    func_8010C878(arg0, arg1, arg2);
}

void func_8010C964(Actor *arg0)
{
    f32 sp24[3];

    func_8008FB58(sp24, 0.0f, func_80103F38(arg0, sp24) * func_8010A40C(arg0));
}

s32 func_8010C9B0(f32 *arg0, u32 arg1)
{
    if (D_80136F50.unkE == 0)
    {
        return 0;
    }
    return position_isWithinRangeOf(arg0, (s32)arg1, D_80136F50.pos);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010C9FC.s")

s32 func_8010CA74(f32 *arg0, u32 arg1)
{
    if (D_80136F50.unkE == 0)
    {
        return 0;
    }
    return func_800F0064(arg0, (s32)arg1, D_80136F50.pos);
}

s32 func_8010CAC0(f32 *arg0, u32 arg1)
{
    if (D_80136F50.unkC == 0)
    {
        return 0;
    }
    return position_isWithinRangeOf(arg0, (s32)arg1, D_80136F50.pos);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010CB0C.s")

s32 func_8010CB84(f32 *arg0, u32 arg1)
{
    if (D_80136F50.unkC == 0)
    {
        return 0;
    }
    return func_800F0064(arg0, (s32)arg1, D_80136F50.pos);
}

f32 func_8010CBD0(u32 arg0, f32 *arg1)
{
    character_getCoords(arg0, arg1);
    arg1[1] += 60.0f;
    return 90.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010CC10.s")

void func_8010CCE0(void)
{
    D_80136F8C = 0;
}

/* Address 0x80136F68 is the start of an array of 32-bit values in the
   original data. The function pops the value at the index stored at
   offset 0x24, advancing the index, if it is still below the bound at
   offset 0x20; it returns -1 when the index has run out. */
extern s32 D_80136F68[];

s32 func_8010CCEC(void) {
    if (D_80136F68[9] >= D_80136F68[8]) {
        return -1;
    }
    return D_80136F68[D_80136F68[9]++];
}

f32 func_8010CD28(Actor *arg0)
{
    return func_800F1DF4(arg0->position, D_80136F50.pos);
}

f32 func_8010CD50(Actor *arg0, u32 arg1)
{
    f32 sp1C[3];

    character_getCoords(arg1, sp1C);
    return func_800F1DF4(arg0->position, sp1C);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010CD88.s")

void func_8010CE28(Actor *arg0, f32 *arg1)
{
    func_800F18FC(arg0->position, D_80136F50.pos, arg1);
    arg1[0] = 360.0f - arg1[0];
}

s32 func_8010CE70(Actor *arg0, s32 arg1, s32 arg2)
{
    return func_80102844(arg0, (f32)arg1, arg2, D_80136F50.pos);
}

void func_8010CEAC(Actor *arg0)
{
    f32 sp1C[3];

    func_8010D600(sp1C);
    arg0->unk54 = func_80102D78(arg0, sp1C);
    func_80102BF8(arg0, 0.1f, 4.0f, 180.0f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010CEF8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010CFBC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010D09C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010D12C.s")

void func_8010D1E8()
{
    activePlayer_getCoords(D_80136F50.pos);
    D_80136F5C = func_80090128();
    D_80136F5E = func_80090150();
    D_80136F60 = activePlayer_getTransformation();
    D_80136F64 = func_8008FF6C();
}

s32 func_8010D23C()
{
    return D_80136F5C;
}

s32 func_8010D248()
{
    return D_80136F5E;
}

void func_8010D254(f32 *arg0)
{
    ml_vec3f_copy(arg0, D_80136F50.pos);
}

s32 func_8010D278()
{
    return D_80136F60;
}

s32 func_8010D284()
{
    return D_80136F64;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010D290.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010D350.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010D490.s")

s32 func_8010D5DC(s32 arg0,s32 arg1)
{
    return func_8010114C(arg0,0x32,arg1);
}

void func_8010D600(f32 *arg0)
{
    if (func_8010D23C())
    {
        activePlayer_getCoords(arg0);
    }
    else
    {
        func_800E3980(arg0);
    }
}

void func_8010D640(f32 *arg0)
{
    if (func_8010D23C() && !func_800DB9B0())
    {
        activePlayer_getCoords(arg0);
    }
    else
    {
        func_800E3980(arg0);
    }
}

void func_8010D690(Actor *arg0)
{
    f32 sp24[3];

    func_8010D6E0(arg0, sp24, 0.0f, func_80103F38(arg0, sp24) * func_8010A40C(arg0));
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010D6E0.s")
