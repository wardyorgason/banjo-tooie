#include "common.h"

void func_80800000_chdrawbridgeswitches(Actor *arg0, s32 arg1, s32 arg2)
{
    _chswitch_entrypoint_7(arg0, arg1);
    _chswitch_entrypoint_8(arg0, arg2);
}

s32 func_80800030_chdrawbridgeswitches(Actor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    switch (arg1) {
    case 7:
        event_sendToActorsOfType(0x49F, arg3, 0);
        return _chswitch_entrypoint_10(arg0, arg1, arg2);
    case 8:
        event_sendToActorsOfType(0x49F, arg4, 0);
        return _chswitch_entrypoint_10(arg0, arg1, arg2);
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}

void func_808000D0_chdrawbridgeswitches(Actor *arg0)
{
    func_80800000_chdrawbridgeswitches(arg0, 0xA20, 0x200);
}

s32 func_808000F4_chdrawbridgeswitches(Actor *arg0, s32 arg1, s32 arg2)
{
    return func_80800030_chdrawbridgeswitches(arg0, arg1, arg2, 0x69, 0x68);
}

extern ActorData D_80800210_chdrawbridgeswitches;
ActorData* chdrawbridgeswitches_entrypoint_0()
{
    return &D_80800210_chdrawbridgeswitches;
}
void func_80800128_chdrawbridgeswitches(Actor *arg0)
{
    func_80800000_chdrawbridgeswitches(arg0, 0xA21, 0x400);
}

s32 func_8080014C_chdrawbridgeswitches(Actor *arg0, s32 arg1, s32 arg2)
{
    return func_80800030_chdrawbridgeswitches(arg0, arg1, arg2, 0x6B, 0x6A);
}

extern ActorData D_80800258_chdrawbridgeswitches;
ActorData* chdrawbridgeswitches_entrypoint_1()
{
    return &D_80800258_chdrawbridgeswitches;
}
void func_80800180_chdrawbridgeswitches(Actor *arg0)
{
    func_80800000_chdrawbridgeswitches(arg0, 0x58E, 1);
    _chswitch_entrypoint_9(arg0);
}

s32 func_808001B0_chdrawbridgeswitches(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 7) {
        event_sendToActorsOfType(0x395, 7, 0);
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}

extern ActorData D_808002A0_chdrawbridgeswitches;
ActorData* chdrawbridgeswitches_entrypoint_2()
{
    return &D_808002A0_chdrawbridgeswitches;
}
