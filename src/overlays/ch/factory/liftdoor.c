#include "common.h"
#include "ch/doormake.h"
#include "ch/switch.h"
#include "core2/1EDA900.h"
#include "core2/1EDDC40.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4020.h"

extern ActorData D_80800140_chfactoryliftdoor;
ActorData* chfactoryliftdoor_entrypoint_0()
{
    return &D_80800140_chfactoryliftdoor;
}
extern ActorData D_80800188_chfactoryliftdoor;
ActorData* chfactoryliftdoor_entrypoint_1()
{
    return &D_80800188_chfactoryliftdoor;
}
void func_80800018_chfactoryliftdoor(Actor *arg0)
{
    s32 flag;

    flag = arg0->unk74_7 + 0xC;
    if (_chdoormake_entrypoint_3(arg0, 0, 90.0f, 300.0f, 1, flag))
    {
        _chdoormake_entrypoint_5(arg0, 1.5f);
        _chdoormake_entrypoint_8(arg0, 4);
    }
    func_8010A800(arg0, 0);
}

void func_8080008C_chfactoryliftdoor(Actor *arg0)
{
    s32 sp24;

    sp24 = arg0->unk74_7 + 0xC;
    _chswitch_entrypoint_14(arg0, sp24);
    func_80109EEC(arg0, 0x40);
    func_80105010(arg0);
    if (flag_getValue(sp24))
    {
        actor_disableCollision(arg0);
    }
}

s32 func_808000F0_chfactoryliftdoor(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 7:
        event_sendToActorsOfType(0x3B8, arg1, 0);
        actor_disableCollision(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}
