#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/traindoor/func_80800000_chdinotraindoor.s")

void actor_mark_delete(Actor *);
s32 func_80103140(Actor *, u16, u16);
s32 _chdoor_entrypoint_1(Actor *, s32, s32);

s32 func_80800120_chdinotraindoor(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x95:
        func_80103140(arg0, (u16)((arg0->unk74_7 == 0x32) ? 0x949 : 0x94A), 0);
        break;
    case 0x9D:
        actor_mark_delete(arg0);
        break;
    }
    return _chdoor_entrypoint_1(arg0, arg1, arg2);
}

extern ActorData D_808001D0_chdinotraindoor;
ActorData* chdinotraindoor_entrypoint_0()
{
    return &D_808001D0_chdinotraindoor;
}
