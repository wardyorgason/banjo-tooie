#include "nc/ba/fly.h"

void func_80111590(PlayerState *self, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
void func_80111B8C(PlayerState *, f32, f32);
void func_80115858(PlayerState *, s32);
void func_80115870(PlayerState *, f32);
void ncbafly_entrypoint_4(PlayerState *self, f32 arg1, f32 arg2, f32 arg3);
void ncbafly_entrypoint_5();

s32 ncbafly_entrypoint_0() 
{
    return 0x4;
}

void ncbafly_entrypoint_1(PlayerState *self)
{
    func_80111590(self, 10.0f, 20.0f, 120.0f, 200.0f);
    ncbafly_entrypoint_4(self, 2.0f, 800.0f, 350.0f);
    ncbafly_entrypoint_5(self, 0);
    func_80111B8C(self, 4.0f, 8.0f);
    func_80115858(self, 0);
    func_80115870(self, 0.0f);
    func_801124D0(self, 1);
}

void ncbafly_entrypoint_2(s32 arg0) 
{
}

void func_808000A4_ncbafly(PlayerState* arg0, f32* arg1)
{
    func_80112550(arg0,arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/fly/ncbafly_entrypoint_3.s")

void ncbafly_entrypoint_4(PlayerState *self, f32 arg1, f32 arg2, f32 arg3)
{
}

void ncbafly_entrypoint_5(arg0)
    s32 arg0;
{
}
