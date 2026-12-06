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

extern s32 D_808001C0_chzubba;
void _sucoasterfly_entrypoint_3(Actor *);
void _subaddieaudioloop_entrypoint_5(Actor *, s32, s32, s32, s32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/zubba/func_80800040_chzubba.s")
#else
// NONMATCHING: move a2,zero hoisted above the switch (scheduling only)
void func_80800040_chzubba(Actor *arg0)
{
    s32 flag;

    _sucoasterfly_entrypoint_3(arg0);
    switch (arg0->unk70_10) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        flag = 1;
        break;
    default:
        flag = 0;
        break;
    }
    _subaddieaudioloop_entrypoint_5(arg0, (s32)arg0->position, flag, -1, &D_808001C0_chzubba);
}
#endif
