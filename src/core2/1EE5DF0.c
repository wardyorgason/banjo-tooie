#include "common.h"

#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1EE27C0.h"

extern s32 D_80136F60;
extern s32 D_80136F64;
extern f32 D_80136F50[3];
extern s16 D_80136F5C;
extern s16 D_80136F5E;
extern s32 D_80136F8C;

f32 sqrtf(f32);
s32 func_8010C710(Actor *);
void func_8010C878(Actor *, f32 *, f32);
s32 func_80102844(Actor *, f32, s32, f32 *);

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010C500.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010C550.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010C5C0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010C668.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010C710.s")

s32 func_8010C754(Actor *arg0)
{
    return sqrtf(func_8010C710(arg0));
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010C788.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010C820.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010C878.s")

void func_8010C908(Actor *arg0, f32 *arg1)
{
    func_8010C878(arg0, arg1, func_8010A40C(arg0));
}

void func_8010C93C(Actor *arg0, f32 *arg1, f32 arg2)
{
    func_8010C878(arg0, arg1, arg2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010C964.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010C9B0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010C9FC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010CA74.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010CAC0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010CB0C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010CB84.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010CBD0.s")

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
    return func_800F1DF4(arg0->position, D_80136F50);
}

f32 func_8010CD50(Actor *arg0, u32 arg1)
{
    f32 sp1C[3];

    character_getCoords(arg1, sp1C);
    return func_800F1DF4(arg0->position, sp1C);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010CD88.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010CE28.s")

s32 func_8010CE70(Actor *arg0, s32 arg1, s32 arg2)
{
    return func_80102844(arg0, (f32)arg1, arg2, D_80136F50);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010CEAC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010CEF8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010CFBC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010D09C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010D12C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010D1E8.s")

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
    ml_vec3f_copy(arg0, D_80136F50);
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

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010D600.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010D640.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010D690.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010D6E0.s")
