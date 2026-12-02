#include "common.h"

extern ActorData D_80800178_chzubba;
ActorData* chzubba_entrypoint_0()
{
    return &D_80800178_chzubba;
}
void _sucoasterfly_entrypoint_1(Actor *, s32);
void func_8010A3E8(Actor *, f32);

void func_8080000C_chzubba(Actor *arg0)
{
    _sucoasterfly_entrypoint_1(arg0, 0);
    func_8010A3E8(arg0, 0.65f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/zubba/func_80800040_chzubba.s")
