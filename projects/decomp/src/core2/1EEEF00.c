#include "core2/1EEEF00.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    s32 unkC;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 pad13;
    f32 unk14;
    f32 unk18;
    u8 unk1C;
    u8 unk1D;
    u8 pad1E[2];
    f32 unk20;
    f32 unk24[3];
    f32 unk30;
} Local1EEEF00_3C;

s32 func_80110840(PlayerState *);
void func_801107B0(PlayerState *, f32 *);
void func_800F5680(s32, f32 *);

void func_801107F0(PlayerState *, f32 *);
s32 func_800F1884(f32 *, f32 *);
void func_801160DC(PlayerState *, s32);

typedef struct {
    u8 pad0[0x3C];
    Local1EEEF00_3C *unk3C;
} Local1EEEF00_PS;

#define LOCAL_3C(ps) (((Local1EEEF00_PS *)(ps))->unk3C)

s32 func_80115610() 
{
    return 0x38;
}

void func_80115618(PlayerState *arg0, f32 arg1, f32 arg2) {
    f32 sp54[3];
    f32 sp48[3];
    f32 angle;
    s32 pad40;
    s32 ch;
    s32 pad38;
    f32 sp2C[3];

    ch = func_80110840(arg0);
    if (!character_isStable(ch)) {
        return;
    }
    func_800F5680(ch, sp54);
    if (!(0.6f < sp54[1])) {
        return;
    }
    func_801107B0(arg0, sp48);
    func_801107F0(arg0, sp2C);
    ml_vec3f_subtract(sp48, sp2C);
    ml_vec3f_normalizeMagnitude(sp48);
    angle = func_80013A7C(ml_vec3f_dot_product(sp48, sp54));
    angle = func_800F1DCC(90.0f, angle);
    angle = ml_absNormalizeAngle_f(arg1 + angle + arg2);
    if (LOCAL_3C(arg0)->unk11) {
        if (LOCAL_3C(arg0)->unk0 < angle) {
            LOCAL_3C(arg0)->unk0 = angle;
        }
    } else {
        LOCAL_3C(arg0)->unk0 = angle;
        LOCAL_3C(arg0)->unk11 = TRUE;
    }
    if (LOCAL_3C(arg0)->unk12 && LOCAL_3C(arg0)->unk4 < LOCAL_3C(arg0)->unk0) {
        LOCAL_3C(arg0)->unk4 = LOCAL_3C(arg0)->unk0;
    }
}

f32 func_80115750(PlayerState *arg0, f32 arg1) {
    s32 pad[2];
    f32 min;
    f32 max;

    if (LOCAL_3C(arg0)->unk10 && !LOCAL_3C(arg0)->unk1C) {
        func_80115618(arg0, arg1, LOCAL_3C(arg0)->unk8);
    }
    min = LOCAL_3C(arg0)->unk0;
    max = LOCAL_3C(arg0)->unk4;
    if (LOCAL_3C(arg0)->unk11 && func_800F1DCC(arg1, min) < 0.0f) {
        arg1 = min;
    }
    if (LOCAL_3C(arg0)->unk12 && func_800F1DCC(max, arg1) < 0.0f) {
        arg1 = max;
    }
    return arg1;
}

void func_80115828(PlayerState *arg0, f32 arg1, f32 arg2) {
    LOCAL_3C(arg0)->unk0 = arg1;
    LOCAL_3C(arg0)->unk4 = arg2;
    LOCAL_3C(arg0)->unk11 = TRUE;
    LOCAL_3C(arg0)->unk12 = TRUE;
}

void func_80115858(PlayerState *arg0, s32 arg1) {
    LOCAL_3C(arg0)->unkC = arg1;
}

void func_80115864(PlayerState *arg0, s32 arg1) {
    LOCAL_3C(arg0)->unk1C = arg1;
}

void func_80115870(PlayerState *arg0, f32 arg1) {
    if (arg1 == 0.0f) {
        LOCAL_3C(arg0)->unk10 = FALSE;
    } else {
        LOCAL_3C(arg0)->unk10 = TRUE;
    }
    LOCAL_3C(arg0)->unk8 = arg1;
}

void func_801158B0(PlayerState *arg0, f32 arg1, f32 arg2) {
    LOCAL_3C(arg0)->unk14 = arg1;
    LOCAL_3C(arg0)->unk18 = arg2;
}

void func_801158CC(PlayerState* arg0, f32* arg1)
{
    func_80112550(arg0, arg1);
}

void func_801158EC(f32 arg0, f32* arg1, f32* arg2, f32 arg3, f32 arg4, f32 arg5) {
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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEEF00/func_80115A9C.s")
#else
// NONMATCHING: registers (arg0 in s1 not s0), frame 104 vs 96, add.s operand order
void func_80115A9C(PlayerState *arg0) {
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 sp3C;
    s32 cond;

    LOCAL_3C(arg0)->unk12 = FALSE;
    LOCAL_3C(arg0)->unk11 = LOCAL_3C(arg0)->unk12;
    if (LOCAL_3C(arg0)->unkC == 1) {
        func_80115828(arg0, LOCAL_3C(arg0)->unk14, LOCAL_3C(arg0)->unk18);
    } else if (LOCAL_3C(arg0)->unkC == 2) {
        func_80115828(arg0, -80.0f, 80.0f);
    }
    if (!LOCAL_3C(arg0)->unk1D) {
        return;
    }
    LOCAL_3C(arg0)->unk24[2] = LOCAL_3C(arg0)->unk24[2] + time_getDelta();
    func_801158CC(arg0, sp5C);
    func_801107F0(arg0, sp44);
    ml_getdiff_vec3f(sp50, sp44, sp5C);
    func_800F1A88(sp50, &sp3C);
    if (LOCAL_3C(arg0)->unk30 < LOCAL_3C(arg0)->unk24[2]) {
        sp3C = LOCAL_3C(arg0)->unk20;
    }
    cond = FALSE;
    if (mlAbsF(LOCAL_3C(arg0)->unk20 - sp3C) < 1.0f) {
        cond = TRUE;
    }
    func_80115828(arg0, LOCAL_3C(arg0)->unk24[0], LOCAL_3C(arg0)->unk20);
    func_801158EC(LOCAL_3C(arg0)->unk20, &LOCAL_3C(arg0)->unk24[0],
        &LOCAL_3C(arg0)->unk24[1], 800.0f, 160.0f, 100.0f);
    func_801160DC(arg0, 0);
    if (cond) {
        LOCAL_3C(arg0)->unk1D = FALSE;
    }
}
#endif

void func_80115C40(PlayerState *arg0, f32 arg1) {
    Local1EEEF00_3C *p = LOCAL_3C(arg0);

    if (p->unk11 && arg1 < p->unk0) {
        return;
    }
    if (p->unk12 && p->unk4 < arg1) {
        arg1 = p->unk4;
    }
    p->unk0 = arg1;
    LOCAL_3C(arg0)->unk11 = TRUE;
}

void func_80115CA4(PlayerState *arg0, f32 arg1) {
    Local1EEEF00_3C *p = LOCAL_3C(arg0);

    if (p->unk12 && p->unk4 < arg1) {
        return;
    }
    if (p->unk11 && arg1 < p->unk0) {
        arg1 = p->unk0;
    }
    p->unk4 = arg1;
    LOCAL_3C(arg0)->unk12 = TRUE;
}

void func_80115D08(PlayerState *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 base;
    f32 min;
    f32 max;

    base = func_80013B7C(arg3, arg2);
    if (0.0f <= arg4) {
        min = base;
        max = base + arg4;
    } else {
        min = base + arg4;
        max = base - arg4;
    }
    func_801158B0(arg0, ml_normalizeAngle_f(min), ml_normalizeAngle_f(max));
}

void func_80115D88(PlayerState *arg0) {
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    func_801107F0(arg0, sp34);
    func_801158CC(arg0, sp1C);
    ml_getdiff_vec3f(sp28, sp34, sp1C);
    func_800F1884(sp28, LOCAL_3C(arg0)->unk24);
    LOCAL_3C(arg0)->unk24[1] = 0.0f;
}

void func_80115DEC(PlayerState *arg0, f32 arg1, f32 arg2) {
    if (!LOCAL_3C(arg0)->unk1D) {
        func_80115D88(arg0);
    }
    LOCAL_3C(arg0)->unk20 = arg1;
    LOCAL_3C(arg0)->unk24[2] = 0.0f;
    LOCAL_3C(arg0)->unk30 = (mlAbsF(func_800F1DCC(LOCAL_3C(arg0)->unk20, LOCAL_3C(arg0)->unk24[0])) * 1.2f) / arg2;
    LOCAL_3C(arg0)->unk1D = TRUE;
}

f32 func_80115E88(PlayerState *arg0) {
    return LOCAL_3C(arg0)->unk18;
}
