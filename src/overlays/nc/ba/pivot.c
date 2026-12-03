#include "nc/ba/pivot.h"

void func_801120CC(PlayerState*, f32, f32, f32);
void func_80111B8C(PlayerState*, f32, f32);
void func_80115858(PlayerState*, s32);
void func_80115870(PlayerState*, f32);
void func_8011607C(PlayerState*, s32);
void func_80113978(PlayerState*, s32, s32);
void func_801107F0(PlayerState*, f32*);
void func_80110790(PlayerState*, f32*);
void func_80110A68(PlayerState*, f32*, f32*);
void func_80110F44(PlayerState*);
void func_80111310(PlayerState*);
f32 func_801125E8(PlayerState*);
s32 func_80111FD4(PlayerState*, f32*);
s32 func_801138A0(PlayerState*);
s32 func_80115580(PlayerState*, f32*);
s32 func_801138F4(PlayerState*);
f32 func_80115358(PlayerState*, f32);
f32 func_80115750(PlayerState*, f32);
f32 func_80112C3C(PlayerState*, f32);
f32 _ncbawaypoint_entrypoint_3(PlayerState*, f32*, f32*);
void ml_vec3f_copy(f32*, f32*);
void ml_vec3f_sum(f32*, f32*, f32*);
void ml_getdiff_vec3f(f32*, f32*, f32*);
f32 ml_vec3f_magnitude(f32*);
void func_800EEBF0(f32*, f32*, f32);
void func_800F1A88(f32*, f32*);

s32 ncbapivot_entrypoint_0() 
{
    return 0x4;
}

void func_80800008_ncbapivot(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void ncbapivot_entrypoint_1(PlayerState* arg0)
{
    func_801120CC(arg0, 2000.0f, 4000.0f, -4000.0f);
    func_80111B8C(arg0, 4.0f, 8.0f);
    func_801124D0(arg0, 1);
    func_80115858(arg0, 1);
    func_80115870(arg0, 5.0f);
}

void ncbapivot_entrypoint_2(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/pivot/ncbapivot_entrypoint_3.s")
