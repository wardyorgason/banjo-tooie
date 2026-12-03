#include "common.h"
#include "ch/doormake.h"
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE27C0.h"
#include "gl/cutDll.h"
#include "gc/cubesearch.h"
#include "gs/propctrl.h"
#include "su/baddiefind.h"

void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);
void _chdoormake_entrypoint_12(Actor*, s32, s32);

extern ActorData D_80800508_chgoldsnakehead;
ActorData* chgoldsnakehead_entrypoint_0()
{
    return &D_80800508_chgoldsnakehead;
}
extern ActorData D_80800550_chgoldsnakehead;
ActorData* chgoldsnakehead_entrypoint_1()
{
    return &D_80800550_chgoldsnakehead;
}
extern ActorData D_80800598_chgoldsnakehead;
ActorData* chgoldsnakehead_entrypoint_2()
{
    return &D_80800598_chgoldsnakehead;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gold/snakehead/func_80800024_chgoldsnakehead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gold/snakehead/func_8080015C_chgoldsnakehead.s")

void func_808002B4_chgoldsnakehead(Actor* arg0, s32 arg1)
{
    func_800DF744(1, arg0->unk0->unk28_13 ? 0 : 1);
    func_800DF744(2, arg0->unk0->unk28_13);
    func_80101870(arg0, (void*)arg1);
}

void func_80800324_chgoldsnakehead(Actor* arg0, s32 arg1)
{
    s32 val;

    actor_disableCollision(arg0);
    func_80101FDC(arg0, 2);
    func_80102FE8(arg0, 0);
    func_80103110(arg0, 1);
    val = flag_getMultipleValue(6, 3) + 1;
    flag_setMultipleValue(6, val, 3);
    if (val == 6)
    {
        event_sendToActorsOfType(0x10E, 7, 0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gold/snakehead/func_808003A8_chgoldsnakehead.s")
#else
// NONMATCHING: original spills $a2 to home slot in the bne delay slot; ours drops the dead store
s32 func_808003A8_chgoldsnakehead(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x40)
    {
        func_80800324_chgoldsnakehead(arg0, arg2);
        return 1;
    }
    return 0;
}
#endif

void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);

void func_808003E0_chgoldsnakehead(Actor* arg0)
{
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 200.0f, 0x41, 0x18B))
    {
        _chdoormake_entrypoint_8(arg0, 5);
        _chdoormake_entrypoint_9(arg0, 0, 6, 0x10);
    }
}

void func_80800440_chgoldsnakehead(Actor* arg0)
{
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 200.0f, 0x60, 0x59C))
    {
        _chdoormake_entrypoint_6(arg0, 3.0f);
        _chdoormake_entrypoint_8(arg0, 5);
        _chdoormake_entrypoint_12(arg0, 0, 0xD);
        _chdoormake_entrypoint_9(arg0, 0, 0x2B, 0x2900);
    }
    if (flag_getValue(0x59C) != 0 && _glcutDll_entrypoint_19(0xD) == 0)
    {
        actor_mark_delete(arg0);
    }
}
