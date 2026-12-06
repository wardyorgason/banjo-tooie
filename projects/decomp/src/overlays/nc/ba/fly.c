#include "nc/ba/fly.h"

void func_80111590(PlayerState *self, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
void func_80111B8C(PlayerState *, f32, f32);
void func_80115858(PlayerState *, s32);
void func_80115870(PlayerState *, f32);
void ncbafly_entrypoint_4(PlayerState *self, f32 arg1, f32 arg2, f32 arg3);
void ncbafly_entrypoint_5();
s32 func_80110840(PlayerState *self);
void func_8011607C(PlayerState *, s32);
void func_801107F0(PlayerState *self, f32 *arg1);
void func_80115444(PlayerState *arg0, f32 *arg1, f32 *arg2);
f32 func_800F5AE0(s32);
f32 ml_absNormalizeAngle_f(f32);
void func_80115828(PlayerState *arg0, f32 arg1, f32 arg2);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void func_800F1A88(f32 *, f32 *);
f32 func_80115750(PlayerState *, f32);
f32 func_801112B0(PlayerState *self);
f32 ml_normalizeAngle_f(f32);
void func_800EEBF0(f32 *, f32 *, f32);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
s32 func_80111CC8(PlayerState *self, f32 *arg1);
void func_801138F4(PlayerState *);
void func_80112524(PlayerState *, f32[3]);
void func_80110A68(PlayerState *self, f32 *arg1, f32 *arg2);
void func_80110790(PlayerState *, f32 *);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);

s32 ncbafly_entrypoint_0() 
{
    return 0x4;
}

void ncbafly_entrypoint_1(PlayerState *self)
{
    func_80111590(self, 10.0f, 20.0f, 120.0f, 200.0f);
    ncbafly_entrypoint_4(self, 2.0f, 800.0f, 350.0f);
    ncbafly_entrypoint_5(self, 0);
    func_80111B8C(self, 4.0f, 8.0f);
    func_80115858(self, 0);
    func_80115870(self, 0.0f);
    func_801124D0(self, 1);
}

void ncbafly_entrypoint_2(s32 arg0) 
{
}

void func_808000A4_ncbafly(PlayerState* arg0, f32* arg1)
{
    func_80112550(arg0,arg1);
}

void ncbafly_entrypoint_3(PlayerState *self)
{
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp50;
    f32 sp44[3];
    f32 sp40;
    f32 sp34[3];
    s32 sp30;
    f32 angle;

    sp30 = func_80110840(self);
    func_8011607C(self, 1);
    func_801107F0(self, sp60);
    func_808000A4_ncbafly(self, sp6C);
    func_80115444(self, &sp50, &sp40);
    angle = ml_absNormalizeAngle_f(func_800F5AE0(sp30));
    if (angle < 0.0f) {
        angle = ml_map_f(angle, -30.0f, -60.0f, 0.0f, 84.0f);
        func_80115828(self, angle, angle);
    } else {
        func_80115828(self, angle, angle);
    }
    ml_getdiff_vec3f(sp34, sp60, sp6C);
    func_800F1A88(sp34, sp44);
    sp44[0] = func_80115750(self, sp44[0]);
    sp44[1] = ml_normalizeAngle_f(func_801112B0(self) + 180.0f);
    func_800EEBF0(sp34, sp44, sp50);
    ml_vec3f_sum(sp60, sp6C, sp34);
    if (func_80111CC8(self, sp60)) {
        func_801138F4(self);
    }
    func_80112524(self, sp6C);
    func_80110A68(self, sp54, sp6C);
    func_80110790(self, sp54);
}

void ncbafly_entrypoint_4(PlayerState *self, f32 arg1, f32 arg2, f32 arg3)
{
}

void ncbafly_entrypoint_5(arg0)
    s32 arg0;
{
}
