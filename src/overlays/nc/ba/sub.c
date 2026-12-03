#include "common.h"
#include "player.h"

void func_801124D0(PlayerState* arg0, s32 arg1);
void func_80115858(PlayerState* arg0, s32 arg1);
void func_80115870(PlayerState* arg0, f32 arg1);
s32 func_80110840(PlayerState* arg0);
f32 func_800F5E7C(s32 arg0);
f32 func_800F5F7C(s32 arg0);
void func_80112524(PlayerState* arg0, f32* arg1);
void func_801107F0(PlayerState* arg0, f32* arg1);
void ml_getdiff_vec3f(f32* arg0, f32* arg1, f32* arg2);
f32 ml_vec3f_magnitude(f32* arg0);
void func_800F1A88(f32* arg0, f32* arg1);
void func_80113978(PlayerState* arg0, s32 arg1, s32 arg2);
f32 func_80115358(PlayerState* arg0, f32 arg1);
PlayerState* character_getPlayerState(s32 arg0);
void func_80110818(s32 arg0, f32* arg1);
f32 _bamovethrust_entrypoint_6(PlayerState* arg0);
f32 func_8009BFCC(PlayerState* arg0);
f32 func_800F1DCC(f32 arg0, f32 arg1);
f32 yaw_get(PlayerState* arg0);
f32 ml_absNormalizeAngle_f(f32 arg0);
f32 func_80115750(PlayerState* arg0, f32 arg1);
f32 func_80112C3C(PlayerState* arg0, f32 arg1);
void func_800EEBF0(f32* arg0, f32* arg1, f32 arg2);
void ml_vec3f_sum(f32* arg0, f32* arg1, f32* arg2);
s32 func_80111CC8(PlayerState* arg0, f32* arg1);
s32 func_801138A0(PlayerState* arg0);
s32 func_80115580(PlayerState* arg0, f32* arg1);
void func_801138F4(PlayerState* arg0);
void func_80110A68(PlayerState* arg0, f32* arg1, f32* arg2);
void func_80110790(PlayerState* arg0, f32* arg1);

void ncbasub_entrypoint_0(s32 arg0) 
{
}
void ncbasub_entrypoint_1(PlayerState* arg0)
{
    func_801124D0(arg0, 1);
    func_80115858(arg0, 2);
    func_80115870(arg0, 0.0f);
}

void ncbasub_entrypoint_2(PlayerState* arg0)
{
    f32 sp8C[3];
    f32 sp80[3];
    f32 sp74[3];
    f32 sp68[3];
    f32 sp5C[3];
    s32 cam;
    s32 e;
    s32 player;
    f32 sp44[3];
    f32 tmp2;
    f32 tmp1;
    f32 speed;
    f32 sp2C[3];

    cam = func_80110840(arg0);
    sp2C[0] = func_800F5E7C(cam);
    e = (sp2C[0] - func_800F5F7C(cam)) < 200.0f;
    func_80112524(arg0, sp8C);
    func_801107F0(arg0, sp74);
    ml_getdiff_vec3f(sp80, sp74, sp8C);
    sp5C[2] = ml_vec3f_magnitude(sp80);
    func_800F1A88(sp80, sp5C);
    func_80113978(arg0, 1, 1);
    sp5C[2] = func_80115358(arg0, sp5C[2]);
    player = character_getPlayerState(func_80110840(arg0));
    func_80110818(arg0, sp44);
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
    sp5C[0] = sp5C[0] - (((speed / 90.0f) * 0.3f) * tmp2);
    if (!e) {
        sp5C[1] = sp5C[1] - (((speed / 90.0f) * 0.3f) * tmp1);
    }
    sp5C[0] = func_80115750(arg0, sp5C[0]);
    sp5C[1] = func_80112C3C(arg0, sp5C[1]);
    func_800EEBF0(sp80, sp5C, sp5C[2]);
    ml_vec3f_sum(sp74, sp8C, sp80);
    if (func_80111CC8(arg0, sp74) && (func_801138A0(arg0) || func_80115580(arg0, sp8C))) {
        func_801138F4(arg0);
    }
    func_80110A68(arg0, sp68, sp8C);
    func_80110790(arg0, sp68);
    func_80115858(arg0, e ? 1 : 2);
}