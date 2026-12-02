#include "common.h"

extern ActorData D_80800280_chicestationbits;
ActorData* chicestationbits_entrypoint_0()
{
    return &D_80800280_chicestationbits;
}
extern ActorData D_808002C8_chicestationbits;
ActorData* chicestationbits_entrypoint_1()
{
    return &D_808002C8_chicestationbits;
}
extern s32 _chswitch_entrypoint_7(Actor*, s32);
extern void _chswitch_entrypoint_8(Actor*, s32);
extern void _chswitch_entrypoint_9(Actor*);

void func_80800018_chicestationbits(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, 0x1CF);
    _chswitch_entrypoint_9(arg0);
    _chswitch_entrypoint_8(arg0, 2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/icestationbits/func_80800050_chicestationbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/icestationbits/func_808000D4_chicestationbits.s")

extern void func_80103140(Actor*, u16, u16);
extern void actor_mark_delete(Actor*);
extern s32 _chdoor_entrypoint_1(Actor*, s32, s32);

void func_808001E0_chicestationbits(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 temp_v0;

    switch (arg1) {
    case 0x95:
        temp_v0 = (arg0->unk74_7 == 0x32) ? 0x872 : 0x873;
        func_80103140(arg0, temp_v0, arg0->unk0->unk16);
        break;
    case 0x9D:
        actor_mark_delete(arg0);
        break;
    }
    _chdoor_entrypoint_1(arg0, arg1, arg2);
}


