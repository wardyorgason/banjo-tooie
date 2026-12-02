#include "ch/lavaslabswitch.h"

#include "ca/pod.h"
#include "ch/switch.h"

s32 func_80800000_chlavaslabswitch(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 7) {
        event_sendToActorsOfType(0x250, 7, 0);
        _capod_entrypoint_13(arg0->unk0, NULL, 0x16, 0x10);
        return 1;
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}

void func_8080005C_chlavaslabswitch(s32 arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_38F_UNK);
    _chswitch_entrypoint_9(arg0);
}

extern ActorData D_808000A0_chlavaslabswitch;
ActorData* chlavaslabswitch_entrypoint_0()
{
    return &D_808000A0_chlavaslabswitch;
}
