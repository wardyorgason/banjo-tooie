#include "common.h"
#include "player.h"

void func_801124D0(PlayerState* arg0, s32 arg1);
void func_80115858(PlayerState* arg0, s32 arg1);
void func_80115870(PlayerState* arg0, f32 arg1);

void ncbasub_entrypoint_0(s32 arg0) 
{
}
void ncbasub_entrypoint_1(PlayerState* arg0)
{
    func_801124D0(arg0, 1);
    func_80115858(arg0, 2);
    func_80115870(arg0, 0.0f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/sub/ncbasub_entrypoint_2.s")
