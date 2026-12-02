#include "nc/ba/target.h"
#include "core2/1EC8070.h"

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
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/target/ncbatarget_entrypoint_3.s")

void ncbatarget_entrypoint_4(PlayerState *arg0, f32 arg1) {
    TARGET_DUO(arg0)->unkC = arg1;
}

void ncbatarget_entrypoint_5(PlayerState *arg0, f32 *arg1) {
    ml_vec3f_copy(TARGET_DUO(arg0)->unk0, arg1);
}
