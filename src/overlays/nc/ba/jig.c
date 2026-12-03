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
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/jig/ncbajig_entrypoint_3.s")
