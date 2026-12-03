#include "common.h"
#include "core2/1EC3810.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waterfall/grill/func_80800000_chwaterfallgrill.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waterfall/grill/func_8080008C_chwaterfallgrill.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waterfall/grill/func_808001E0_chwaterfallgrill.s")

void chwaterfallgrill_entrypoint_0(Actor* arg0, s32 arg1)
{
    if (map_getCurrent() == 0xC7)
    {
        event_sendToActorsOfType(0x11B, 8, 0);
    }
    else
    {
        flag_setValueFalse(0x9F2);
    }
}

extern ActorData D_80800330_chwaterfallgrill;
ActorData* chwaterfallgrill_entrypoint_1()
{
    return &D_80800330_chwaterfallgrill;
}
