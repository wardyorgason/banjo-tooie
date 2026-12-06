#include "core2/1EEBA50.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core1/1E2B200.h"
#include "core2/1ECE0B0.h"

s32 func_80110840(PlayerState *);
void func_801107F0(PlayerState *, f32 *);
s32 func_80110898(PlayerState *);
s32 func_8010FFD0(s32);
void func_80111F70(PlayerState *, f32 *, f32 *, s32, s32);
f32 func_800F5BC4(s32, f32 *);
void func_800F5470(s32, f32 *);
void func_800F51F0(s32, f32 *, f32 *);

s32 func_80112160() 
{
    return 0x34;
}

f32 func_80112168(PlayerState *arg0, f32 *arg1) {
    f32 sp2C;
    f32 sp20[3];
    s32 sp1C;

    sp1C = func_80110840(arg0);
    sp2C = func_800F5BC4(sp1C, arg1);
    character_getCoords(sp1C, sp20);
    ml_vec3f_add(arg1, sp20);
    return sp2C;
}

void func_801121B8(PlayerState* arg0, f32* arg1)
{
    func_80112168(arg0,arg1);
}

void func_801121D8(PlayerState *arg0, f32 *arg1) {
    character_getCoords(func_80110840(arg0), arg1);
}

void func_80112204(PlayerState *arg0, f32 *arg1) {
    f32 sp1C[3];

    func_80112168(arg0, arg1);
    func_800F5470(func_80110840(arg0), sp1C);
    arg1[0] = sp1C[0];
    arg1[2] = sp1C[2];
}

void func_80112250(PlayerState *arg0, f32 *arg1) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp34;
    f32 sp30;
    f32 temp;
    s32 sp28;

    sp28 = func_80110840(arg0);
    func_80112168(arg0, arg1);
    func_801107F0(arg0, sp38);
    sp34 = ml_vec3f_distance(sp38, arg1);
    ml_vec3f_assign_value(sp44, 0.0f, 200.0f, 0.0f);
    func_800F51F0(sp28, sp44, sp44);
    sp30 = ml_map_f(sp34, 700.0f, 1500.0f, 100.0f, 200.0f);
    temp = ml_absNormalizeAngle_f(func_800F5AE0(sp28));
    if (temp < 0.0f) {
        sp30 *= ml_map_f(temp, -30.0f, -60.0f, 1.0f, 0.0f);
    }
    ml_vec3f_set_length(sp44, sp30);
    ml_vec3f_add(arg1, sp44);
}

void func_80112354(PlayerState *arg0, f32 *arg1) {
    func_80112168(arg0, arg1);
    arg1[0] = arg0->unk30->unk28[0];
    arg1[2] = arg0->unk30->unk28[2];
}

void func_80112398(PlayerState *arg0) {
    arg0->unk30->unk0 = 0;
    func_801124D0(arg0, 1);
    ml_vec3f_clear(arg0->unk30->unk4);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEBA50/func_801123D4.s")
#else
// NONMATCHING: jump table label (.rodata vs jtbl_) only
void func_801123D4(PlayerState *arg0) {
    f32 sp2C[3];

    switch (arg0->unk30->unk0) {
        case 1:
        case 5:
            func_801121B8(arg0, sp2C);
            break;
        case 4:
            func_801121D8(arg0, sp2C);
            break;
        case 3:
            func_80112250(arg0, sp2C);
            break;
        case 2:
            func_80112204(arg0, sp2C);
            break;
        case 6:
            func_80112354(arg0, sp2C);
            break;
        default:
            break;
    }
    if (func_8010FFD0(func_80110898(arg0))) {
        ml_vec3f_copy(arg0->unk30->unk4, sp2C);
    } else {
        func_80111F70(arg0, sp2C, arg0->unk30->unk4, (s32)arg0->unk30->pad10, (s32)&arg0->unk30->pad10[4]);
    }
}
#endif

void func_801124D0(PlayerState *arg0, s32 arg1) {
    if (arg1 == 6) {
        func_801121B8(arg0, arg0->unk30->unk28);
    }
    arg0->unk30->unk0 = arg1;
}

s32 func_80112518(PlayerState *arg0) {
    return arg0->unk30->unk0;
}

void func_80112524(PlayerState *arg0, f32 arg1[3]) {
    ml_vec3f_copy(arg1, arg0->unk30->unk4);
}

f32 func_80112550(PlayerState* arg0, f32* arg1)
{
    return func_80112168(arg0,arg1);
}

void func_80112570(PlayerState *arg0, f32 *arg1, f32 arg2) {
    ml_vec3f_copy(arg0->unk30->unk18, arg1);
    arg0->unk30->unk24 = arg2;
}
