#include "common.h"
#include "ch/doormake.h"
#include "core2/1EABAC0.h"
#include "core2/1EB2840.h"
#include "core2/1EE5DF0.h"

void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);
void _chdoormake_entrypoint_10(Actor*, s32, s32);
void func_80800134_chwaspstatue(Actor*, s32);

void func_80800000_chwaspstatue(Actor* arg0)
{
    func_80800134_chwaspstatue(arg0, flag_getValue(0x35A) ? 6 : 1);
}

void func_8080003C_chwaspstatue(Actor* arg0)
{
    switch (arg0->unk70_10) {
    case 1:
    case 6:
        break;
    case 2:
        if (timer_reachedValueInc(&arg0->unk58, 2.0f)) {
            if (flag_getValue(0x6D8)) {
                func_80800134_chwaspstatue(arg0, 3);
            }
        }
        func_800D2498(0xFF, arg0->unk6C_0, 0);
        break;
    case 3:
        func_800D2498(0xFF, arg0->unk6C_0, 0);
        break;
    case 4:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            func_80800134_chwaspstatue(arg0, 1);
        }
        break;
    case 5:
        func_80800134_chwaspstatue(arg0, 6);
        break;
    }
    func_8010C93C(arg0, arg0->position, 0.75f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspstatue/func_80800134_chwaspstatue.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspstatue/func_80800350_chwaspstatue.s")

void chwaspstatue_entrypoint_0(s32 arg0, Unk80132ED0* arg1)
{
    func_80800134_chwaspstatue(func_80106790(arg1), 4);
}

extern ActorData D_80800740_chwaspstatue;
ActorData* chwaspstatue_entrypoint_1()
{
    return &D_80800740_chwaspstatue;
}
void func_80800544_chwaspstatue(Actor* arg0)
{
    flag_setValue(0x9FD, character_includedInTransformMask(character_getActiveIndex(), 0x20) && flag_getValue(0x35A));
    _chdoormake_entrypoint_3(arg0, arg0->rotation[1], arg0->rotation[0] + 90.0f, arg0->scale * 346.0f, 0x83, 0x9FD);
    _chdoormake_entrypoint_5(arg0, 2.0f);
    _chdoormake_entrypoint_6(arg0, 0.5f);
    _chdoormake_entrypoint_8(arg0, 5);
    _chdoormake_entrypoint_9(arg0, 0, 0x1D, 0x810);
    _chdoormake_entrypoint_10(arg0, 0, 0x3DF);
}


extern ActorData D_80800788_chwaspstatue;
ActorData* chwaspstatue_entrypoint_2()
{
    return &D_80800788_chwaspstatue;
}
