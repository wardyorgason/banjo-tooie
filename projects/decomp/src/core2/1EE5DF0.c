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
#include "core2/1EB2840.h"

extern s32 D_80136F60;
extern s32 D_80136F64;
typedef struct {
    f32 pos[3];
    s16 unkC;
    s16 unkE;
} Struct_80136F50;

extern Struct_80136F50 D_80136F50;
extern f32 D_80136F54;
extern s16 D_80136F5C;
extern s16 D_80136F5E;
extern s32 D_80136F8C;
extern s32 D_80136F68[];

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
void func_8010CE28(Actor *, f32 *);
s32 func_8010D350(f32 *, f32 *, f32, s32);
s32 func_800F0734(f32 *, f32 *, f32 *, f32, f32, f32 *, f32 *);
f32 func_800F0C68(s32, f32 *, f32, f32);
s32 func_800F0BD0(f32 *, f32 *, f32, f32);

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010C5C0.s")
#else
// NONMATCHING: flags word kept in $v0 (original $v1) and bool in $v1 (original $v0), adding one move
s32 func_8010C5C0(Actor *arg0, f32 arg1)
{
    if (arg0->unk70_25 == 0)
    {
        return 1;
    }
    return (D_80136F54 < arg0->position[1] + arg1) &&
           (arg0->position[1] - arg1 < D_80136F54) &&
           (func_800CC338(D_80136F50.pos, arg0->unk70_25 - 1, arg0->unk70_4 - 1) != -1);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010C668.s")
#else
// NONMATCHING: flags word kept in $v0 (original $v1) and bool in $v1 (original $v0), adding one move
s32 func_8010C668(Actor *arg0, f32 *arg1, f32 arg2, f32 arg3)
{
    if (arg0->unk70_25 == 0)
    {
        return 1;
    }
    return (D_80136F50.pos[1] < arg1[1] + arg2) &&
           (arg1[1] + arg3 < D_80136F50.pos[1]) &&
           (func_800CC338(D_80136F50.pos, arg0->unk70_25 - 1, arg0->unk70_4 - 1) != -1);
}
#endif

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

void func_800F4EC8(s32, f32 *, f32, f32, f32);

void func_8010C788(f32 *arg0, f32 arg1, f32 arg2, f32 arg3)
{
    s32 idx;
    s32 i;

    idx = character_getActiveIndex();
    arg3 -= 30.0f;
    if (bs_getSplitStatus() == SPLIT_STATE_TALON_TORPEDO)
    {
        i = _character_findCharOfTransform(TRANSFORM_A_BANJO);
        if (i >= 0)
        {
            func_800F4EC8(i, arg0, arg1, arg2, arg3);
        }
    }
    func_800F4EC8(idx, arg0, arg1, arg2, arg3);
}

void func_8010C820(Actor *arg0, s32 arg1, s32 arg2)
{
    func_8010C788(arg0->position, (f32)arg1, 0.0f, (f32)(arg2 + 30));
}

typedef struct {
    u8 pad0[0x38];
    f32 scale;
    u8 pad3C[0x60 - 0x3C];
    u32 unk60_16 : 16;
    u32 unk60_0 : 16;
    u8 pad64[0x88 - 0x64];
    s16 unk88;
    s16 unk8A;
} Actor_8010C878;

void func_8010C878(Actor *arg0, f32 *arg1, f32 arg2)
{
    Actor_8010C878 *a = (Actor_8010C878 *)arg0;
    f32 x;
    f32 y;
    f32 z;

    x = a->unk8A * a->scale;
    y = a->unk88 * a->scale;
    z = a->scale * a->unk60_0 * arg2;
    if (a->unk60_0 != 0)
    {
        func_8010C788(arg1, x, y, z);
    }
}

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

s32 func_8010C9FC(void *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    if (D_80136F50.unkE == 0)
    {
        return 0;
    }
    return func_800F00A4(arg0, arg1, arg2, arg3, D_80136F50.pos);
}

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

s32 func_8010CB0C(f32 *arg0, u32 arg1, u32 arg2, u32 arg3)
{
    if (D_80136F50.unkC == 0)
    {
        return 0;
    }
    return func_800F00A4(arg0, (s32)arg1, (s32)arg2, (s32)arg3, D_80136F50.pos);
}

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010CC10.s")
#else
// NONMATCHING: char coord array sits at sp+0x38 (original sp+0x34) and add.s operands are swapped
s32 func_8010CC10(f32 *arg0, f32 arg1)
{
    s32 i;
    f32 sp34[3];

    D_80136F68[8] = 0;
    D_80136F68[9] = 0;
    for (i = 0; i < character_getMaxCharacters(); i++)
    {
        if (func_800F6438(i) && position_isWithinRangeOf(arg0, arg1 + func_8010CBD0(i, sp34), sp34))
        {
            D_80136F68[D_80136F68[8]++] = i;
        }
    }
    return D_80136F68[8];
}
#endif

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010CD88.s")
#else
// NONMATCHING: result flag kept in $v1 and moved to $v0 at return; scheduling differs
s32 func_8010CD88(Actor *arg0, f32 arg1, f32 arg2)
{
    f32 sp20[2];

    func_8010CE28(arg0, sp20);
    sp20[0] = mlAbsF(ml_absNormalizeAngle_f(arg0->rotation[0] - sp20[0]));
    sp20[1] = mlAbsF(ml_absNormalizeAngle_f(arg0->rotation[1] - sp20[1]));
    return (sp20[1] < arg2) && (sp20[0] < arg1);
}
#endif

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

s32 func_800F57C0(s32);
f32 func_800F5794(s32, f32 *, s32);
s32 func_800F0008(f32 *, f32, f32 *, f32);

s32 func_8010CEF8(f32 *arg0, s32 arg1)
{
    f32 sp54[3];
    s32 active;
    s32 count;
    s32 i;

    active = character_getActiveIndex();
    count = func_800F57C0(active);
    for (i = 0; i < count; i++)
    {
        if (func_800F0008(arg0 + 1, (f32)arg1, sp54, func_800F5794(active, sp54, i)))
        {
            return 1;
        }
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010CFBC.s")
#else
// NONMATCHING: both coord arrays sit 0xC higher on the stack than the original (an extra 12-byte local)
s32 func_8010CFBC(f32 *arg0, s32 arg1, s32 arg2)
{
    f32 sp54[3];
    f32 sp44[3];
    s32 active;
    s32 count;
    s32 i;

    active = character_getActiveIndex();
    count = func_800F57C0(active);
    ml_vec3f_copy(sp44, arg0);
    sp44[1] += (f32)arg1;
    for (i = 0; i < count; i++)
    {
        if (func_800F0008(sp44, (f32)arg2, sp54, func_800F5794(active, sp54, i)))
        {
            return 1;
        }
    }
    return 0;
}
#endif

void func_8010D09C(s32 arg0, f32 *arg1, f32 arg2)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];
    f32 sp18;

    sp18 = 1.0f / time_getDelta();
    character_getCoords(arg0, sp28);
    func_800F5A2C(arg0, 8, sp34);
    ml_getdiff_vec3f(sp1C, sp28, sp34);
    ml_vec3f_apply_scale(sp1C, arg2 * sp18);
    ml_vec3f_sum(arg1, sp28, sp1C);
}

void func_8010D12C(s32 arg0, f32 *arg1, f32 arg2, s32 arg3)
{
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];
    f32 sp1C;

    sp1C = 1.0f / time_getDelta();
    character_getCoords(arg0, sp38);
    func_800F5A2C(arg0, 8, sp44);
    func_800F5A2C(arg0, arg3, sp20);
    ml_vec3f_subtract(sp20, sp38);
    ml_getdiff_vec3f(sp2C, sp38, sp44);
    ml_vec3f_apply_scale(sp2C, arg2 * sp1C);
    ml_vec3f_sum(arg1, sp38, sp2C);
    ml_vec3f_add(arg1, sp20);
}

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

s32 func_8010D290(s32 arg0)
{
    s32 active;
    s32 i;

    active = character_getActiveIndex();
    if (active == -1)
    {
        return -1;
    }
    if (func_800F6438(active) && !character_includedInTransformMask(active, arg0))
    {
        return active;
    }
    for (i = 0; i != 8; i++)
    {
        if (i == active)
        {
            continue;
        }
        if (func_800F6438(i) && !character_includedInTransformMask(i, arg0))
        {
            return i;
        }
    }
    return -1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010D350.s")
#else
// NONMATCHING: frame 8 bytes too big (locals 8 higher on stack); $f20/$f22 swapped; 0x425c lui before 0x4000
s32 func_8010D350(f32 *arg0, f32 *arg1, f32 arg2, s32 arg3)
{
    f32 sp9C[3];
    f32 sp90[3];
    f32 sp84[3];
    f32 sp78[3];
    f32 f22;
    f32 f20;
    f32 f24;
    f32 two;
    s32 i;

    ml_vec3f_copy(sp90, arg0);
    ml_vec3f_copy(sp84, arg1);
    f24 = 120.0f;
    two = 2.0f;
    for (i = 0; i < character_getMaxCharacters(); i++)
    {
        if (func_800F6438(i) == 0)
        {
            continue;
        }
        if (i == arg3)
        {
            continue;
        }
        f20 = arg2 * two;
        f22 = 55.0f + arg2;
        character_getCoords(i, sp9C);
        f24 = f24 + f20;
        sp9C[1] = sp9C[1] - arg2;
        if (func_800F0734(sp90, sp84, sp9C, f22, f24, sp78, sp78))
        {
            return i;
        }
    }
    return -1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE5DF0/func_8010D490.s")
#else
// NONMATCHING: 100000000.0f from .rodata not D_80126530; locals 0x14 higher; arg0 in $s5 not $s4
s32 func_8010D490(f32 *arg0, f32 *arg1, f32 arg2, f32 arg3, s32 arg4)
{
    f32 sp74[3];
    f32 sp68[3];
    f32 sp50[3];
    f32 d;
    f32 norm;
    s32 ret;
    s32 i;

    ml_vec3f_copy(sp50, arg1);
    norm = func_800F0C68(arg0, sp50, arg2, arg3);
    ret = -1;
    d = 100000000.0f;
    for (i = 0; i < character_getMaxCharacters(); i++)
    {
        if (func_800F6438(i) == 0)
        {
            continue;
        }
        if (i == arg4)
        {
            continue;
        }
        func_800F5BF0(i, sp74);
        ml_getdiff_vec3f(sp68, sp74, arg0);
        sp68[0] = ml_vec3f_magnitude_sq(sp68);
        if (sp68[0] < d)
        {
            if (func_800F0BD0(sp68, sp50, arg2, norm))
            {
                ret = i;
                d = sp68[0];
            }
        }
    }
    if (ret != -1)
    {
        return ret;
    }
    return -1;
}
#endif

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

s32 func_800F682C(s32);

void func_8010D6E0(Actor *arg0, f32 *arg1, f32 arg2, f32 arg3)
{
    s32 i;

    for (i = 0; i != 8; i++)
    {
        if (!func_800F6438(i))
        {
            continue;
        }
        if (func_800F682C(i) && !func_80109EE0(arg0, 1))
        {
            continue;
        }
        func_800F4F34(i, arg1, arg2, arg3);
    }
}
