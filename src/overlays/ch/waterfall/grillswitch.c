#include "common.h"
#include "ch/switch.h"
#include "core2/1EDA900.h"

s32 func_80800000_chwaterfallgrillswitch(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 7)
    {
        event_sendToActorsOfType(0x11B, 7, 0);
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}

void func_80800054_chwaterfallgrillswitch(Actor *arg0)
{
    _chswitch_entrypoint_7(arg0, 0);
    _chswitch_entrypoint_8(arg0, 0x201);
}

extern ActorData D_80800090_chwaterfallgrillswitch;
ActorData* chwaterfallgrillswitch_entrypoint_0()
{
    return &D_80800090_chwaterfallgrillswitch;
}
