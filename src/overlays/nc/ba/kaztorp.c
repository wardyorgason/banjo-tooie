#include "common.h"
#include "player.h"

void func_801120CC(PlayerState* arg0, f32 arg1, f32 arg2, f32 arg3);
void func_80111B8C(PlayerState* arg0, f32 arg1, f32 arg2);
void func_801124D0(PlayerState* arg0, s32 arg1);
void func_80115858(PlayerState* arg0, s32 arg1);
void func_80115870(PlayerState* arg0, f32 arg1);

void ncbakaztorp_entrypoint_0(s32 arg0) 
{
}

void ncbakaztorp_entrypoint_1(PlayerState* arg0)
{
    func_801120CC(arg0, 2000.0f, 4000.0f, -4000.0f);
    func_80111B8C(arg0, 4.0f, 8.0f);
    func_801124D0(arg0, 1);
    func_80115858(arg0, 2);
    func_80115870(arg0, 0.0f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/kaztorp/ncbakaztorp_entrypoint_2.s")
