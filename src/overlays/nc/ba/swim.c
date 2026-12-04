#include "common.h"
#include "ba/playerstate.h"

void func_801124D0(PlayerState *, s32);
void func_80115858(PlayerState *, s32);
void func_80115870(PlayerState *, f32);

s32 ncbaswim_entrypoint_0() 
{
    return 0x4;
}

void ncbaswim_entrypoint_1(s32 arg0) 
{
}
void ncbaswim_entrypoint_2(PlayerState *arg0)
{
    func_801124D0(arg0, 1);
    func_80115858(arg0, 2);
    func_80115870(arg0, 0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/swim/ncbaswim_entrypoint_3.s")
