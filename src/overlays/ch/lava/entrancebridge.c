#include "common.h"
#include "gameflags.h"
#include "core2/1EDB4D0.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/entrancebridge/func_80800000_chlavaentrancebridge.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/entrancebridge/func_80800010_chlavaentrancebridge.s")
#else
// NONMATCHING: block layout reversed (beq vs bne, case bodies emitted after all compares)
s32 func_80800010_chlavaentrancebridge(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x60)
    {
        func_80101FDC(arg0, 2);
        return 1;
    }
    if (arg1 == 0x95)
    {
        if (flag_getValue(FLAG_391_PROGRESS_IoH_HFP_BRIDGE_EXTENDED) != 0)
        {
            func_80101FDC(arg0, 4);
        }
        return 1;
    }
    return 0;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/entrancebridge/func_8080008C_chlavaentrancebridge.s")

extern ActorData D_80800230_chlavaentrancebridge;
ActorData* chlavaentrancebridge_entrypoint_0()
{
    return &D_80800230_chlavaentrancebridge;
}
