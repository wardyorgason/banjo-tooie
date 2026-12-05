#include "core2/1EDC070.h"
#include "core1/1E29B60.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1EDB4D0.h"
#include "core2/1E97EF0.h"

extern f32 D_80135AA0[3];

f32 func_80102A04(Actor *, f32, f32, s32);
void func_8010297C(Actor *, f32, f32, f32);
f32 func_800F2094(f32, f32);
void func_80102924(Actor *, f32);

void func_80102780(Actor *arg0, f32 *arg1) {
    arg1[0] = arg0->rotation[0];
    arg1[1] = arg0->rotation[1];
    arg1[2] = arg0->rotation[2];
}

void func_8010279C(Actor *arg0, f32 *arg1) {
    arg0->rotation[0] = ml_normalizeAngle_f(arg1[0]);
    arg0->rotation[1] = ml_normalizeAngle_f(arg1[1]);
    arg0->rotation[2] = ml_normalizeAngle_f(arg1[2]);
}

f32 *func_801027F4(Actor *arg0) {
    if (arg0->unk94_31) {
        func_80102780(arg0, D_80135AA0);
        D_80135AA0[0] = -D_80135AA0[0];
        return D_80135AA0;
    }
    return arg0->rotation;
}

s32 func_80102844(Actor *arg0, f32 arg1, s32 arg2, f32 *arg3) {
    func_80102924(arg0, func_80102D78(arg0, arg3));
    func_80102B2C(arg0, arg1);
    if (func_80102CF4(arg0, 10.0f)) {
        if (arg2 != -1) {
            func_80102424(arg0, arg2);
        }
        return 1;
    }
    return 0;
}

f32 func_801028C4(Actor *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4) {
    arg0->unk54 = func_80102D78(arg0, arg1);
    arg0->rotation[1] = func_800F1FF0(arg0->rotation[1], arg0->unk54, arg2, arg3, arg4);
    return func_800F2094(arg0->rotation[1], arg0->unk54);
}

void func_80102924(Actor *arg0, f32 arg1) {
    arg0->unk54 = ml_normalizeAngle_f(arg1);
}

void func_80102950(Actor *arg0, f32 arg1) {
    arg0->unk50 = ml_normalizeAngle_f(arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDC070/func_8010297C.s")
#else
// NONMATCHING: final add.s has its commutative operands swapped ($f8,$f0 vs $f0,$f8)
void func_8010297C(Actor *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 d;
    f32 a;

    d = (rand_f() - 0.5f) * (arg3 - arg2) * 2.0f;
    if (d >= 0.0f) {
        a = arg2;
    } else {
        a = -arg2;
    }
    func_80102924(arg0, arg1 + d + a);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDC070/func_80102A04.s")
#else
// NONMATCHING: clamp select uses plain bc1f instead of bc1fl (delay-slot moves), different fp registers
f32 func_80102A04(Actor *arg0, f32 arg1, f32 arg2, s32 arg3) {
    f32 a;
    f32 lim;
    f32 r;

    if (arg2 == arg1) {
        return arg1;
    }
    a = ml_absNormalizeAngle_f(arg2 - arg1);
    if (arg0->unk74_4) {
        if (a >= 50.0f || a < -50.0f) {
            return arg2;
        }
    }
    if (a > 0.0f) {
        lim = (f32)arg3;
        if (a < lim) {
            r = a;
        } else {
            r = lim;
        }
    } else {
        lim = (f32)-arg3;
        if (lim < a) {
            r = a;
        } else {
            r = lim;
        }
    }
    return ml_normalizeAngle_f(r + arg1);
}
#endif

void func_80102B2C(Actor *arg0, f32 arg1) {
    arg0->rotation[1] = func_80102A04(arg0, arg0->rotation[1], arg0->unk54, (s32)arg1);
}

void func_80102B6C(Actor *arg0, f32 arg1) {
    arg0->rotation[0] = func_80102A04(arg0, arg0->rotation[0], arg0->unk50, (s32)arg1);
}

void func_80102BAC(Actor *arg0, f32 arg1, f32 arg2, f32 arg3) {
    arg0->rotation[1] = func_800F1FF0(arg0->rotation[1], arg0->unk54, arg1, arg2, arg3);
}

void func_80102BF8(Actor *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 dt;

    dt = time_getDelta();
    arg0->rotation[1] = func_800F1FF0(arg0->rotation[1], arg0->unk54, arg1, dt * arg2, dt * arg3);
}

void func_80102C58(Actor *arg0, f32 arg1, f32 arg2, f32 arg3) {
    arg0->rotation[0] = func_800F1FF0(arg0->rotation[0], arg0->unk50, arg1, arg2, arg3);
}

void func_80102CA4(Actor *arg0) {
    func_800F20BC(arg0->rotation[0], arg0->unk50, 3.0f);
}

void func_80102CCC(Actor *arg0) {
    func_800F20BC(arg0->rotation[1], arg0->unk54, 3.0f);
}

s32 func_80102CF4(Actor* arg0, f32 arg1)
{
    return func_800F20BC(arg0->rotation[1], arg0->unk54, arg1);
}

void func_80102D20(Actor *arg0, f32 arg1, f32 arg2) {
    func_800F20BC(arg0->rotation[1], arg2, arg1);
}

void func_80102D4C(Actor *arg0, f32 arg1) {
    func_800F20BC(arg0->rotation[0], arg0->unk50, arg1);
}

f32 func_80102D78(Actor *arg0, f32 *arg1) {
    return func_800F1DF4(arg0->position, arg1);
}

s32 func_80102D98(Actor *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    if (func_8001210C(arg0->unk0->unk12_1 & arg1) == arg2) {
        if (rand_percentChance(arg3)) {
            func_8010297C(arg0, arg0->rotation[1], arg4, arg5);
            return 1;
        }
    }
    return 0;
}

s32 func_80102E08(Actor *arg0) {
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    s32 ret;
    f32 sp24[3];

    ret = 0;
    ml_vec3f_copy(sp4C, arg0->position);
    ml_vec3f_copy(sp40, arg0->position);
    sp4C[1] += 50.0f;
    sp40[1] -= 50.0f;
    if (func_800BEF00(sp4C, sp40, sp34, arg0->unk14)) {
        arg0->position[1] = sp40[1];
        if (func_800F1B78(sp24, sp34, arg0->rotation[1], 1.0f)) {
            arg0->rotation[0] = sp24[0];
            arg0->rotation[2] = sp24[2];
            ret = 1;
        }
    }
    return ret;
}
