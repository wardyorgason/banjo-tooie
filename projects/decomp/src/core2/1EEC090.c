#include "core2/1EEC090.h"

void func_801107F0(u8 *self, u8 *arg1);
s32 func_800FAB50(f32 *arg0, f32 *arg1, f32 *arg2, s32 arg3, f32 arg4);

s32 func_80110898(u8* arg0);
s32 func_8010FFD0(u8* arg0);
void func_80110770(u8* arg0, f32* arg1);
s32 func_80110840(u8* arg0);
void func_80113688(u8* arg0, u8* arg1, f32* arg2);
f32 func_800F5B64(s32 arg0, f32* arg1);
s32 func_800C6A7C(f32* arg0, f32* arg1, f32* arg2, s32 arg3);
s32 func_800E8714(s32 arg0);
void func_800E8870(u8 arg0, f32 arg1);
void func_800E87E0(s32 arg0);
void func_800CB0E8(void* arg0, f32* arg1, s32 arg2);
void func_800CA740(f32* arg0, f32* arg1);
s32 func_80112E98(u8* arg0, f32* arg1, f32* arg2, f32 arg3, s32 arg4, s32 arg5);
f32 func_800FF060(f32, f32 *, f32, f32, f32, f32);
s32 func_800CACEC(f32 *, f32 *, f32);
void func_800CA8F4(f32 *, f32 *, f32 *);
typedef struct {
    s32 unk0;
    f32 unk4;
    u8 unk8;
    u8 pad9[3];
} Unk4184_Entry;

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 pad5[3];
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14[3];
    u8 pad20[0x18];
    s32 unk38;
    f32 unk3C[3];
    Unk4184_Entry unk48[7];
} Unk4184;

f32 func_800F1738(f32, f32, f32);
s32 func_800C6C94(f32*, f32, f32*, s32);
s32 func_80114184(Unk4184*, f32*, f32, s32, s32);
s32 func_8011458C(f32*, f32*, f32*);
f32 func_80114774(Unk4184*, f32*, s32, f32*);
s32 func_8010FF80(s32);
s32 func_800A940C(s32);
s32 func_800F711C(s32);
void func_80112D90(u8*, f32, f32, s32, s32);
f32 func_800C9588();
s32 func_800C954C();
f32 ml_vec3f_magnitude_sq(f32*);
void ml_vec3f_translate_scale(f32*, f32*, f32);
void func_801134F0(f32* arg0, f32 arg1);
void func_800AAD28(f32* arg0);
s32 func_80110060(u8* arg0);
void func_801135D0(f32* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4);
void func_80114CF4(u8* arg0, f32* arg1, s32 arg2, f32* arg3);
s32 func_800FB3C0(f32* arg0, f32* arg1, f32 arg2, f32* arg3, s32 arg4, s32 arg5);

s32 func_801127A0() 
{
    return 0x24;
}

void func_801127A8(PlayerState* arg0, f32* arg1)
{
    func_80112550(arg0, arg1);
}

void func_801127C8(f32 arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4)
{
    f32 diff;
    f32 absDiff;
    f32 mag;

    diff = func_800F1DCC(arg0, *arg1);
    absDiff = mlAbsF(diff);
    if (0.1f < absDiff) {
        mag = func_800FF060(diff, arg2, 1000.0f, -560.0f, 75.0f, time_getDelta());
        if ((absDiff < mlAbsF(mag)) && (0.0f < *arg2 * diff)) {
            mag = diff;
            *arg2 = 0.0f;
        }
        *arg1 = ml_normalizeAngle_f(*arg1 + mag);
    } else {
        *arg2 = 0.0f;
        *arg1 = arg0;
    }
}

void func_801128D4(f32 arg0, f32* arg1, f32* arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 phi_f0;
    f32 sp38;
    s32 pad34;
    f32 sp30;
    f32 sp2C;

    if (arg0 == *arg1) {
        *arg2 = 0.0f;
        return;
    }
    sp30 = time_getDelta();
    sp38 = func_800F1DCC(arg0, *arg1);
    if (mlAbsF(sp38) < arg5) {
        *arg2 = func_800F1344(sp38, 0.0f, arg5, 10.0f, arg4);
    }
    else {
        phi_f0 = arg3 * sp30;
        if (sp38 < 0.0f) {
            phi_f0 = -phi_f0;
        }
        *arg2 += phi_f0;
        if (*arg2 < 0.0f) {
            if (*arg2 < -arg4) {
                *arg2 = -arg4;
            }
        }
        else if (arg4 < *arg2) {
            *arg2 = arg4;
        }
    }
    sp2C = *arg2 * sp30;
    if ((mlAbsF(sp2C) > mlAbsF(sp38)) && ((sp2C * sp38) > 0.0f)) {
        *arg2 = 0.0f;
        *arg1 = arg0;
        sp2C = 0.0f;
    }
    *arg1 = ml_normalizeAngle_f(*arg1 + sp2C);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
} PlayerObj;

void func_801160DC(PlayerState*, f32);
void func_80112D08(u8*, s32, f32, f32);
s32 func_800F6640(s32);
s32 func_800F6690(s32);
s32 func_801143A4(f32*, f32*, f32, f32*);
f32 func_80114444(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEC090/func_80112A84.s")
#else
// NONMATCHING: block order, branch-likely direction, two stack slots swapped, one redundant reload
void func_80112A84(u8* arg0)
{
    s32 sp6C;
    f32 sp64;
    f32 sp68;
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp38[2];
    s32 sp34;
    PlayerObj* obj;

    obj = *(PlayerObj**)(arg0 + 0x60);
    if (obj->unkC == 0) {
        sp6C = 0;
        sp64 = 0.0f;
        sp68 = 0.0f;
    } else {
        sp6C = 5;
        obj = *(PlayerObj**)(arg0 + 0x60);
        obj->unk1C += time_getDelta();
        func_801127A8((PlayerState*)arg0, sp58);
        func_801107F0(arg0, sp40);
        ml_getdiff_vec3f(sp4C, sp40, sp58);
        func_800F1A88(sp4C, sp38);
        obj = *(PlayerObj**)(arg0 + 0x60);
        if (obj->unk20 < obj->unk1C) {
            sp38[1] = obj->unk10;
        }
        if (mlAbsF(obj->unk10 - sp38[1]) < 1.0f) {
            sp34 = 1;
        } else {
            sp34 = 0;
        }
        obj = *(PlayerObj**)(arg0 + 0x60);
        sp68 = obj->unk14;
        sp64 = obj->unk10;
        if (obj->unkC == 1) {
            func_801127C8(sp64, &obj->unk14, &obj->unk18, 50.0f, 3.0f);
        } else {
            func_801128D4(sp64, &obj->unk14, &obj->unk18, 800.0f, 160.0f, 100.0f);
        }
        func_801160DC((PlayerState*)arg0, 0.0f);
        if (sp34 != 0) {
            (*(PlayerObj**)(arg0 + 0x60))->unkC = 0;
            (*(PlayerObj**)(arg0 + 0x60))->unkE = 0;
        }
    }
    func_80112D08(arg0, sp6C, sp68, sp64);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEC090/func_80112C3C.s")
#else
// NONMATCHING: jump table label (.rodata vs jtbl_) only; code identical
typedef struct {
    f32 unk0;
    f32 unk4;
    s32 unk8;
} Unk112C3CObj;

f32 func_80112C3C(u8* arg0, f32 arg1)
{
    Unk112C3CObj* obj;

    obj = *(Unk112C3CObj**)(arg0 + 0x60);
    switch (obj->unk8) {
    case 1:
    case 2:
    case 5:
        arg1 = func_800F1738(arg1, obj->unk0, obj->unk4);
        break;
    case 3:
        if (func_800F1DCC(arg1, obj->unk0) < 0.0f) {
            arg1 = (*(Unk112C3CObj**)(arg0 + 0x60))->unk0;
        }
        break;
    case 4:
        if (0.0f < func_800F1DCC(arg1, obj->unk0)) {
            arg1 = (*(Unk112C3CObj**)(arg0 + 0x60))->unk0;
        }
        break;
    }
    return arg1;
}
#endif

void func_80112D08(u8* arg0, s32 arg1, f32 arg2, f32 arg3)
{
    *(s32*)(*(u8**)(arg0 + 0x60) + 8) = arg1;
    *(f32*)(*(u8**)(arg0 + 0x60) + 0) = arg2;
    *(f32*)(*(u8**)(arg0 + 0x60) + 4) = arg3;
}

void func_80112D2C(u8* arg0)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    func_801107F0(arg0, sp34);
    func_801127A8((PlayerState*)arg0, sp1C);
    ml_getdiff_vec3f(sp28, sp34, sp1C);
    func_800F1EA4(sp28, (f32*)(*(u8**)(arg0 + 0x60) + 0x14));
    *(f32*)(*(u8**)(arg0 + 0x60) + 0x18) = 0.0f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEC090/func_80112D90.s")
#else
// NONMATCHING: 1.2f comes from .rodata instead of the D_801265A8 label (the symbol has no linkable name here)
void func_80112D90(u8* arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4)
{
    u8* p;
    f32 v;

    p = *(u8**)(arg0 + 0x60);
    if (arg4 < *(s16*)(p + 0xE)) {
        return;
    }
    if (arg3 != *(s16*)(p + 0xC)) {
        func_80112D2C(arg0);
    }
    p = *(u8**)(arg0 + 0x60);
    *(f32*)(p + 0x10) = arg1;
    *(f32*)(*(u8**)(arg0 + 0x60) + 0x1C) = 0.0f;
    p = *(u8**)(arg0 + 0x60);
    v = mlAbsF(func_800F1DCC(*(f32*)(p + 0x10), *(f32*)(p + 0x14))) * 1.2f / arg2;
    *(f32*)(*(u8**)(arg0 + 0x60) + 0x20) = v;
    *(s16*)(*(u8**)(arg0 + 0x60) + 0xC) = arg3;
    *(s16*)(*(u8**)(arg0 + 0x60) + 0xE) = arg4;
}
#endif

void func_80112E50(u8* arg0, f32 arg1, s32 arg2)
{
    u8* temp_v0;

    temp_v0 = *(u8**)(arg0 + 0x60);
    if (*(s16*)(temp_v0 + 0xC) == 0) {
        return;
    }
    if (arg2 != *(s16*)(temp_v0 + 0xE)) {
        return;
    }
    *(f32*)(temp_v0 + 0x10) = *(f32*)(temp_v0 + 0x14) + arg1;
}

s32 func_80112E84(u8* arg0)
{
    return *(s16*)(*(u8**)(arg0 + 0x60) + 0xC);
}

s32 func_80112E90() 
{
    return 0x80;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEC090/func_80112E98.s")
#else
// NONMATCHING: table pointer in v1 not s4 (s4/s5 swapped), loop end kept in a register instead of re-read,
// guard tested at the top with bc1f instead of at the bottom with bc1fl, switch lui hoisted early; calls identical
typedef struct {
    f32* unk0;
    s32 unk4;
} Unk12E98_Tbl;

extern Unk12E98_Tbl D_80124A38;
extern Unk12E98_Tbl D_80124A40;
extern Unk12E98_Tbl D_80124A48;
void func_80110770(u8* arg0, f32* arg1);
void func_801113B8(u8* arg0);
f32 ml_vec3f_distance(f32* arg0, f32* arg1);

s32 func_80112E98(u8* arg0, f32* arg1, f32* arg2, f32 arg3, s32 arg4, s32 arg5)
{
    f32 sp9C[3];
    f32 sp88[3];
    f32 sp78[3];
    Unk12E98_Tbl* tbl;
    f32* p;
    f32* end;
    f32 val;
    f32 lim;

    lim = ml_max_f(150.0f, arg3 - 100.0f);
    switch (arg4) {
    case 0:
    default:
        tbl = &D_80124A38;
        lim = 150.0f;
        break;
    case 1:
        tbl = &D_80124A40;
        break;
    case 2:
    case 3:
        tbl = &D_80124A48;
        break;
    }
    end = tbl->unk0 + tbl->unk4;
    for (p = tbl->unk0; p < end; p++) {
        val = *p;
        if (arg4 == 3) {
            val = -val;
        }
        ml_getScaledVec3f(sp9C, arg2, -arg3);
        func_800EF934(sp9C, sp9C, val);
        ml_vec3f_sum(sp78, arg1, sp9C);
        func_800FAB50(arg1, sp78, sp88, arg5, 50.0f);
        func_800FB3C0(arg1, sp78, 50.0f, sp88, 4, arg5);
        if (lim < ml_vec3f_distance(arg1, sp78)) {
            func_80110770(arg0, sp78);
            func_801113B8(arg0);
            return 1;
        }
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEC090/func_8011309C.s")
#else
// NONMATCHING: jump table and 1500.0f labels (.rodata vs jtbl_/D_801265B0); branch-likely delay slot scheduling in the tail (move v0,zero)
s32 func_8011309C(u8* arg0, s32 arg1)
{
    f32 sp84[3];
    f32 sp78[3];
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp2C;
    f32 sp28;

    sp28 = func_800F5B64(func_80110840(arg0), sp60);
    func_801107F0(arg0, sp48);
    ml_getdiff_vec3f(sp6C, sp60, sp48);
    ml_vec3f_getNormalized(sp78, sp6C);
    ml_vec3f_copy(sp54, sp60);
    sp2C = ml_vec3f_magnitude(sp6C);
    if (1500.0f < sp2C) {
        ml_getScaledVec3f(sp6C, sp78, 1500.0f);
        ml_vec3f_sum(sp54, sp48, sp6C);
    }
    switch (*(s32*)(*(u8**)(arg0 + 0x28) + 0x10)) {
    case 0:
        ml_vec3f_clear(sp3C);
        break;
    case 1:
        ml_getScaledVec3f(sp3C, sp78, sp28);
        func_800EF934(sp3C, sp3C, -90.0f);
        break;
    case 2:
        ml_getScaledVec3f(sp3C, sp78, sp28);
        func_800EF934(sp3C, sp3C, 90.0f);
        break;
    case 3:
        ml_vec3f_assign_value(sp3C, 0.0f, sp28, 0.0f);
        break;
    case 4:
        ml_vec3f_clear(sp3C);
        break;
    }
    ml_vec3f_sum(sp30, sp3C, sp54);
    if (func_800C6A7C(sp48, sp30, sp84, 0x860020)) {
        *(s32*)(*(u8**)(arg0 + 0x28) + 0x10) += 1;
        if (*(s32*)(*(u8**)(arg0 + 0x28) + 0x10) < 5) {
            return 0;
        }
        *(s32*)(*(u8**)(arg0 + 0x28) + 0x10) = 0;
        return func_80112E98(arg0, sp60, sp78, sp2C, arg1, 0x860020);
    }
    *(s32*)(*(u8**)(arg0 + 0x28) + 0x10) = 0;
    return 0;
}
#endif

s32 func_8011329C(u8* arg0)
{
    f32 sp34[3];
    f32 sp28[3];

    if (func_8010FFD0((u8*)func_80110898(arg0)) != 0) {
        return 0;
    }
    func_801107F0(arg0, sp28);
    ml_vec3f_copy(sp34, sp28);
    func_80113688(arg0, *(u8**)(arg0 + 0x28), sp28);
    func_80110770(arg0, sp28);
    return (u32)ml_vec3f_is_equal(sp34, sp28) < 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEC090/func_80113320.s")
#else
// NONMATCHING: stack slots 4 bytes low and frame 8 bytes small
s32 func_80113320(u8* arg0, f32* arg1)
{
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];

    ml_vec3f_copy(sp20, arg1);
    func_800F5B64(func_80110840(arg0), sp38);
    if (func_800C6A7C(sp38, sp20, sp2C, 0x860020) != 0) {
        return 0;
    }
    return 1;
}
#endif

void func_8011337C(u8* arg0)
{
    s32 i;

    func_801107F0(arg0, *(u8**)(arg0 + 0x28));
    *(s32*)(*(u8**)(arg0 + 0x28) + 0x10) = 0;
    *(u8*)(*(u8**)(arg0 + 0x28) + 0x14) = 0;
    for (i = 0; i != 4; i++) {
        *(u8*)(*(u8**)(arg0 + 0x28) + 0x34 + i) = func_800E8714(1);
        func_800E8870(*(u8*)(*(u8**)(arg0 + 0x28) + 0x34 + i), 10.0f);
    }
}

void func_80113410(u8* arg0)
{
    s32 i;

    for (i = 0; i != 4; i++) {
        if (*(u8*)(*(u8**)(arg0 + 0x28) + 0x34 + i) != 0) {
            func_800E87E0(*(u8*)(*(u8**)(arg0 + 0x28) + 0x34 + i));
            *(u8*)(*(u8**)(arg0 + 0x28) + 0x34 + i) = 0;
        }
    }
}

void func_8011347C(u8* arg0)
{
    func_801107F0(arg0, *(u8**)(arg0 + 0x28));
}

s32 func_8011349C(u8* arg0, f32* arg1)
{
    f32 sp2C[3];
    f32 sp20[3];

    ml_vec3f_copy(sp2C, arg1);
    if (func_800FAB50((f32*)arg0, sp2C, sp20, 0x820020, 50.0f) != 0) {
        return 0;
    }
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEC090/func_801134F0.s")
#else
// NONMATCHING: float regs f20/f22/f24 assigned differently, frame 96 vs 88, rodata vs R_ label
void func_801134F0(f32* arg0, f32 arg1)
{
    f32 sp54[3];
    s32 i;

    i = 0;
    if (func_800C6C94(arg0, arg1, sp54, 0x820020) != 0) {
        do {
            if (ml_vec3f_magnitude_sq(sp54) < 0.01f) {
                return;
            }
            ml_vec3f_translate_scale(arg0, sp54, 1.5f);
            i++;
            if (func_800C6C94(arg0, arg1, sp54, 0x820020) == 0) {
                return;
            }
        } while (i != 1);
    }
}
#endif

void func_801135D0(f32* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_getdiff_vec3f(sp34, arg3, arg2);
    ml_getdiff_vec3f(sp28, arg1, arg0);
    ml_getdiff_vec3f(sp1C, sp34, sp28);
    ml_vec3f_translate_scale(arg3, arg4, -ml_vec3f_dot_product(arg4, sp1C));
}

void func_80113640(f32* arg0, f32* arg1, f32* arg2)
{
    f32 sp24[3];

    func_800FAB50(arg1, arg2, sp24, 0x820020, 45.0f);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEC090/func_80113688.s")
#else
// NONMATCHING: frame 120 vs 128, spill slots 44/40 vs 88/84, 0.0001f comes from .rodata rather than the
// D_801265CC label, and constant/arg load scheduling in the sp58/sp54 block differ; calls identical
void func_80113688(u8* arg0, u8* arg1, f32* arg2)
{
    f32 sp68[3];
    f32 sp5C[3];
    f32 sp74[3];
    f32 sp30[9];
    s32 sp58;
    s32 sp54;
    u8* p;

    func_801134F0((f32*)arg1, 45.0f);
    if (ml_vec3f_distance_sq((f32*)arg1, arg2) < 0.0001f) {
        return;
    }
    ml_vec3f_copy(sp68, (f32*)arg1);
    ml_vec3f_copy(sp5C, arg2);
    sp58 = func_800FAB50(sp68, sp5C, sp74, 0x820020, 45.0f);
    if (sp58 == 0) {
        sp54 = func_800FB3C0(sp68, sp5C, 45.0f, sp74, 3, 0x820020);
    }
    if ((sp58 == 0) && (sp54 == 0)) {
        return;
    }
    func_800AAD28(sp30);
    p = (u8*)func_80110060((u8*)func_80110898(arg0));
    func_80114CF4(p, sp30, *(s32*)((sp58 != 0 ? (u8*)sp58 : (u8*)sp54) + 8), sp74);
    func_801135D0(sp68, sp5C, (f32*)arg1, arg2, sp74);
    func_800FAB50((f32*)arg1, arg2, sp74, 0x820020, 45.0f);
}
#endif

s32 func_801137E4(s32 arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4)
{
    f32 sp2C[3];
    f32 sp20[3];
    f32 d;

    if (func_800C6A7C(arg1, arg3, sp2C, 0x860020) != 0) {
        ml_getdiff_vec3f(sp20, arg3, arg2);
        ml_vec3f_normalizeMagnitude(sp20);
        d = ml_vec3f_dot_product(sp20, sp2C);
        if (d < 0.0f) {
            return 0;
        }
        *arg4 = (90.0f - func_80013A7C(d)) + 5.0f;
        return 1;
    }
    return 0;
}

s32 func_801138A0(u8* arg0)
{
    u8* p;

    p = *(u8**)(arg0 + 0x28);
    if (*(u8*)(p + 0x14) != 0) {
        return 0;
    }
    if (*(s16*)(p + 0xC) >= 4) {
        *(s16*)(p + 0xE) = *(s16*)(p + 0xE) + 1;
    } else {
        *(s16*)(p + 0xE) = 0;
    }
    return *(s16*)(*(u8**)(arg0 + 0x28) + 0xE) >= 5;
}

void func_801138F4(u8* arg0)
{
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];

    func_80112550((PlayerState*)arg0, sp4C);
    func_801107F0(arg0, sp40);
    ml_getdiff_vec3f(sp34, sp4C, sp40);
    ml_vec3f_getNormalized(sp28, sp34);
    func_80112E98(arg0, sp4C, sp28, ml_vec3f_magnitude(sp34), 0, 0x20020);
}

void func_8011396C(u8* arg0, s32 arg1)
{
    *(u8*)(*(u8**)(arg0 + 0x28) + 0x14) = arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEC090/func_80113978.s")
#else
// NONMATCHING: register allocation (v0/v1/t0/t1), frame 152 vs 160, scheduling/delay slots, bgezl vs bltzl, final return folds sp80, rodata vs R_ label
typedef struct {
    u8 pad0[0x14];
    u8 unk14;
    u8 pad15[3];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    u8 pad28[0x14];
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    f32 unk4C[3];
    f32 unk58[3];
    f32 unk64[3];
    f32 unk70[3];
    s32 unk7C;
} Unk3978_P;

#define PP ((Unk3978_P*)(*(s32*)((u8*)arg0 + 0x28)))

f32 func_80113978(PlayerState* arg0, s32 arg1, s32 arg2)
{
    f32 sp94[3];
    f32 sp88[3];
    f32 sp80;
    s32 sp84;
    s32 sp7C;
    f32 sp6C;
    f32 sp68;
    f32 sp60[2];
    f32 sp54[3];
    f32 sp48[3];
    f32 sp38;
    s32 dir;
    s32 cnt;
    s32 hit;
    Unk3978_P* p;

    sp84 = func_80110840((u8*)arg0);
    sp80 = 0.0f;
    sp7C = func_8010FF80(func_80110898((u8*)arg0));
    if (func_800F711C(sp84) == 0 || PP->unk14 != 0) {
        return 0.0f;
    }
    func_80112550(arg0, sp94);
    func_800CA7E4(sp7C, sp88);
    if (arg1 != 0) {
        p = PP;
        cnt = 0;
        dir = 0;
        hit = 0;
        sp6C = 0.0f;
        if (p->unk40 >= 4) {
            cnt = 1;
            dir = -1;
        }
        if (p->unk48 >= 4) {
            cnt++;
            dir++;
        }
        if (cnt != 0) {
            if (dir == 0) {
                dir = -1;
                if (p->unk24 < p->unk1C) {
                    dir = 1;
                }
            }
            if (dir < 0) {
                if (func_801137E4((s32)arg0, sp94, sp88, PP->unk58, &sp6C) != 0) {
                    hit = 1;
                }
            } else {
                if (func_801137E4((s32)arg0, sp94, sp88, PP->unk70, &sp6C) != 0) {
                    hit = 1;
                }
            }
        }
        if (hit != 0) {
            ml_getdiff_vec3f(sp48, sp88, sp94);
            func_800F1A88(sp48, sp60);
            sp68 = ((dir >= 0) ? 1.0f : -1.0f) * sp6C;
            func_800EF934(sp54, sp48, sp68 * 0.2f);
            ml_vec3f_add(sp54, sp94);
            if (func_8011349C((u8*)sp88, sp54) != 0) {
                func_80112D90((u8*)arg0, ml_normalizeAngle_f(sp60[1] + sp68), sp6C * 0.25f, 1, 1);
                PP->unk7C = dir;
            }
        } else if (PP->unk7C != 0) {
            func_80112E50((u8*)arg0, (f32)PP->unk7C * 2.5f, 1);
            PP->unk7C = 0;
        }
    }
    if (arg2 != 0) {
        p = PP;
        cnt = 0;
        dir = 0;
        hit = 0;
        sp38 = 0.0f;
        if (p->unk44 >= 4) {
            cnt = 1;
            dir = -1;
        }
        if (p->unk3C >= 4) {
            cnt++;
            dir++;
        }
        if (cnt != 0) {
            if (dir == 0) {
                dir = -1;
                if (p->unk18 < p->unk20) {
                    dir = 1;
                }
            }
            if (dir < 0) {
                if (func_801137E4((s32)arg0, sp94, sp88, PP->unk64, &sp38) != 0) {
                    hit = 1;
                }
            } else {
                if (func_801137E4((s32)arg0, sp94, sp88, PP->unk4C, &sp38) != 0) {
                    hit = 1;
                }
            }
        }
        if (hit != 0) {
            sp80 = func_800F0DC0(sp38, 10.0f);
        }
        return sp80;
    }
    return sp80;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEC090/func_80113D30.s")
#else
// NONMATCHING: stack slot of the sp60 spill (0x60 in original, 0x70 here); otherwise identical
typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    u8 padE[0xA];
    s32 unk18[4];
    u8 pad28[0xC];
    u8 unk34[4];
    s8 unk38[4];
    s32 unk3C[4];
    f32 unk4C[4][3];
} Unk3D30_P;

s32 func_800E8918(u8, s32, f32*, s32);
void* func_800CA7A4(s32);
void func_80019224(f32*, f32*);

#define PP3 ((Unk3D30_P*)(*(s32*)(arg0 + 0x28)))

void func_80113D30(u8* arg0)
{
    f32 spBC[3];
    f32 spB0[3];
    f32 spA4[3];
    f32 sp98[3];
    f32 sp8C[3];
    f32 sp80[3];
    f32 sp74[3];
    s32 sp60;
    s32 s0;
    s32 cam;
    f32 mag;
    s32 i;

    s0 = func_80110840(arg0);
    cam = func_8010FF80(func_80110898(arg0));
    sp60 = func_800A940C(s0);
    mag = func_80112550((PlayerState*)arg0, spA4);
    func_800CA7E4(cam, sp8C);
    ml_getdiff_vec3f(spB0, spA4, sp8C);
    ml_vec3f_getNormalized(spBC, spB0);
    ml_vec3f_copy(sp98, spA4);
    mlMtxSet(func_800CA7A4(cam));
    for (i = 0; i < 4; i++) {
        switch (i) {
        case 0:
            ml_vec3f_assign_value(sp80, 0.0f, -mag, 0.0f);
            break;
        case 1:
            ml_vec3f_assign_value(sp80, mag, 0.0f, 0.0f);
            break;
        case 2:
            ml_vec3f_assign_value(sp80, 0.0f, mag, 0.0f);
            break;
        case 3:
            ml_vec3f_assign_value(sp80, -mag, 0.0f, 0.0f);
            break;
        }
        func_80019224(sp80, sp80);
        ml_vec3f_sum(sp74, sp80, sp98);
        func_800E8830(PP3->unk34[i], sp74);
        PP3->unk38[i] = func_800E8918(PP3->unk34[i], sp60, PP3->unk4C[i], 0);
        if (PP3->unk38[i] == 0) {
            if (PP3->unk18[i] == 0) {
                PP3->unk18[i] = func_8001211C();
            }
            PP3->unk3C[i]++;
        } else {
            PP3->unk18[i] = 0;
            PP3->unk3C[i] = PP3->unk18[i];
        }
    }
    PP3->unkC = 0;
    for (i = PP3->unkC; i < 4; i++) {
        if (PP3->unk3C[i] >= 4) {
            PP3->unkC++;
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEC090/func_80113FF0.s")
#else
// NONMATCHING: registers, block scheduling, branch-likely, base*12 strength-reduced
s32 func_80113FF0(u8* arg0)
{
    f32 best;
    s32 idx;
    s32 base;
    u8* p;

    best = -1.0f;
    idx = -1;
    if (*(u8*)(arg0 + 0x50)) {
        best = *(f32*)(arg0 + 0x4C);
        idx = 0;
    }
    if (*(u8*)(arg0 + 0x5C)) {
        if ((idx == -1) || (*(f32*)(arg0 + 0x58) < best)) {
            best = *(f32*)(arg0 + 0x58);
            idx = 1;
        }
    }
    if (*(u8*)(arg0 + 0x68)) {
        if ((idx == -1) || (*(f32*)(arg0 + 0x64) < best)) {
            best = *(f32*)(arg0 + 0x64);
            idx = 2;
        }
    }
    base = 3;
    p = arg0 + base * 0xC;
    if (*(u8*)(p + 0x50)) {
        if ((idx == -1) || (*(f32*)(p + 0x4C) < best)) {
            best = *(f32*)(p + 0x4C);
            idx = base;
        }
    }
    if (*(u8*)(p + 0x5C)) {
        if ((idx == -1) || (*(f32*)(p + 0x58) < best)) {
            best = *(f32*)(p + 0x58);
            idx = base + 1;
        }
    }
    if (*(u8*)(p + 0x68)) {
        if ((idx == -1) || (*(f32*)(p + 0x64) < best)) {
            best = *(f32*)(p + 0x64);
            idx = base + 2;
        }
    }
    if (*(u8*)(p + 0x74)) {
        if ((idx == -1) || (*(f32*)(p + 0x70) < best)) {
            idx = base + 3;
        }
    }
    return idx;
}
#endif

void func_8011413C(void* arg0, f32* arg1, f32 arg2, s32 arg3)
{
    if (arg3 != 0) {
        func_800CB0E8(arg0, arg1, arg3 - 1);
    } else {
        func_800CA740(arg0, arg1);
    }
    ml_vec3f_apply_scale(arg1, arg2);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEC090/func_80114184.s")
#else
// NONMATCHING: stack slots of locals, swc1/sb store order in one branch, rodata vs R_ label
s32 func_80114184(Unk4184* arg0, f32* arg1, f32 arg2, s32 arg3, s32 arg4)
{
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp50;
    f32 sp44[3];
    f32 sp30[3];
    s32 sp40;
    f32* sp2C;
    s32 i;

    if (arg3 == 0) {
        return func_80113FF0((u8*)arg0);
    }
    func_800CA8F4(arg1, sp60, sp54);
    if (arg0->unk3 != 0) {
        sp2C = arg0->unk3C;
        if (ml_vec3f_dot_product(sp54, sp2C) < 0.1f) {
            ml_getdiff_vec3f(sp30, sp60, arg0->unk14);
            arg0->unk48[6].unk4 = ml_vec3f_dot_product(sp30, sp2C);
            arg0->unk48[6].unk8 = 1;
            arg0->unk48[6].unk0 = arg0->unk38;
            goto next;
        }
    }
    arg0->unk48[6].unk0 = 0;
    arg0->unk48[6].unk8 = 0;
    arg0->unk48[6].unk4 = -1.0f;
next:
    func_8011413C(arg1, sp6C, arg2, arg0->unk0);
    ml_vec3f_add(sp6C, sp60);
    sp40 = func_800C6A7C(sp60, sp6C, sp44, arg4);
    if (sp40 != 0) {
        sp50 = ml_vec3f_distance(sp60, sp6C);
        ml_vec3f_subtract(sp6C, sp60);
        arg0->unk48[arg0->unk0].unk0 = *(s32*)(sp40 + 8);
        arg0->unk48[arg0->unk0].unk8 = 1;
    } else {
        sp50 = -1.0f;
        arg0->unk48[arg0->unk0].unk0 = 0;
        arg0->unk48[arg0->unk0].unk8 = 0;
    }
    arg0->unk48[arg0->unk0].unk4 = sp50;
    arg0->unk0++;
    if (arg0->unk0 >= 6) {
        arg0->unk0 = 0;
    }
    arg0->unk2 = 0;
    for (i = 0; i < 7; i++) {
        if (arg0->unk48[i].unk0 != 0) {
            if ((arg0->unk48[i].unk0 & 0x20020) != 0) {
                arg0->unk2 = 1;
            } else {
                arg0->unk2 = 0;
                break;
            }
        }
    }
    return func_80113FF0((u8*)arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEC090/func_801143A4.s")
#else
// NONMATCHING: branch-likely/delay slot and one block order only
s32 func_801143A4(f32 *arg0, f32 *arg1, f32 arg2, f32 *arg3)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];
    f32 d;

    func_800CA8F4(arg0, sp34, sp28);
    ml_getdiff_vec3f(sp1C, arg1, sp34);
    d = ml_vec3f_dot_product(sp1C, sp28) - arg2;
    if (d < *arg3) {
        if (func_800CACEC(arg0, arg1, arg2) != 0) {
            *arg3 = d;
            return 1;
        }
        return 0;
    }
    return 0;
}
#endif

f32 func_80114444(s32 arg0)
{
    if (character_getTransform(arg0) == 0xD) {
        return 1.1f;
    }
    return 0.8f;
}

s32 func_8011447C(f32* arg0, f32* arg1)
{
    s32 i;
    s32 ret;
    f32 sp4C[3];
    f32 mag;

    ret = 0;
    i = 0;
    if (character_getMaxCharacters() > 0) {
        do {
            if (character_existsAtIndex(i) && character_existsAtIndex(i) &&
                func_800F6438(i) && func_800F6640(i) && func_800F6690(i)) {
                mag = func_80112550(func_80110014(func_800F5EF8(i)), sp4C);
                ret |= func_801143A4(arg0, sp4C, func_80114444(i) * mag, arg1);
            }
            i++;
        } while (i < character_getMaxCharacters());
    }
    return ret;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEC090/func_8011458C.s")
#else
// NONMATCHING: s7 saved-reg order, sp60 slot at 92 vs 96, rodata vs R_ label
typedef struct {
    u8 pad0[0x14];
    u16 unk14;
    u16 pad16;
    u16 pad18_15 : 15;
    u16 unk18_0 : 1;
} Unk8458C_Obj;

typedef struct {
    Unk8458C_Obj* unk0;
    s32 unk4;
    u32 pad8_5 : 27;
    u32 unk8_4 : 1;
    u32 unk8_3 : 1;
    u32 unk8_2 : 1;
    u32 unk8_1 : 1;
    u32 unk8_0 : 1;
} Unk8458C_Item;

s16** func_800BE444(f32*);
Unk8458C_Item* func_800E9E88(s16*);
Unk8458C_Item* func_800E9EB4(s16*);
Actor* func_80106790(Unk80132ED0*);
s32 func_801072A8(Actor*);
f32 func_800EC75C(s32, f32*);

s32 func_8011458C(f32* arg0, f32* arg1, f32* arg2)
{
    s16** list;
    Unk8458C_Item* p;
    Unk8458C_Item* end;
    Unk8458C_Obj* obj;
    Actor* actor;
    s32 ret;
    f32 sp60[3];

    ret = 0;
    list = func_800BE444(arg1);
    for (; *list != 0; list++) {
        p = func_800E9E88(*list);
        end = func_800E9EB4(*list);
        for (; p < end; p++) {
            if (p->unk8_4 && p->unk8_0 && !p->unk8_3) {
                obj = p->unk0;
                if (obj->unk18_0 && obj->unk14 != 0 && obj->unk14 != 0xFFFF) {
                    actor = func_80106790((Unk80132ED0*)obj);
                    if (actor->unk94_14 && !actor->unk64_17 && func_801072A8(actor) == 0) {
                        if (func_801143A4(arg0, sp60, func_800EC75C((s32)obj, sp60) * 0.8f, arg2) != 0) {
                            ret = 1;
                            if (*arg2 < 0.0f) {
                                *arg2 = 0.0f;
                                break;
                            }
                        }
                    }
                }
            }
        }
        if (p >= end) {
            continue;
        }
        break;
    }
    if (ret != 0) {
        if (*arg2 < 25.0f) {
            *arg2 = 25.0f;
        }
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEC090/func_80114774.s")
#else
// NONMATCHING: frame 72 vs 64 (extra 8-byte local in original), sp44 slot offset, rodata vs R_ label
f32 func_80114774(Unk4184* arg0, f32* arg1, s32 arg2, f32* arg3)
{
    f32 sp44;
    f32 res;
    f32 lim;
    s32 idx;

    idx = func_80114184(arg0, arg1, ml_max_f(350.0f, arg0->unkC), 1, 0x820020);
    res = arg0->unkC;
    if (idx != -1) {
        res = ml_min_f(res, arg0->unk48[idx].unk4 * 0.8f - 15.0f);
    }
    sp44 = res;
    if (func_8011447C(arg1, &sp44) != 0) {
        if (sp44 < 0.0f) {
            sp44 = 0.0f;
        }
        res = ml_min_f(res, sp44);
    }
    sp44 = res;
    if (res > 25.0f) {
        if (func_8011458C(arg1, arg3, &sp44) != 0) {
            res = ml_min_f(res, sp44);
        }
    }
    if (func_800C954C() != 0) {
        res = ml_min_f(res, func_800C9588() * 0.8f);
    }
    lim = arg0->unk2 ? 25.0f : 10.0f;
    if (res < lim) {
        res = lim;
    }
    return res;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEC090/func_8011490C.s")
#else
// NONMATCHING: stack slot offsets of the local arrays only (frame size same)
s32 func_8010FF80(s32);
s32 func_800A940C(s32);
s32 func_800E36D0(s32[3], s32[3], f32[3], f32[3]);
void func_800BED18(s32*, s32*);
s32 func_800BCC58(void);
void func_800BCC28(f32*, f32*);
s32 func_800A940C(s32);
f32 func_800C5190(s32);
void ml_vec3i_to_vec3f(f32[3], s32[3]);

void func_8011490C(Unk4184* arg0, s32 arg1, s32 arg2)
{
    f32* v;
    s32 sp7C[3];
    s32 sp70[3];
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp94[3];
    f32 sp88[3];
    f32 scale;
    s32 i;

    v = (f32*)func_8010FF80(arg1);
    func_800BED18(sp7C, sp70);
    func_800CA8F4(v, sp94, sp88);
    if (func_800BCC58() != 0) {
        ml_vec3i_to_vec3f(sp5C, sp7C);
        ml_vec3i_to_vec3f(sp50, sp70);
        func_800BCC28(sp5C, sp5C);
        func_800BCC28(sp50, sp50);
        for (i = 0; i < 3; i++) {
            if (sp5C[i] < (f32)sp7C[i]) {
                sp7C[i] = (s32)sp5C[i];
            }
            if ((f32)sp70[i] < sp50[i]) {
                sp70[i] = (s32)sp50[i];
            }
            if ((f32)sp70[i] < sp5C[i]) {
                sp70[i] = (s32)sp5C[i];
            }
            if (sp50[i] < (f32)sp7C[i]) {
                sp7C[i] = (s32)sp50[i];
            }
        }
    }
    arg0->unk10 = (f32)func_800E36D0(sp7C, sp70, sp94, sp88) + 100.0f;
    if (arg0->unk10 < 1000.0f) {
        arg0->unk10 = 1000.0f;
    } else if (arg0->unk10 > 32000.0f) {
        arg0->unk10 = 32000.0f;
    }
    arg0->unkC = arg0->unk10 * 0.0078125f;
    if (arg0->unk8 > 0.0f) {
        arg0->unkC = arg0->unk8;
    } else if (arg0->unkC < 10.0f) {
        arg0->unkC = 10.0f;
    } else {
        arg0->unkC = ml_min_f(arg0->unkC, func_80114774(arg0, v, arg1, sp94));
    }
    scale = 1.0f / func_800C5190(func_800A940C(arg2));
    if (scale != 1.0f) {
        arg0->unkC *= scale;
        arg0->unk10 *= scale;
    }
    if (arg0->unk8 > 0.0f && arg0->unk4 != 0) {
        arg0->unk4 = 0;
        arg0->unk8 = 0.0f;
    }
    arg0->unk3 = 0;
}
#endif

typedef struct {
    s32 unk0;
    f32 unk4;
    u8 unk8;
    u8 pad9[3];
} Unk80114BD4Elem;

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 pad5[3];
    f32 unk8;
    u8 padC[0x3C];
    Unk80114BD4Elem unk48[7];
} Unk80114BD4;

Unk80114BD4 *func_80114BD4(void)
{
    Unk80114BD4 *s;
    s32 i;

    s = heap_alloc(0x9C);
    s->unk2 = 0;
    s->unk0 = 0;
    s->unk3 = 0;
    s->unk4 = 0;
    s->unk8 = 0.0f;
    for (i = 0; i < 7; i++) {
        s->unk48[i].unk0 = 0;
        s->unk48[i].unk4 = -1.0f;
        s->unk48[i].unk8 = 0;
    }
    return s;
}

void func_80114C7C(void* arg0) 
{
    heap_free(arg0);
}
void func_80114C9C(u8* arg0, f32* arg1, f32* arg2)
{
    *arg1 = *(f32*)(arg0 + 0xC);
    *arg2 = *(f32*)(arg0 + 0x10);
}

void func_80114CB0(u8* arg0, f32 arg1)
{
    arg0[4] = 0;
    *(f32*)(arg0 + 8) = arg1;
}

void func_80114CC0(u8* arg0, f32 arg1)
{
    arg0[4] = 1;
    *(f32*)(arg0 + 8) = arg1;
}

void* func_80114CD4(void* arg0) 
{
    return defrag(arg0);
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEC090/func_80114CF4.s")
#else
// NONMATCHING: instruction order only (arg2 load scheduled before the sb)
void func_80114CF4(u8* arg0, f32* arg1, s32 arg2, f32* arg3)
{
    s32 i;

    if (!(arg2 & 0x40000)) {
        for (i = 0; i < 0x24; i += 12) {
            ml_vec3f_copy((f32*)(arg0 + 0x14 + i), (f32*)((u8*)arg1 + i));
        }
        ml_vec3f_copy((f32*)(arg0 + 0x3C), arg3);
        arg0[3] = 1;
        *(s32*)(arg0 + 0x38) = arg2;
    }
}
#endif
