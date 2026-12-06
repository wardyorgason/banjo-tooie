#include "common.h"
#include "ch/doormake.h"
#include "core2/1EABAC0.h"
#include "core2/1EB2840.h"
#include "core2/1EE5DF0.h"
#include "core2/1EA78C0.h"
#include "core2/1EB3750.h"
#include "core2/1ED4E30.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EB5E70.h"
#include "ca/pod.h"
#include "su/baddieDll.h"
#include "su/baddiedialog.h"

void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);
void _chdoormake_entrypoint_10(Actor*, s32, s32);
void func_80800134_chwaspstatue(Actor*, s32);
void _chwaspstatue_entrypoint_0(s32, Unk80132ED0*);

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

void func_80800134_chwaspstatue(Actor* arg0, s32 arg1)
{
    switch (arg1) {
    case 1:
        _subaddieDll_entrypoint_4(arg0, 0);
        break;
    case 2:
        _subaddieDll_entrypoint_4(arg0, 1);
        func_800CE8D8(0, 10.0f, 10);
        func_800CE928(0, (s32)_chwaspstatue_entrypoint_0, (s32)arg0->unk0);
        arg0->unk6C_0 = 0x14;
        arg0->unk58 = 0.0f;
        if (!flag_getValue(0x6D8)) {
            _capod_entrypoint_13(arg0->unk0, arg0->unk0, 0x15, 0x810);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1416, 0xF, arg0->position, 0x6D);
        } else {
            func_800CE88C(0, 1);
        }
        break;
    case 3:
        if (!flag_getValue(0x6D8)) {
            func_800CE88C(0, 1);
        }
        arg0->unk58 = 2.0f;
        break;
    case 4:
        if (!flag_getValue(0x6D9)) {
            flag_setValueTrue(0x6D9);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1419, 0xF, arg0->position, 0x6D);
            _capod_entrypoint_13(arg0->unk0, arg0->unk0, 0x1B, 0x810);
        }
        func_800FC6B0(0x19);
        arg0->unk58 = 2.0f;
        break;
    case 5:
        func_800FC6B0(0x10);
        func_800D2498(0xFF, 0, 0);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x1418, 0xF, arg0->position, 0x6D);
        event_sendToActorsOfType(0x411, 7, 0);
        flag_setValueTrue(0x35A);
        arg0->unk58 = 2.0f;
        func_800CE88C(0, 0);
        break;
    case 6:
        _subaddieDll_entrypoint_4(arg0, 0);
        arg0->unk58 = 2.0f;
        break;
    }
    func_80101FDC(arg0, arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspstatue/func_80800350_chwaspstatue.s")
#else
// NONMATCHING: temp register numbers in case 0x40, ml_map_f 0.0f arg built via mfc1 instead of li
s32 func_80800350_chwaspstatue(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x3F:
        if (!flag_getValue(0x6DA)) {
            flag_setValueTrue(0x6DA);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1417, 0xF, arg0->position, 0x6D);
        }
        return 1;
    case 0x40:
        if (arg0->unk70_10 == 1) {
            func_80800134_chwaspstatue(arg0, 2);
            func_800FC660(0xE);
            return 1;
        }
        if (arg0->unk70_10 == 3) {
            arg0->unk6C_0 = arg0->unk6C_0 - 1;
            if (arg0->unk6C_0 == 0) {
                func_80800134_chwaspstatue(arg0, 5);
            }
            func_800FC660(0xE);
        }
        return 1;
    case 0xB:
        if (arg2 == 0x15) {
            func_80800134_chwaspstatue(arg0, 3);
            flag_setValueTrue(0x6D8);
        }
        return 3;
    case 0x1F:
        func_801015D0(arg0);
        func_800DF6BC((s32)ml_map_f(arg0->unk58, 0.0f, 2.0f, 0.0f, 255.0f), 0xFF);
        return 1;
    case 0x30:
        if (((s16*)&arg2)[0] == 0x1416) {
            if (((s16*)&arg2)[1] != 0) {
                return 0x14;
            }
            return 0xA;
        }
        return 0;
    default:
        return 0;
    }
}
#endif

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
