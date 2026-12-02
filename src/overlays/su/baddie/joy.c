#include "common.h"

typedef struct {
    u8 pad0[0x48];
    f32 unk48;
    u8 pad4C[0x8];
    f32 unk54;
    u8 pad58[0xC];
    u32 unk64_31 : 1;
    u32 unk64_30 : 1;
    u32 unk64_29 : 1;
    u32 controller : 2;
    u32 unk64_0 : 27;
} JoyActor;

s32 func_80016A74(s32, s32);
void func_80015F28(s32, s32 *);
void func_80015E80(s32, s32 *);
void func_80016068(s32, f32 *);
s32 func_80016B30(s32, s32);
s32 func_80016B54(s32, s32);
void func_80018820(s32, f32, f32);
f32 func_800E3A80(void);
f32 ml_normalizeAngle_f(f32);
f32 func_80013B70(f32, f32, f32);
f32 ml_min_f(f32, f32);
f32 sqrtf(f32);

s32 subaddiejoy_entrypoint_0(JoyActor *arg0, s32 arg1) {
    s32 v;

    v = func_80016A74(arg0->controller, 0);
    if (v == -1) {
        v = arg1;
    } else {
        v = (s32)func_800E3A80() + v + 90;
    }
    return ml_normalizeAngle_f(v);
}

s32 subaddiejoy_entrypoint_1(JoyActor *arg0) {
    s32 buf[3];

    func_80015F28(arg0->controller, buf);
    return buf[0] == 1;
}

s32 subaddiejoy_entrypoint_2(JoyActor *arg0, s32 arg1, s32 arg2) {
    s32 v;

    v = func_80016A74(arg0->controller, arg2);
    if (v == -1) {
        v = arg1;
    } else {
        v = (s32)func_800E3A80() + v + 90;
    }
    return ml_normalizeAngle_f(v);
}

f32 subaddiejoy_entrypoint_3(JoyActor *arg0) {
    f32 stick[2];
    f32 dist;

    func_80016068(arg0->controller, stick);
    dist = sqrtf(stick[0] * stick[0] + stick[1] * stick[1]);
    if (dist != 0.0f) {
        arg0->unk54 = ml_normalizeAngle_f(func_80013B70(stick[1], stick[0], dist) + func_800E3A80() + 90.0f);
        dist = ml_min_f(1.0f, dist);
    }
    return dist;
}

s32 subaddiejoy_entrypoint_4(JoyActor *arg0) {
    s32 bufA[3];
    s32 bufB[6];

    func_80015F28(arg0->controller, bufA);
    if (bufA[0]) {
        return 1;
    }
    func_80015E80(arg0->controller, bufB);
    if (bufB[0] || bufB[1]) {
        return 1;
    }
    return 0;
}

s32 subaddiejoy_entrypoint_5(JoyActor *arg0) {
    s32 bufA[3];
    s32 bufB[6];

    func_80015F28(arg0->controller, bufA);
    if (bufA[0] == 1) {
        return 1;
    }
    func_80015E80(arg0->controller, bufB);
    if (bufB[0] == 1 || bufB[1] == 1) {
        return 1;
    }
    return 0;
}

s32 subaddiejoy_entrypoint_6(JoyActor *arg0, s32 arg1) {
    return func_80016B30(arg0->controller, arg1);
}

s32 subaddiejoy_entrypoint_7(JoyActor *arg0, s32 arg1) {
    return func_80016B54(arg0->controller, arg1);
}

void subaddiejoy_entrypoint_8(JoyActor *arg0, f32 *arg1) {
    func_80016068(arg0->controller, arg1);
}

f32 subaddiejoy_entrypoint_9(JoyActor *arg0, f32 *arg1, s32 arg2) {
    f32 stick[2];
    f32 dist;
    f32 angle;

    func_80016068(arg0->controller, stick);
    dist = sqrtf(stick[0] * stick[0] + stick[1] * stick[1]);
    if (dist != 0.0f) {
        angle = ml_normalizeAngle_f(func_80013B70(stick[1], stick[0], dist) + func_800E3A80() + 90.0f);
        dist = ml_min_f(1.0f, dist);
        if (arg2 & 1) {
            *arg1 = angle;
        }
    } else if (arg2 & 2) {
        *arg1 = arg0->unk48;
    }
    return dist;
}

void subaddiejoy_entrypoint_10(JoyActor *arg0, f32 arg1, f32 arg2) {
    if (arg0->unk64_29) {
        func_80018820(arg0->controller, arg1, arg2);
    }
}