#include "common.h"
#include "player.h"

void func_801120CC(PlayerState* arg0, f32 arg1, f32 arg2, f32 arg3);
void func_80111B8C(PlayerState* arg0, f32 arg1, f32 arg2);
void func_801124D0(PlayerState* arg0, s32 arg1);
void func_80115858(PlayerState* arg0, s32 arg1);
void func_80115870(PlayerState* arg0, f32 arg1);
void func_80112524(PlayerState* arg0, f32* arg1);
void func_801107F0(PlayerState* arg0, f32* arg1);
void ml_getdiff_vec3f(f32* arg0, f32* arg1, f32* arg2);
f32 ml_vec3f_magnitude(f32* arg0);
void func_800F1A88(f32* arg0, f32* arg1);
void func_80113978(PlayerState* arg0, s32 arg1, s32 arg2);
f32 func_80115358(PlayerState* arg0, f32 arg1);
s32 func_80110840(PlayerState* arg0);
PlayerState* character_getPlayerState(s32 arg0);
void func_80110818(s32 arg0, Vec3f* arg1);
f32 _bamovethrust_entrypoint_6(PlayerState* arg0);
f32 func_8009BFCC(PlayerState* arg0);
f32 func_800F1DCC(f32 arg0, f32 arg1);
f32 yaw_get(PlayerState* arg0);
f32 ml_absNormalizeAngle_f(f32 arg0);
f32 func_80115750(PlayerState* arg0, f32 arg1);
f32 func_80112C3C(PlayerState* arg0, f32 arg1);
void func_800EEBF0(f32* arg0, f32* arg1, f32 arg2);
void ml_vec3f_sum(f32* arg0, f32* arg1, f32* arg2);
s32 func_80111FD4(PlayerState* arg0, f32* arg1);
s32 func_801138F4(PlayerState* arg0);
void func_80110A68(PlayerState* arg0, f32* arg1, f32* arg2);
void func_80110790(PlayerState* arg0, f32* arg1);

void ncbakaztorp_entrypoint_0(s32 arg0) 
{
}

void ncbakaztorp_entrypoint_1(PlayerState* arg0)
{
    func_801120CC(arg0, 2000.0f, 4000.0f, -4000.0f);
    func_80111B8C(arg0, 4.0f, 8.0f);
    func_801124D0(arg0, 1);
    func_80115858(arg0, 2);
    func_80115870(arg0, 0.0f);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/kaztorp/ncbakaztorp_entrypoint_2.s")
#else
// NONMATCHING: frame 136 vs 144 (all stack offsets 8 low); sequence otherwise identical
void ncbakaztorp_entrypoint_2(PlayerState *self)
{
    f32 sp84[3];
    f32 sp78[3];
    f32 sp6C[3];
    f32 sp60[3];
    f32 ang[3];
    s32 player;
    f32 sp44[3];
    f32 tmp2;
    f32 tmp1;
    f32 speed;

    func_80112524(self, sp84);
    func_801107F0(self, sp6C);
    ml_getdiff_vec3f(sp78, sp6C, sp84);
    ang[2] = ml_vec3f_magnitude(sp78);
    func_800F1A88(sp78, ang);
    func_80113978(self, 1, 1);
    ang[2] = func_80115358(self, ang[2]);
    player = character_getPlayerState(func_80110840(self));
    func_80110818(self, sp44);
    speed = _bamovethrust_entrypoint_6(player);
    tmp2 = func_800F1DCC(180.0f, func_8009BFCC(player));
    tmp1 = ml_absNormalizeAngle_f(sp44[1] - yaw_get(player) - 180.0f);
    if (90.0f < tmp1) {
        tmp1 = 180.0f - tmp1;
    } else if (tmp1 < -90.0f) {
        tmp1 = -180.0f - tmp1;
    }
    tmp2 = ml_absNormalizeAngle_f(sp44[0] - tmp2);
    if (90.0f < tmp2) {
        tmp2 = 180.0f - tmp2;
    } else if (tmp2 < -90.0f) {
        tmp2 = -180.0f - tmp2;
    }
    ang[0] = ang[0] - (((speed / 225.0f) * 0.4f) * tmp2);
    ang[1] = ang[1] - (((speed / 225.0f) * 0.4f) * tmp1);
    ang[0] = func_80115750(self, ang[0]);
    ang[1] = func_80112C3C(self, ang[1]);
    func_800EEBF0(sp78, ang, ang[2]);
    ml_vec3f_sum(sp6C, sp84, sp78);
    if (func_80111FD4(self, sp6C)) {
        func_801138F4(self);
    }
    func_80110A68(self, sp60, sp84);
    func_80110790(self, sp60);
}
#endif
