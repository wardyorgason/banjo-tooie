#include "nc/ba/jig.h"

s32 ncbajig_entrypoint_0() 
{
    return 0xC;
}

void func_80800008_ncbajig(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void func_80800028_ncbajig(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void func_80111B8C(PlayerState*, f32, f32);
void func_80115858(PlayerState*, s32);
void func_80115870(PlayerState*, f32);
void ncbajig_entrypoint_1(PlayerState* arg0) {
    func_80111B8C(arg0, 1.8f, 14.0f);
    ((f32*)arg0->unk2C)[0] = 290.0f;
    ((f32*)arg0->unk2C)[1] = 12.0f;
    func_80115858(arg0, 0);
    func_80115870(arg0, 5.0f);
    func_801124D0(arg0, 5);
}

void ncbajig_entrypoint_2(s32 arg0) 
{
}
void func_801107F0(PlayerState*, f32*);
void ml_getdiff_vec3f(f32*, f32*, f32*);
f32 ml_vec3f_magnitude(f32*);
void func_800F1A88(f32*, f32*);
f32 func_80115358(PlayerState*, f32);
void func_80115828(PlayerState*, f32, f32);
f32 func_80115750(PlayerState*, f32);
f32 func_80112C3C(PlayerState*, f32);
void func_800EEBF0(f32*, f32*, f32);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
s32 func_80111CC8(PlayerState*, f32*);
s32 func_801138A0(PlayerState*);
s32 func_801138F4(PlayerState*);
void func_80110F44(PlayerState*);
void func_80110A68(PlayerState*, f32*, f32*);
void func_80110790(PlayerState*, f32*);
void ncbajig_entrypoint_3(PlayerState* arg0) {
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];
    f32 sp34;
    f32 sp2C[2];

    func_80800028_ncbajig(arg0, sp5C);
    func_801107F0(arg0, sp44);
    ml_getdiff_vec3f(sp50, sp44, sp5C);
    sp34 = ml_vec3f_magnitude(sp50);
    func_800F1A88(sp50, sp2C);
    sp34 = func_80115358(arg0, sp34);
    if (((f32*)arg0->unk2C)[0] < sp34) {
        sp34 = ((f32*)arg0->unk2C)[0];
    }
    func_80115828(arg0, ((f32*)arg0->unk2C)[1], ((f32*)arg0->unk2C)[1]);
    sp2C[0] = func_80115750(arg0, sp2C[0]);
    sp2C[1] = func_80112C3C(arg0, sp2C[1]);
    func_800EEBF0(sp50, sp2C, sp34);
    ml_vec3f_sum(sp44, sp5C, sp50);
    if (func_80111CC8(arg0, sp44) && func_801138A0(arg0) && func_801138F4(arg0)) {
        func_80110F44(arg0);
    }
    func_80800008_ncbajig(arg0, sp5C);
    func_80110A68(arg0, sp38, sp5C);
    func_80110790(arg0, sp38);
}
