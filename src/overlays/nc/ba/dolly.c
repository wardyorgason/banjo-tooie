#include "common.h"
#include "ba/playerstate.h"
#include "core2/1EC8070.h"

s32 ncbadolly_entrypoint_0() 
{
    return 0x2C;
}

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18;
    f32 unk1C;
    u8 unk20;
    u8 unk21;
    u8 pad22[0x2];
    f32 unk24;
    f32 unk28;
} DollyData;

#define DOLLY(p) ((DollyData*)(p)->bee)

void func_801124D0(PlayerState*, s32);
s32 func_800A5800(s32);
void _cadbfunc_entrypoint_29(s32, s32*);
void _cadbfunc_entrypoint_4(f32*);
void _cadbfunc_entrypoint_0(DollyData*);
void _cadbfunc_entrypoint_6(f32*, f32*);
void _cadbfunc_entrypoint_8(f32*, f32*);
void func_80111B8C(PlayerState*, f32, f32);
void _cadbfunc_entrypoint_18(f32*);
void _cadbfunc_entrypoint_20(f32*);
void func_80112570(PlayerState*, f32*, f32);
void func_80112524(PlayerState*, f32*);
void func_801107F0(PlayerState*, f32*);
void func_80111AE0(PlayerState*, f32*);
void func_80110A68(PlayerState*, f32*, f32*);
void func_80110790(PlayerState*, f32*);
void func_8011329C(PlayerState*);

void ncbadolly_entrypoint_1(PlayerState* arg0) {
    DOLLY(arg0)->unk21 = 1;
    func_801124D0(arg0, 1);
}

void ncbadolly_entrypoint_2(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/dolly/ncbadolly_entrypoint_3.s")
#else
// NONMATCHING: running-minimum f32 kept in $f12 instead of $f2
void ncbadolly_entrypoint_3(PlayerState* arg0) {
    f32 sp64[3];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp30[4];
    f32 sp2C;
    f32 f2;

    if (DOLLY(arg0)->unk21) {
        return;
    }
    func_80112524(arg0, sp64);
    func_801107F0(arg0, sp58);
    ml_getdiff_vec3f(sp30, sp58, sp64);
    sp30[1] = 0.0f;
    f2 = ml_vec2f_magnitude(sp30);
    if (f2 < DOLLY(arg0)->unk1C) {
        f2 = DOLLY(arg0)->unk1C;
    }
    if (DOLLY(arg0)->unk18 < f2) {
        f2 = DOLLY(arg0)->unk18;
    }
    sp2C = f2;
    ml_getdiff_vec3f(sp40, (f32*)DOLLY(arg0), sp64);
    sp40[1] = 0.0f;
    f2 = ml_vec2f_magnitude(sp40);
    if (f2 < sp2C) {
        sp2C = f2;
    }
    func_800EFA98(sp30, sp40, sp2C);
    ml_vec3f_add(sp30, sp64);
    sp30[1] = DOLLY(arg0)->unk0[1];
    func_80111AE0(arg0, sp30);
    if (DOLLY(arg0)->unk20) {
        func_8011329C(arg0);
    }
    func_80112524(arg0, sp64);
    func_80110A68(arg0, sp4C, sp64);
    func_80110790(arg0, sp4C);
}
#endif

void ncbadolly_entrypoint_4(PlayerState* arg0, s32 arg1) {
    f32 sp2C;
    f32 sp28;
    s32 sp24;

    func_800A5800(arg1);
    _cadbfunc_entrypoint_29(1, &sp24);
    DOLLY(arg0)->unk20 = sp24;
    _cadbfunc_entrypoint_4(DOLLY(arg0)->unkC);
    _cadbfunc_entrypoint_0(DOLLY(arg0));
    _cadbfunc_entrypoint_6(&sp2C, &sp28);
    func_80111B8C(arg0, sp2C, sp28);
    _cadbfunc_entrypoint_8(&sp2C, &sp28);
    DOLLY(arg0)->unk24 = sp2C;
    DOLLY(arg0)->unk28 = sp28;
    _cadbfunc_entrypoint_18(&DOLLY(arg0)->unk1C);
    _cadbfunc_entrypoint_20(&DOLLY(arg0)->unk18);
    DOLLY(arg0)->unk21 = 0;
    func_80112570(arg0, DOLLY(arg0)->unkC, 150.0f);
}
