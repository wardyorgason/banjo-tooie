#include "nc/ba/die.h"

s32 ncbadie_entrypoint_0() 
{
    return 0x4;
}

void func_80800008_ncbadie(PlayerState* arg0, f32* arg1) {
    func_80112524(arg0, arg1);
    arg1[1] += *(f32*)arg0->babykaz;
}

void func_80800048_ncbadie(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void ncbadie_entrypoint_3(PlayerState* arg0, f32 arg1);
void func_80111B8C(PlayerState*, f32, f32);
void func_80115858(PlayerState*, s32);
void func_80115870(PlayerState*, f32);
void ncbadie_entrypoint_1(PlayerState* arg0) {
    ncbadie_entrypoint_3(arg0, 30.0f);
    func_80111B8C(arg0, 1.4f, 14.0f);
    func_80115858(arg0, 0);
    func_80115870(arg0, 5.0f);
    func_801124D0(arg0, 4);
}

void ncbadie_entrypoint_2(s32 arg0) 
{
}
void ncbadie_entrypoint_3(PlayerState* arg0, f32 arg1) {
    *(f32*)arg0->babykaz = arg1;
}

void func_801107F0(PlayerState*, f32*);
void ml_getdiff_vec3f(f32*, f32*, f32*);
f32 ml_vec3f_magnitude(f32*);
void func_800F1A88(f32*, f32*);
f32 func_80115358(PlayerState*, f32);
f32 func_80013AAC(f32);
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
void ncbadie_entrypoint_4(PlayerState* arg0) {
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp2C;
    f32 sp24[2];
    f32 temp;

    func_80800048_ncbadie(arg0, sp54);
    func_801107F0(arg0, sp3C);
    ml_getdiff_vec3f(sp48, sp3C, sp54);
    sp2C = ml_vec3f_magnitude(sp48);
    func_800F1A88(sp48, sp24);
    sp2C = func_80115358(arg0, sp2C);
    if (220.0f < sp2C) {
        sp2C = 220.0f;
    }
    temp = func_80013AAC((120.0f - *(f32*)arg0->babykaz) / 220.0f);
    func_80115828(arg0, temp, temp);
    sp24[0] = func_80115750(arg0, sp24[0]);
    sp24[1] = func_80112C3C(arg0, sp24[1]);
    func_800EEBF0(sp48, sp24, sp2C);
    ml_vec3f_sum(sp3C, sp54, sp48);
    if (func_80111CC8(arg0, sp3C) && func_801138A0(arg0) && func_801138F4(arg0)) {
        func_80110F44(arg0);
    }
    func_80800008_ncbadie(arg0, sp54);
    func_80110A68(arg0, sp30, sp54);
    func_80110790(arg0, sp30);
}
