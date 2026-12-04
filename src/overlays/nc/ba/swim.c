#include "common.h"
#include "ba/playerstate.h"

void func_801124D0(PlayerState *, s32);
void func_80115858(PlayerState *, s32);
void func_80115870(PlayerState *, f32);
void func_80112524(PlayerState *, f32 *);
void func_801107F0(PlayerState *, f32 *);
void func_80110818(PlayerState *, f32 *);
s32 func_80110840(PlayerState *);
PlayerState *character_getPlayerState(s32);
f32 _ncbawaypoint_entrypoint_3(PlayerState *, f32 *, f32 *);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
f32 ml_vec3f_magnitude(f32 *);
void func_800F1A88(f32 *, f32 *);
f32 func_80113978(PlayerState *, s32, s32);
f32 func_80115358(PlayerState *, f32);
f32 func_80115750(PlayerState *, f32);
f32 func_80112C3C(PlayerState *, f32);
f32 _baswim_entrypoint_14(PlayerState *);
f32 func_8009BFCC(PlayerState *);
f32 func_800F1DCC(f32, f32);
f32 yaw_get(PlayerState *);
f32 ml_absNormalizeAngle_f(f32);
void func_800EEBF0(f32 *, f32 *, f32);
void ml_vec3f_sum(f32 *, f32 *, f32 *);
s32 func_80111CC8(PlayerState *, f32 *);
s32 func_801138A0(PlayerState *);
s32 func_80115580(PlayerState *, f32 *);
f32 func_801155E8(PlayerState *);
s32 func_801138F4(PlayerState *);
void func_80110F44(PlayerState *);
void func_80110A68(PlayerState *, f32 *, f32 *);
void func_80110790(PlayerState *, f32 *);

s32 ncbaswim_entrypoint_0() 
{
    return 0x4;
}

void ncbaswim_entrypoint_1(s32 arg0) 
{
}
void ncbaswim_entrypoint_2(PlayerState *arg0)
{
    func_801124D0(arg0, 1);
    func_80115858(arg0, 2);
    func_80115870(arg0, 0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/swim/ncbaswim_entrypoint_3.s")
#else
// NONMATCHING: register allocation, instruction scheduling and the float
// constant's section (.rodata vs the R_80800360_ncbaswim label) still differ.
void ncbaswim_entrypoint_3(PlayerState *arg0)
{
    f32 sp8C[3];
    f32 sp80[3];
    f32 sp74[3];
    f32 sp68[3];
    f32 sp64;
    f32 sp60;
    f32 sp54[3];
    PlayerState *sp50;
    f32 sp44[3];
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 ang;
    f32 ratio;

    func_80112524(arg0, sp8C);
    func_801107F0(arg0, sp74);
    if (arg0->dust->unk0 != 0) {
        sp60 = _ncbawaypoint_entrypoint_3(arg0, sp8C, sp74);
    } else {
        sp60 = 0.0f;
    }
    ml_getdiff_vec3f(sp80, sp74, sp8C);
    sp54[2] = ml_vec3f_magnitude(sp80) + sp60;
    func_800F1A88(sp80, sp54);
    sp54[0] += func_80113978(arg0, 1, 1);
    sp64 = func_80115358(arg0, sp54[2]);
    sp50 = character_getPlayerState(func_80110840(arg0));
    func_80110818(arg0, sp44);
    sp38 = _baswim_entrypoint_14(sp50);
    sp40 = func_800F1DCC(180.0f, func_8009BFCC(sp50));
    sp3C = ml_absNormalizeAngle_f((sp44[1] - yaw_get(sp50)) - 180.0f);
    if (sp3C > 90.0f) {
        sp3C = 180.0f - sp3C;
    } else if (sp3C < -90.0f) {
        sp3C = -180.0f - sp3C;
    }
    ang = ml_absNormalizeAngle_f(sp44[0] - sp40);
    if (ang > 90.0f) {
        ang = 180.0f - ang;
    } else if (ang < -90.0f) {
        ang = -180.0f - ang;
    }
    ratio = sp38 / 900.0f * 0.2f;
    sp54[0] -= ratio * ang;
    sp54[1] -= ratio * sp3C;
    sp54[0] = func_80115750(arg0, sp54[0]);
    sp54[1] = func_80112C3C(arg0, sp54[1]);
    func_800EEBF0(sp80, sp54, sp64 - sp60);
    ml_vec3f_sum(sp74, sp8C, sp80);
    if (func_80111CC8(arg0, sp74)) {
        if (func_801138A0(arg0)) {
            if (func_801138F4(arg0)) {
                func_80110F44(arg0);
            }
        } else if (func_80115580(arg0, sp8C) && func_801155E8(arg0) < sp54[2]) {
            func_801138F4(arg0);
        }
    }
    func_80112524(arg0, sp8C);
    func_80110A68(arg0, sp68, sp8C);
    func_80110790(arg0, sp68);
}
#endif
