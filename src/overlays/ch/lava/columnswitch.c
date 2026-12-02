#include "ch/lavacolumnswitch.h"

void _glcutDll_entrypoint_6(u32, u32);
s32 _chswitch_entrypoint_10(Actor*, s32, s32);

s32 func_80800000_chlavacolumnswitch(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 7) {
        _glcutDll_entrypoint_6(0x127, 0x4E);
        return 1;
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}

void func_8080003C_chlavacolumnswitch(s32 arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_390_UNK);
    _chswitch_entrypoint_9(arg0);
}

extern ActorData D_80800080_chlavacolumnswitch;
ActorData* chlavacolumnswitch_entrypoint_0()
{
    return &D_80800080_chlavacolumnswitch;
}
