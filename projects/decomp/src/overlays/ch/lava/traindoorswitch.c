#include "ch/lavatraindoorswitch.h"

void _glcutDll_entrypoint_6(u32, u32);
s32 _chswitch_entrypoint_10(Actor*, s32, s32);

s32 func_80800000_chlavatraindoorswitch(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 7) {
        _glcutDll_entrypoint_6(0x129, 0x4D);
        return 1;
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}

void func_8080003C_chlavatraindoorswitch(s32 arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_1D0_STATION_UNLOCKED_HFPL);
    _chswitch_entrypoint_9(arg0);
}

extern ActorData D_80800080_chlavatraindoorswitch;
ActorData* chlavatraindoorswitch_entrypoint_0()
{
    return &D_80800080_chlavatraindoorswitch;
}
