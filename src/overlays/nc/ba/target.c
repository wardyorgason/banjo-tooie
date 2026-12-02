#include "nc/ba/target.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1EE9AB0.h"

typedef struct {
    f32 unk0[3];
    f32 unkC;
} TargetDuo;

#define TARGET_DUO(a) ((TargetDuo *)((a)->duo))

void func_801120CC(PlayerState *, f32, f32, f32);
void func_80111B8C(PlayerState *, f32, f32);
void func_80115858(PlayerState *, s32);
void func_80115870(PlayerState *, f32);
void func_8011607C(PlayerState *, s32);
void func_801107F0(PlayerState *, f32 *);
f32 func_80115358(PlayerState *, f32);
f32 func_80115750(PlayerState *, f32);
void func_80112D08(PlayerState *, s32, f32, f32);
f32 func_80112C3C(PlayerState *, f32);
s32 func_80111FD4(PlayerState *, f32 *);
s32 func_801138A0(PlayerState *);
s32 func_801138F4(PlayerState *);
void func_80110A68(PlayerState *, f32 *, f32 *);
void func_80110790(PlayerState *, f32 *);

s32 ncbatarget_entrypoint_0() 
{
    return 0x10;
}

void func_80800008_ncbatarget(PlayerState *arg0, f32 *arg1) {
    f32 sp1C[3];

    func_80112524(arg0, arg1);
    ml_getdiff_vec3f(sp1C, TARGET_DUO(arg0)->unk0, arg1);
    ml_vec3f_translate_scale(arg1, sp1C, TARGET_DUO(arg0)->unkC);
}

void func_80800058_ncbatarget(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void ncbatarget_entrypoint_1(PlayerState *arg0) {
    func_801120CC(arg0, 2000.0f, 4000.0f, -4000.0f);
    func_80111B8C(arg0, 4.0f, 8.0f);
    func_801124D0(arg0, 1);
    func_80115858(arg0, 1);
    func_80115870(arg0, 5.0f);
    ml_vec3f_clear(TARGET_DUO(arg0)->unk0);
    TARGET_DUO(arg0)->unkC = 0.5f;
    func_8011607C(arg0, 1);
}

void ncbatarget_entrypoint_2(s32 arg0) 
{
}
void ncbatarget_entrypoint_3(PlayerState *arg0) {
    f32 sp64[3];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp30;
    f32 sp28[2];
    f32 sp24;

    func_8011607C(arg0, 1);
    func_80800058_ncbatarget(arg0, sp58);
    func_80800008_ncbatarget(arg0, sp64);
    func_801107F0(arg0, sp40);
    ml_getdiff_vec3f(sp4C, sp40, sp58);
    sp30 = ml_vec3f_magnitude(sp4C);
    func_800F1A88(sp4C, sp28);
    sp30 = func_80115358(arg0, sp30);
    sp28[0] = func_80115750(arg0, sp28[0]);
    func_800F1E6C(TARGET_DUO(arg0)->unk0, sp58, &sp24);
    func_80112D08(arg0, 5, sp24, sp24);
    sp28[1] = func_80112C3C(arg0, sp28[1]);
    func_800EEBF0(sp4C, sp28, sp30);
    ml_vec3f_sum(sp40, sp58, sp4C);
    if (func_80111FD4(arg0, sp40) && func_801138A0(arg0) && func_801138F4(arg0)) {
        func_80110F44(arg0);
    }
    func_80110A68(arg0, sp34, sp64);
    func_80110790(arg0, sp34);
}

void ncbatarget_entrypoint_4(PlayerState *arg0, f32 arg1) {
    TARGET_DUO(arg0)->unkC = arg1;
}

void ncbatarget_entrypoint_5(PlayerState *arg0, f32 *arg1) {
    ml_vec3f_copy(TARGET_DUO(arg0)->unk0, arg1);
}
