#include "ch/factory/flypad.h"

extern ActorData D_80800250_chfactoryflypad;
ActorData* chfactoryflypad_entrypoint_0()
{
    return &D_80800250_chfactoryflypad;
}
extern ActorData D_80800298_chfactoryflypad;
ActorData* chfactoryflypad_entrypoint_1()
{
    return &D_80800298_chfactoryflypad;
}
void func_80800018_chfactoryflypad(s32 arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_16B_UNK);
    _chswitch_entrypoint_9(arg0);
}

extern void _glcutDll_entrypoint_6(u32, u32);
extern s32 _chswitch_entrypoint_10(Actor*);

s32 func_80800044_chfactoryflypad(Actor* arg0, s32 arg1)
{
    if (arg1 == 7) {
        _glcutDll_entrypoint_6(0x100, 0x42);
        return 1;
    }
    return _chswitch_entrypoint_10(arg0);
}

void func_80800080_chfactoryflypad(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/flypad/func_80800088_chfactoryflypad.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/flypad/func_80800130_chfactoryflypad.s")
