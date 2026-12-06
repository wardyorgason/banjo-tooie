#include "common.h"

void func_80800000_chlavaarchgrill3switches()
{
    _chswitch_entrypoint_7();
}

s32 func_80800020_chlavaarchgrill3switches(Actor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    switch (arg1) {
    case 7:
        event_sendToActorsOfType(0x288, arg3, 0);
        return _chswitch_entrypoint_10(arg0, arg1, arg2);
    case 8:
        event_sendToActorsOfType(0x288, arg4, 0);
        return _chswitch_entrypoint_10(arg0, arg1, arg2);
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}

void func_808000C0_chlavaarchgrill3switches(Actor *arg0)
{
    func_80800000_chlavaarchgrill3switches(arg0, 0xA1D);
    _chswitch_entrypoint_8(arg0, 0x200);
}

s32 func_808000F0_chlavaarchgrill3switches(Actor *arg0, s32 arg1, s32 arg2)
{
    return func_80800020_chlavaarchgrill3switches(arg0, arg1, arg2, 0x63, 0x64);
}

extern ActorData D_808001F0_chlavaarchgrill3switches;
ActorData* chlavaarchgrill3switches_entrypoint_0()
{
    return &D_808001F0_chlavaarchgrill3switches;
}
void func_80800124_chlavaarchgrill3switches(Actor *arg0)
{
    func_80800000_chlavaarchgrill3switches(arg0, 0xA1E);
    _chswitch_entrypoint_8(arg0, 0x400);
}

s32 func_80800154_chlavaarchgrill3switches(Actor *arg0, s32 arg1, s32 arg2)
{
    return func_80800020_chlavaarchgrill3switches(arg0, arg1, arg2, 0x61, 0x62);
}

extern ActorData D_80800238_chlavaarchgrill3switches;
ActorData* chlavaarchgrill3switches_entrypoint_1()
{
    return &D_80800238_chlavaarchgrill3switches;
}
void func_80800188_chlavaarchgrill3switches(Actor *arg0)
{
    func_80800000_chlavaarchgrill3switches(arg0, 0xA1F);
    _chswitch_entrypoint_8(arg0, 0x200);
}

s32 func_808001B8_chlavaarchgrill3switches(Actor *arg0, s32 arg1, s32 arg2)
{
    return func_80800020_chlavaarchgrill3switches(arg0, arg1, arg2, 0x5D, 0x5E);
}

extern ActorData D_80800280_chlavaarchgrill3switches;
ActorData* chlavaarchgrill3switches_entrypoint_2()
{
    return &D_80800280_chlavaarchgrill3switches;
}
