#include "nc/ba/pan.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"

void func_801107F0(PlayerState*, f32*);
s32 func_800F1EA4(f32[3], f32*);
void func_801120CC(PlayerState*, f32, f32, f32);
void func_80111B8C(PlayerState*, f32, f32);
void func_801124D0(PlayerState*, s32);
void func_80115858(PlayerState*, s32);
void func_80115870(PlayerState*, f32);
f32 ml_vec3f_magnitude(f32*);
void ml_vec3f_sum(f32*, f32*, f32*);
void func_800F1A88(f32*, f32*);
void func_800EEBF0(f32*, f32*, f32);
f32 func_80115358(PlayerState*, f32);
void func_80113978(PlayerState*, s32, s32);
f32 func_80115750(PlayerState*, f32);
f32 func_80112C3C(PlayerState*, f32);
s32 func_80111FD4(PlayerState*, f32*);
s32 func_801138A0(PlayerState*);
s32 func_80115580(PlayerState*, f32*);
s32 func_801138F4(PlayerState*);
void func_80110F44(PlayerState*);
void func_80110A68(PlayerState*, f32*, f32*);
void func_80110790(PlayerState*, f32*);

s32 ncbapan_entrypoint_0() 
{
    return 0x4;
}

void func_80800008_ncbapan(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void func_80800028_ncbapan(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void func_80800048_ncbapan(PlayerState* arg0)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    func_801107F0(arg0, sp34);
    func_80800028_ncbapan(arg0, sp1C);
    ml_getdiff_vec3f(sp28, sp34, sp1C);
    func_800F1EA4(sp28, (f32*)*(void**)&arg0->unk38);
}

void ncbapan_entrypoint_1(PlayerState* arg0)
{
    func_801120CC(arg0, 2000.0f, 4000.0f, -4000.0f);
    func_80111B8C(arg0, 4.0f, 8.0f);
    func_801124D0(arg0, 1);
    func_80115858(arg0, 1);
    func_80115870(arg0, 5.0f);
    func_80800048_ncbapan(arg0);
}

void ncbapan_entrypoint_2(s32 arg0) 
{
}
void ncbapan_entrypoint_3(PlayerState* arg0)
{
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp2C;
    f32 sp24[2];
    f32 newval;

    func_80800028_ncbapan(arg0, sp54);
    func_801107F0(arg0, sp3C);
    ml_getdiff_vec3f(sp48, sp3C, sp54);
    sp2C = ml_vec3f_magnitude(sp48);
    func_800F1A88(sp48, sp24);
    func_80113978(arg0, 1, 0);
    sp2C = func_80115358(arg0, sp2C);
    sp24[0] = func_80115750(arg0, sp24[0]);
    newval = func_80112C3C(arg0, sp24[1]);
    if (newval != sp24[1]) {
        *(f32*)arg0->unk38 = newval;
    }
    sp24[1] = *(f32*)arg0->unk38;
    func_800EEBF0(sp48, sp24, sp2C);
    ml_vec3f_sum(sp3C, sp54, sp48);
    if (func_80111FD4(arg0, sp3C)) {
        if (func_801138A0(arg0) || func_80115580(arg0, sp54)) {
            if (func_801138F4(arg0)) {
                func_80110F44(arg0);
            }
        }
        func_80800048_ncbapan(arg0);
    }
    func_80800008_ncbapan(arg0, sp54);
    func_80110A68(arg0, sp30, sp54);
    func_80110790(arg0, sp30);
}
