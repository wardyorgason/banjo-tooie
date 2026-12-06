#include "common.h"
#include "ch/switch.h"
#include "ca/pod.h"
#include "core2/1EDA900.h"

void func_80104E78(Actor *);

s32 func_80800000_chperspexboxswitch(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 7) {
        event_sendToActorsOfType(0x4C0, 7, 0);
        _capod_entrypoint_13(arg0->unk0, NULL, 0xE, 0x10);
        return _chswitch_entrypoint_10(arg0, arg1, arg2);
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}

void func_80800080_chperspexboxswitch(Actor *arg0)
{
    _chswitch_entrypoint_7(arg0, 0x43A);
    _chswitch_entrypoint_8(arg0, 0x201);
    _chswitch_entrypoint_9(arg0);
    func_80104E78(arg0);
}

extern ActorData D_808000D0_chperspexboxswitch;
ActorData* chperspexboxswitch_entrypoint_0()
{
    return &D_808000D0_chperspexboxswitch;
}
