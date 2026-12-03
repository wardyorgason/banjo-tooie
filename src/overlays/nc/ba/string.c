#include "nc/ba/string.h"

void func_80111B8C(PlayerState*, f32, f32);
void func_80115858(PlayerState*, s32);
void func_80115870(PlayerState*, f32);
void func_801107F0(PlayerState*, f32*);
void func_80110790(PlayerState*, f32*);
void func_80110A68(PlayerState*, f32*, f32*);
void func_80111CC8(PlayerState*, f32*);
s32 func_801138A0(PlayerState*);
s32 func_801138F4(PlayerState*);
void func_80113978(PlayerState*, s32, s32);
f32 func_80115358(PlayerState*, f32);
void func_80115444(PlayerState*, f32*, f32*);
f32 func_80115750(PlayerState*, f32);
f32 func_80112C3C(PlayerState*, f32);
f32 _ncbawaypoint_entrypoint_3(PlayerState*, f32*, f32*);
void ml_getdiff_vec3f(f32*, f32*, f32*);
f32 ml_vec3f_magnitude(f32*);
void ml_vec3f_sum(f32*, f32*, f32*);
f32 ml_vec3f_distance(f32*, f32*);
void func_800EEBF0(f32*, f32*, f32);
void func_800F1A88(f32*, f32*);

typedef struct {
    f32 unk0;
    f32 unk4;
    u8 unk8;
} NcBaStringUnk50;

s32 ncbastring_entrypoint_0() 
{
    return 0xC;
}

void func_80800008_ncbastring(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void ncbastring_entrypoint_1(PlayerState* arg0)
{
    func_80111B8C(arg0, 4.0f, 8.0f);
    func_801124D0(arg0, 1);
    func_80115858(arg0, 1);
    func_80115870(arg0, 5.0f);
}

void ncbastring_entrypoint_2(s32 arg0) 
{
}
void func_8080007C_ncbastring(PlayerState* arg0, f32* arg1)
{
    func_80112550(arg0, arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/string/ncbastring_entrypoint_3.s")

void ncbastring_entrypoint_4(PlayerState* arg0)
{
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp30;
    f32 sp2C;
    f32 mag;

    func_8080007C_ncbastring(arg0, sp4C);
    func_801107F0(arg0, sp40);
    ml_getdiff_vec3f(sp34, sp40, sp4C);
    mag = ml_vec3f_magnitude(sp34);
    ((NcBaStringUnk50*)arg0->unk50)->unk4 = mag;
    ((NcBaStringUnk50*)arg0->unk50)->unk0 = mag;
    func_80115444(arg0, &sp30, &sp2C);
    if (((NcBaStringUnk50*)arg0->unk50)->unk0 < sp30) {
        ((NcBaStringUnk50*)arg0->unk50)->unk8 = 1;
        ((NcBaStringUnk50*)arg0->unk50)->unk4 = sp2C;
    } else if (sp2C < ((NcBaStringUnk50*)arg0->unk50)->unk4) {
        ((NcBaStringUnk50*)arg0->unk50)->unk8 = 1;
        ((NcBaStringUnk50*)arg0->unk50)->unk0 = sp30;
    } else {
        ((NcBaStringUnk50*)arg0->unk50)->unk8 = 0;
    }
}
