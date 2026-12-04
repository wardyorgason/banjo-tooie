#include "ch/boggy/girl.h"
#include "su/expression.h"
#include "su/baddieDll.h"
#include "su/baddierouteDll.h"
#include "su/baddieitem.h"
#include "su/deflect.h"
#include "ch/boggy/kids.h"
#include "core2/1EA1DA0.h"
#include "core2/1EB3750.h"
#include "gc/dialogcamera.h"
#include "su/baddiedialog.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDA900.h"
#include "core2/1E99980.h"

void func_8080093C_chboggygirl(Actor* arg0);
void func_80800ABC_chboggygirl(Actor* arg0);
s32 func_80800B5C_chboggygirl(s32 arg0);
void func_80800708_chboggygirl(Actor* arg0, s32 arg1, s32 arg2);
void func_80800A4C_chboggygirl(Actor* arg0);
void func_80102924(Actor*, f32);

typedef struct {
    s16 unk0[3];
    s16 unk6;
    u8 unk8[0xC];
    u32 unk14_16 : 16;
    u32 unk14_15 : 1;
    u32 unk14_14 : 1;
    u32 unk14_0 : 14;
    u8 unk18[4];
} GirlMem;

extern ActorData D_80800CF0_chboggygirl;
ActorData* chboggygirl_entrypoint_0()
{
    return &D_80800CF0_chboggygirl;
}
void func_8080000C_chboggygirl(Actor* arg0)
{
    GirlMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (!_chboggykids_entrypoint_0(arg0))
    {
        actor_mark_delete(arg0);
        return;
    }
    *(f32*)&arg0->actorData[3] = 240.0f;
    _subaddieDll_entrypoint_1(arg0);
    _subaddierouteDll_entrypoint_3(arg0, mem->unk8, arg0->position);
    _subaddieitem_entrypoint_0((s32)mem->unk18, 0x3CB, 0x190, 1);
    mem->unk14_16 = 0;
    func_8080093C_chboggygirl(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/girl/func_808000A8_chboggygirl.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/girl/func_80800508_chboggygirl.s")
#else
// NONMATCHING: frame size 56 vs 48 and register choice (switch value in v1 vs v0, bitfield store scheduling); same calls and values
extern f32 D_80800D48_chboggygirl[];
extern s32 D_80800D58_chboggygirl[];

s32 func_80800508_chboggygirl(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x2E:
        func_80800708_chboggygirl(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0x95:
        _subaddierouteDll_entrypoint_1(arg0);
        arg0->unk74_30 = flag_getValue(0xB9);
        return 1;
    case 0x29:
        func_80800ABC_chboggygirl(arg0);
        return 1;
    case 0x52:
        _gcdialogcamera_entrypoint_3(D_80800D48_chboggygirl, arg0->scale);
        return 1;
    case 0xB8:
        switch (arg2 & 0xFFFF) {
        case 1:
            if (flag_getValue(0xB9)) {
                return func_80800B5C_chboggygirl(0x3CB) ? 0x108E : 0x108C;
            }
            return 0x108C;
        case 2:
            return func_80800B5C_chboggygirl(0x3CB) ? 0x108E : 0x108C;
        default:
            return 1;
        }
    case 0x2D:
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800D58_chboggygirl);
        func_800C9C70(1.0f, 0x525, 1.05f, 0x55F0, arg0->position, 200.0f, 3000.0f);
        return 1;
    case 0x30:
        return 3 - func_800DA980(0x8C, 3);
    case 0x2A:
        func_80800B28_chboggygirl(arg0);
        return 1;
    case 0x2B:
    case 0x2C:
    case 0x2F:
    default:
        return 0;
    }
}
#endif

extern s32 D_80800C50_chboggygirl[];

void func_80800708_chboggygirl(Actor* arg0, s32 arg1, s32 arg2)
{
    GirlMem* mem = actor_getAdditionalMem(arg0, 0);

    switch (arg1) {
    case 0x1090:
        func_80102424(arg0, 5);
        _subaddieDll_entrypoint_4(arg0, 1);
        flag_setValueTrue(0x8D);
        func_80800A4C_chboggygirl(arg0);
        event_sendToActorsOfType(0x13F, 0x23, 0);
        break;
    case 0x108F:
        func_80102924(arg0, arg0->rotation[1] + 180.0f);
        func_80102424(arg0, 3);
        mem->unk14_16 = 0;
        break;
    case 0x108E:
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x108B, 0x4E, arg0->position, 0x3C);
        break;
    case 0x108B:
        if (arg2 > 0) {
            func_80102424(arg0, 0xF);
            _subaddieitem_entrypoint_2((s32)mem->unk18);
        } else {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x108F, 0xE, arg0->position, 0x3C);
        }
        break;
    case 0x1098:
    case 0x1099:
        mem->unk14_14 = 0;
        break;
    case 0x108C:
    case 0x108D:
    case 0x1091:
    case 0x1092:
    case 0x1093:
    case 0x1094:
    case 0x1095:
    case 0x1096:
    case 0x1097:
    default:
        switch (_subaddiedialog_entrypoint_9(arg0, arg1, (s32)D_80800C50_chboggygirl, 3)) {
        case 1:
            flag_setValueTrue(0xB9);
            if (func_80800B5C_chboggygirl(0x3CB)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x108E, 0xE, arg0->position, 0x3C);
                break;
            }
            func_800C01A8(0x64, 0);
            func_800C0850();
        case 2:
            func_80102924(arg0, arg0->rotation[1] + 180.0f);
            func_80102424(arg0, 3);
            mem->unk14_16 = 0;
            break;
        default:
            func_80102424(arg0, 1);
            break;
        }
        break;
    }
}

void func_8080091C_chboggygirl(Actor* arg0)
{
    func_80800B28_chboggygirl(arg0);
}

void func_8080093C_chboggygirl(Actor* arg0)
{
    s16* mem;
    f32 sp18[3];

    mem = actor_getAdditionalMem(arg0, 0);
    mem[3] = _glsplinefind_entrypoint_0(0x3A1, sp18);
    ml_vec3f_to_vec3s(mem, sp18);
}

void func_8080097C_chboggygirl(Actor* arg0)
{
    GirlMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk70_10 == 0x10)
    {
        if (!mem->unk14_14)
        {
            actor_mark_delete(arg0);
        }
        return;
    }
    func_80105834(arg0);
    _sudeflect_entrypoint_0(arg0->position, 100.0f, 50.0f, 10);
    func_80105230(arg0, 0);
    if (func_80105A5C(arg0))
    {
        if (mem->unk14_14)
        {
            func_80102424(arg0, 0x10);
            arg0->unk64_16 = 0;
        }
        else
        {
            actor_mark_delete(arg0);
        }
    }
}


void func_80800A4C_chboggygirl(Actor* arg0)
{
    _subaddiedialog_entrypoint_11(arg0->unk0, (func_800DA980(0x8C, 3) == 3) ? 0x1099 : 0x1098, 0xF, arg0->position, 0x3C);
    ((GirlMem*)actor_getAdditionalMem(arg0, 0))->unk14_14 = 1;
}

void func_80800ABC_chboggygirl(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1) == NULL)
    {
        _suexpression_entrypoint_7(arg0, 1, 0x3C);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 20.0f);
        _suexpression_entrypoint_17((s32)actor_getAdditionalMem(arg0, 1), 1000);
    }
}

void func_80800B28_chboggygirl(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
s32 func_800F640C(s32, s32);

s32 func_80800B5C_chboggygirl(s32 arg0)
{
    s32 idx;

    idx = character_getActiveIndex();
    if (!character_includedInTransformMask(idx, 0x201))
    {
        return 0;
    }
    return func_800F640C(idx, arg0) > 0;
}
