#include "common.h"
#include "core2/1ECE0B0.h"
#include "ba/physics.h"
#include "core2/1E76880.h"
#include "core2/1EC8070.h"
#include "core1/1E2B200.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} BaUnknown4C_1EEBEA0;

typedef struct {
    u8 pad0[0x4C];
    BaUnknown4C_1EEBEA0 *unk4C;
} PlayerState_1EEBEA0;

s32 func_80110840(PlayerState_1EEBEA0 *);
f32 func_800F5CC0(s32);
f32 func_800F5CEC(s32);
s32 func_801125F4(s32);

s32 func_801125B0() 
{
    return 0x10;
}

void func_801125B8(PlayerState_1EEBEA0 *arg0) {
    arg0->unk4C->unk0 = 0.0f;
    arg0->unk4C->unk4 = 0.0f;
    arg0->unk4C->unk8 = 0.0f;
}

void func_801125D8(PlayerState_1EEBEA0 *arg0, f32 arg1) {
    arg0->unk4C->unk8 = arg1;
}

f32 func_801125E8(PlayerState_1EEBEA0 *arg0) {
    return arg0->unk4C->unkC;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEBEA0/func_801125F4.s")
#else
// NONMATCHING: same 3 calls in the same order, same xori 1/2 and sltiu tests; only register allocation (v0/v1 vs v1/a0) and stack-frame teardown scheduling differ
s32 func_801125F4(s32 arg0) {
    PlayerState *state;
    s32 a;
    s32 b;

    state = character_getPlayerState(arg0);
    a = func_8009D2E4(state);
    b = func_8009BAF4(state);
    return (a == 1) && (b == 2);
}
#endif


void func_80112648(PlayerState_1EEBEA0 *arg0) {
    s32 id;
    f32 sp30[3];

    id = func_80110840(arg0);
    arg0->unk4C->unk0 = ml_absNormalizeAngle_f(func_800F5CC0(id) + 90.0f);
    if (90.0f < arg0->unk4C->unk0) {
        arg0->unk4C->unk0 = 180.0f - arg0->unk4C->unk0;
    } else if (arg0->unk4C->unk0 < -90.0f) {
        arg0->unk4C->unk0 = -180.0f - arg0->unk4C->unk0;
    }
    arg0->unk4C->unk4 = func_800F5CEC(id);
    func_800F5D70(id, sp30);
    if ((ml_vec2f_magnitude(sp30) < 0.01f) || func_800F5B0C(id) || !func_801125F4(id)) {
        arg0->unk4C->unk4 = 0.0f;
    }
    arg0->unk4C->unkC = -arg0->unk4C->unk0 * arg0->unk4C->unk4 * arg0->unk4C->unk8;
}

f32 func_80112788(PlayerState_1EEBEA0 *arg0) {
    return arg0->unk4C->unk8;
}
