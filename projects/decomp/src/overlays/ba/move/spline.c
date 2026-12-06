#include "common.h"
#include "ba/playerstate.h"
#include "core2/1E75920.h"
#include "core2/1EAF950.h"
#include "core2/1EC8070.h"
#include "ba/stick.h"
#include "ba/physics.h"

typedef struct {
    u8 pad0[4];
    f32 unk4[3];
    f32 unk10[3];
    f32 unk1C[3];
    f32 unk28[3];
    u8 pad34[0x3C - 0x34];
    f32 unk3C;
    f32 unk40;
    u8 pad44[0x90 - 0x44];
    u8 unk90;
    u8 unk91;
    u8 unk92;
    u8 pad93;
    s16 unk94;
    u8 pad96[0x98 - 0x96];
    f32 unk98;
    u8 pad9C[0xA8 - 0x9C];
    f32 unkA8;
} BaSpline;

void func_808000F4_bamovespline(PlayerState *, s32);
void func_80800374_bamovespline(PlayerState *);
void func_8080057C_bamovespline(PlayerState *);
void func_800C810C(void *, f32, f32 *, f32 *);
f32 func_800C82CC(void *, f32 *);
f32 func_800D8840(s32);
f32 func_800C7FD4(void *, f32, f32);
void func_80800000_bamovespline(PlayerState *);

void func_80800000_bamovespline(PlayerState *self) {
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];

    ml_vec3f_getVecFromYaw(((BaSpline *)self->unkC8)->unk1C, ((BaSpline *)self->unkC8)->unk40, ((BaSpline *)self->unkC8)->unk3C);
    sp34[0] = ((BaSpline *)self->unkC8)->unk10[0];
    sp34[1] = 0.0f;
    sp34[2] = ((BaSpline *)self->unkC8)->unk10[2];
    ml_vec3f_copy(sp28, ((BaSpline *)self->unkC8)->unk1C);
    sp28[1] = 0.0f;
    ml_getScaledVec3f(sp4C, sp28, func_800D8840(2));
    ml_getScaledVec3f(sp40, sp34, func_800D8840(2));
    ml_vec3f_subtract(sp4C, sp40);
    ml_vec3f_apply_scale(sp4C, time_getDelta() * 30.0f);
    ml_vec3f_add(((BaSpline *)self->unkC8)->unk10, sp4C);
    func_800F2168(((BaSpline *)self->unkC8)->unk10, 0.0001f);
}

void func_808000F4_bamovespline(PlayerState *self, s32 arg1) {
    switch (arg1) {
    case 1:
        ((BaSpline *)self->unkC8)->unk91 = 0;
        ((BaSpline *)self->unkC8)->unk92 = 0;
        ((BaSpline *)self->unkC8)->unkA8 = 0.0f;
        break;
    case 2:
        break;
    case 3:
        player_getCoords(self, (f32 *)((u8 *)self->unkC8 + 0x9C));
        break;
    case 4:
        break;
    }
    ((BaSpline *)self->unkC8)->unk90 = arg1;
}

void bamovespline_entrypoint_0(PlayerState *self, f32 arg1[3]) {
    f32 sp20[4];

    if (((BaSpline *)self->unkC8)->unk90 == 4) {
        func_800C810C(func_800D7520(((BaSpline *)self->unkC8)->unk94), ((BaSpline *)self->unkC8)->unk98, arg1, sp20);
    } else {
        ml_vec3f_assign_value(arg1, 0.0f, 1.0f, 0.0f);
    }
}

s32 bamovespline_entrypoint_1(PlayerState *self, f32 arg1) {
    void *p;
    f32 sp28[3];
    f32 sp1C[3];

    if (((BaSpline *)self->unkC8)->unk90 != 4) {
        return 0;
    }
    if (((BaSpline *)self->unkC8)->unkA8 >= 0.0f) {
        return 0;
    }
    p = func_800D7520(((BaSpline *)self->unkC8)->unk94);
    func_800C7A68(p, ((BaSpline *)self->unkC8)->unk98, (s32)sp28);
    func_800C7A68(p, 0.0f, (s32)sp1C);
    return ml_vec3f_distance_sq(sp28, sp1C) < arg1 * arg1;
}

s32 bamovespline_entrypoint_2(PlayerState *self) {
    return ((BaSpline *)self->unkC8)->unk91;
}

s32 bamovespline_entrypoint_3(PlayerState *self) {
    return ((BaSpline *)self->unkC8)->unk92;
}

s32 bamovespline_entrypoint_4(PlayerState *self) {
    return ((BaSpline *)self->unkC8)->unk90 == 4;
}

void bamovespline_entrypoint_5(s32 arg0) 
{
}

void bamovespline_entrypoint_6(PlayerState *self) {
    ((BaSpline *)self->unkC8)->unk90 = 0;
    func_808000F4_bamovespline(self, 1);
}

void bamovespline_entrypoint_7(PlayerState *self, s32 arg1) {
    ((BaSpline *)self->unkC8)->unk94 = arg1;
}

void bamovespline_entrypoint_8(s32 arg0)
{
    func_808000F4_bamovespline(arg0,0x2);
}

void bamovespline_entrypoint_9(PlayerState *self, f32 arg1) {
    ((BaSpline *)self->unkC8)->unk98 = arg1;
    func_808000F4_bamovespline(self, 4);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/move/spline/func_80800374_bamovespline.s")
#else
// NONMATCHING: stack slot offsets / frame size (0x58 vs 0x60), register choice and scheduling only
void func_80800374_bamovespline(PlayerState *self) {
    f32 step;
    f32 sp4C;
    f32 sp48;
    f32 sp3C[3];
    f32 sp30[3];
    void *p;
    f32 dist;
    s32 flag;

    p = func_800D7520(((BaSpline *)self->unkC8)->unk94);
    ml_vec3f_copy(sp30, (f32 *)((u8 *)self->unkC8 + 0x9C));
    func_800C7A68(p, ((BaSpline *)self->unkC8)->unk98, (s32)sp3C);
    sp4C = func_800F1DF4(sp30, sp3C);
    if (bastick_distance(self) != 0.0f) {
        if (mlAbsF(func_800F1DCC(sp4C, bastick_getAngleRelativeToBanjo(self))) < 90.0f) {
            baphysics_set_target_yaw(self, sp4C);
        } else {
            baphysics_set_target_yaw(self, ml_normalizeAngle_f(sp4C + 180.0f));
        }
    }
    func_80800000_bamovespline(self);
    sp48 = func_800F1DCC(sp4C, ((BaSpline *)self->unkC8)->unk40);
    flag = 0;
    if (mlAbsF(sp48) > 40.0f) {
        flag = 1;
    }
    ((BaSpline *)self->unkC8)->unk92 = flag;
    dist = ml_vec2f_magnitude(((BaSpline *)self->unkC8)->unk10);
    step = time_getDelta() * dist;
    ((BaSpline *)self->unkC8)->unkA8 = step;
    ml_getdiff_vec3f(((BaSpline *)self->unkC8)->unk28, sp3C, sp30);
    ml_vec3f_set_length(((BaSpline *)self->unkC8)->unk28, step);
    if (mlAbsF(sp48) > 90.0f) {
        ml_vec3f_apply_scale(((BaSpline *)self->unkC8)->unk28, -1.0f);
    }
    ml_vec3f_add(((BaSpline *)self->unkC8)->unk4, ((BaSpline *)self->unkC8)->unk28);
    dist = ml_vec3f_distance(sp3C, sp30);
    if (dist < ml_vec3f_distance(((BaSpline *)self->unkC8)->unk4, sp30)) {
        func_808000F4_bamovespline(self, 4);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/move/spline/func_8080057C_bamovespline.s")
#else
// NONMATCHING: 0.0f constant CSE'd into one register instead of three ($f8/$f18/$f4); register numbers only
void func_8080057C_bamovespline(PlayerState *self) {
    f32 f;
    f32 sp30[3];
    void *p;
    s32 r;

    if (bastick_distance(self) != 0.0f) {
        baphysics_set_target_yaw(self, bastick_getAngle(self));
    }
    func_80800000_bamovespline(self);
    p = func_800D7520(((BaSpline *)self->unkC8)->unk94);
    func_800C7A68(p, ((BaSpline *)self->unkC8)->unk98, (s32)sp30);
    f = ml_vec2f_magnitude(((BaSpline *)self->unkC8)->unk10);
    if (180.0f < func_8009BB18(self)) {
        f = -f;
    }
    ((BaSpline *)self->unkC8)->unk98 = func_800C7FD4(p, ((BaSpline *)self->unkC8)->unk98, f);
    ((BaSpline *)self->unkC8)->unkA8 = f;
    r = 0.0f < f;
    if (r) {
        r = ((BaSpline *)self->unkC8)->unk98 == 1.0f;
    }
    ((BaSpline *)self->unkC8)->unk91 = r;
    r = f < 0.0f;
    if (r) {
        r = ((BaSpline *)self->unkC8)->unk98 == 0.0f;
    }
    ((BaSpline *)self->unkC8)->unk92 = r;
    func_800C7A68(p, ((BaSpline *)self->unkC8)->unk98, (s32)((BaSpline *)self->unkC8)->unk4);
    ml_getdiff_vec3f(((BaSpline *)self->unkC8)->unk28, ((BaSpline *)self->unkC8)->unk4, sp30);
}
#endif

void bamovespline_entrypoint_10(PlayerState *self) {
    f32 sp2C[3];
    s32 state;

    state = ((BaSpline *)self->unkC8)->unk90;
    switch (state) {
    case 2:
        player_getCoords(self, sp2C);
        ((BaSpline *)self->unkC8)->unk98 = func_800C82CC(func_800D7520(((BaSpline *)self->unkC8)->unk94), sp2C);
        func_808000F4_bamovespline(self, 3);
        break;
    case 3:
        func_80800374_bamovespline(self);
        break;
    case 4:
        func_8080057C_bamovespline(self);
        break;
    }
}
