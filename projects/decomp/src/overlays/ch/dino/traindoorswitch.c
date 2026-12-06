#include "common.h"
#include "ch/switch.h"
#include "gl/cutDll.h"

void func_80104E78(Actor *);

s32 func_80800000_chdinotraindoorswitch(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 7) {
        _glcutDll_entrypoint_6(0x114, 0x3C);
        return 1;
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}

void func_8080003C_chdinotraindoorswitch(Actor *arg0)
{
    _chswitch_entrypoint_7(arg0, 0x164);
    _chswitch_entrypoint_9(arg0);
    func_80104E78(arg0);
}

extern ActorData D_80800080_chdinotraindoorswitch;
ActorData* chdinotraindoorswitch_entrypoint_0()
{
    return &D_80800080_chdinotraindoorswitch;
}
