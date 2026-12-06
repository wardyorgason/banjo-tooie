#include "ch/minelightswitch.h"

void _glcutDll_entrypoint_6(u32, u32);
s32 _chswitch_entrypoint_10(Actor*, s32, s32);

s32 func_80800000_chminelightswitch(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 7:
        if (!flag_getValue(0x673))
        {
            _glcutDll_entrypoint_6(0xCF, 0x15);
            return 1;
        }
        break;
    case 8:
        if (!flag_getValue(0x673))
        {
            flag_setValueTrue(0x673);
            _glcutDll_entrypoint_6(0xCF, 0x15);
            return 1;
        }
        break;
    default:
        return _chswitch_entrypoint_10(arg0, arg1, arg2);
    }
    return 1;
}

void func_80800094_chminelightswitch(s32 arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG3_9E0_UNK);
}

extern ActorData D_808000C0_chminelightswitch;
ActorData* chminelightswitch_entrypoint_0()
{
    return &D_808000C0_chminelightswitch;
}
