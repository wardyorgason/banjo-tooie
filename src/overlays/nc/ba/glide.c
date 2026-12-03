#include "nc/ba/glide.h"

void func_80111590(PlayerState*, f32, f32, f32, f32);
void func_80111B8C(PlayerState*, f32, f32);
void func_80115858(PlayerState*, s32);
void func_80115870(PlayerState*, f32);

void ncbaglide_entrypoint_0(PlayerState* arg0)
{
    func_80111590(arg0, 10.0f, 20.0f, 120.0f, 200.0f);
    func_80111B8C(arg0, 4.0f, 8.0f);
    func_80115858(arg0, 0);
    func_80115870(arg0, 0.0f);
    func_801124D0(arg0, 1);
}

void ncbaglide_entrypoint_1(s32 arg0) 
{
}
void func_8080007C_ncbaglide(PlayerState* arg0, f32* arg1)
{
    func_80112550(arg0, arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/glide/ncbaglide_entrypoint_2.s")
