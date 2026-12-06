#include "common.h"
#include "core2/1EA9160.h"
#include "core2/1EAAD80.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE27C0.h"
#include "fx/sparkle.h"
#include "gl/cutDll.h"
#include "su/baddiedialog.h"

void func_80800194_chcheatopage(Actor *arg0, Unk80132ED0 *arg1);
s32 func_808002F0_chcheatopage(Actor *arg0);
extern u8 D_80800378_chcheatopage[1];

extern ActorData D_80800330_chcheatopage;
ActorData* chcheatopage_entrypoint_0()
{
    return &D_80800330_chcheatopage;
}
void func_8080000C_chcheatopage(Actor *arg0)
{
    func_80103110(arg0, 0);
    actor_setCollision(arg0, flag_getValue(0x666) == 0);
    if (arg0->unk64_20)
    {
        func_800FC660(0x77);
        arg0->unk64_20 = 0;
    }
}

void func_80800070_chcheatopage(Actor *arg0)
{
    switch (arg0->unk70_10)
    {
    case 1:
        arg0->rotation[1] += 186.0f * time_getDelta();
        func_80103110(arg0, 0);
        break;
    case 2:
        if (timer_reachedZero(&arg0->unk58))
        {
            func_800F82D4(character_getActiveIndex(), 0);
            actor_mark_delete(arg0);
            _glcutDll_entrypoint_6(0xAD, 1);
        }
        break;
    }
}

s32 func_80800124_chcheatopage(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x3E:
        func_80800194_chcheatopage(arg0, (Unk80132ED0 *)arg2);
        return 1;
    case 0x13:
        *(s32 *)&arg0->unk50 = *(s32 *)&arg2;
        break;
    case 0x14:
        arg0->unk64_20 = 1;
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800194_chcheatopage(Actor *arg0, Unk80132ED0 *arg1)
{
    if (func_8010A6B0(arg0, arg1->unk18_5))
    {
        _fxsparkle_entrypoint_1(arg0->position, 0x14);
        inventory_incrementValue(0x4A);
        collectable_collectItem(*(s32 *)&arg0->unk50, 4);
        func_800FC660(0x72);
        if (func_800D035C(4) == 5)
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x114A, 4, NULL, 0);
        }
        if (!func_808002F0_chcheatopage(arg0) && !func_800DA9E4(0x67, 1))
        {
            func_800F82D4(character_getActiveIndex(), 2);
            actor_disableCollision(arg0);
            func_80101FDC(arg0, 2);
            arg0->unk58 = 0.75f;
            func_80103110(arg0, 1);
            arg0->unk64_16 = 0;
            arg0->unk74_20 = 0;
        }
        else
        {
            actor_mark_delete(arg0);
        }
    }
}

void func_808002A0_chcheatopage(Actor *arg0, void *arg1)
{
    func_80101870(arg0, arg1);
    if (arg0->unk7C_12 && arg0->unk70_10 == 1)
    {
        func_80103110(arg0, 1);
    }
}

s32 func_808002F0_chcheatopage(Actor *arg0)
{
    s32 i;

    for (i = 0; i < 1; i++)
    {
        if (D_80800378_chcheatopage[i] == *(s32 *)&arg0->unk50)
        {
            return 1;
        }
    }
    return 0;
}
