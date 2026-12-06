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
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/pivot/ncbapivot_entrypoint_3.s")
#else
// NONMATCHING: register choice only (sub.s operands $f2/$f18 vs $f18/$f4; final 0.0f compare $f4/$f6 vs $f8/$f10)
void ncbapivot_entrypoint_3(PlayerState* arg0)
{
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp48[3];
    f32 sp44;
    f32 sp40;
    f32 sp34[3];
    f32 sp28[3];

    func_8011607C(arg0, 1);
    func_80113978(arg0, 1, 0);
    func_80800008_ncbapivot(arg0, sp6C);
    func_801107F0(arg0, sp48);
    ml_vec3f_copy(sp28, sp6C);
    if (arg0->dust->unk0) {
        sp40 = _ncbawaypoint_entrypoint_3(arg0, sp28, sp48);
    } else {
        sp40 = 0.0f;
    }
    ml_getdiff_vec3f(sp54, sp48, sp28);
    sp34[2] = ml_vec3f_magnitude(sp54) + sp40;
    func_800F1A88(sp54, sp34);
    sp44 = func_80115358(arg0, sp34[2]);
    sp34[0] = func_80115750(arg0, sp34[0]);
    sp34[1] = func_80112C3C(arg0, sp34[1]);
    sp34[1] += func_801125E8(arg0);
    func_800EEBF0(sp54, sp34, sp44 - sp40);
    ml_vec3f_sum(sp48, sp28, sp54);
    if (func_80111FD4(arg0, sp48)) {
        if (func_801138A0(arg0)) {
            if (func_801138F4(arg0)) {
                func_80110F44(arg0);
            }
        } else if (func_80115580(arg0, sp28) || func_80115580(arg0, sp6C)) {
            if (func_801138F4(arg0)) {
                func_80110F44(arg0);
            }
        }
    }
    func_80110A68(arg0, sp60, sp6C);
    func_80110790(arg0, sp60);
    if (sp40 != 0.0f) {
        func_80111310(arg0);
    }
}
#endif
