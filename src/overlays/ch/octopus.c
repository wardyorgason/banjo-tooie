#include "common.h"
#include "core2/1ED8C80.h"
#include "su/expression.h"
#include "core2/1EDC7B0.h"
#include "su/baddiesect.h"
#include "core2/1ECA640.h"
#include "core2/1EDAEA0.h"
#include "core2/1EB5E70.h"
#include "core2/1EDB4D0.h"
#include "su/baddieaudioquick.h"
#include "su/baddieDll.h"
#include "core2/1EB2840.h"
#include "su/baddieaudioloop.h"
#include "core2/1EDFED0.h"
#include "core2/1EC9740.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECB9F0.h"
#include "core2/1EC8070.h"
#include "core2/1EDCA30.h"

extern s32 D_80800950_choctopus[];
extern s32 D_80800980_choctopus[];
void func_800F3214(f32*, f32*, f32*, f32);
s32 func_800CB854(s32*);
extern s32 D_808008C0_choctopus[];
extern s32 D_8080098C_choctopus[];
extern f32 D_808008D4_choctopus;
extern s32 D_8080093C_choctopus[];
void func_80103DFC(Actor*, f32*);
s32 _subaddiecustomhits_entrypoint_3(Actor*, f32*, f32);
f32 func_80103F38(Actor*, f32*);
s32 func_800B1F8C(s32, f32*, s32, f32, s32, s32, f32*, f32, s32, s32);
s32 func_801027F4(Actor*);

void func_808007E4_choctopus();

extern ActorData D_808008F4_choctopus;
ActorData* choctopus_entrypoint_0()
{
    return &D_808008F4_choctopus;
}
void func_8080000C_choctopus(Actor* arg0)
{
    func_80102FDC(arg0, arg0->scale * 0.8f);
    *(s32 *)((u8 *)arg0 + 0x30) = _subaddiesect_entrypoint_1(arg0);
}

void func_80800054_choctopus(Actor* arg0)
{
    void* mem;
    f32* pos;

    mem = actor_getAdditionalMem(arg0, 1);
    _subaddiesect_entrypoint_0(arg0, *(s32*)((u8*)arg0 + 0x30), 2);
    if (mem) {
        _suexpression_entrypoint_10(mem, arg0->unk0, 0);
    }
    pos = arg0->position;
    _subaddieaudioloop_entrypoint_5(arg0, pos, arg0->unk70_10 == 1, 0x1194, D_8080093C_choctopus);
    switch (arg0->unk70_10) {
    case 1:
        break;
    case 2:
        func_80101CDC(arg0, ml_map_f(arg0->unk58, 0.0f, 1.25f, 30.0f, D_808008D4_choctopus));
        if (timer_reachedZero(&arg0->unk58)) {
            func_80102424(arg0, 3);
            arg0->unk58 = 8.0f;
        }
        break;
    case 3:
        if (timer_reachedZero(&arg0->unk58)) {
            _subaddieaudioquick_entrypoint_2(arg0, pos, D_808008C0_choctopus);
            func_80102424(arg0, 4);
            func_80101CDC(arg0, 30.0f);
            arg0->unk58 = 3.75f;
        }
        break;
    case 4:
        func_80101CDC(arg0, ml_map_f(arg0->unk58, 0.0f, 3.75f, D_808008D4_choctopus, 30.0f));
        if (timer_reachedZero(&arg0->unk58)) {
            func_80102424(arg0, 1);
            if (mem) {
                _suexpression_entrypoint_18(mem, 0);
            }
            _subaddieDll_entrypoint_4(arg0, 0);
        }
        break;
    }
}

void func_80800210_choctopus()
{
    func_808007E4_choctopus();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/octopus/func_80800230_choctopus.s")
#else
// NONMATCHING: register allocation and one stack slot (sp+44 vs sp+48)
void func_80800230_choctopus(Actor* arg0, s32 arg1)
{
    s32 idx;
    s32 val;
    s32 sp30[3];

    func_801015D0(arg0);
    switch (arg0->unk70_10) {
    case 2:
        val = ml_map_f(arg0->unk58, 0.0f, 1.25f, 255.0f, 0.0f);
        break;
    case 3:
        val = 0xFF;
        break;
    case 4:
        val = ml_map_f(arg0->unk58, 0.0f, 3.75f, 0, 255.0f);
        break;
    default:
        val = 0;
        break;
    }
    idx = arg0->unk74_7;
    func_800F3214((f32*)sp30, (f32*)((u8*)D_80800950_choctopus + idx * 12 - 600), (f32*)D_80800980_choctopus, val / 255.0f);
    func_800DF5D8(sp30[0], sp30[1], sp30[2], 0xFF);
}
#endif

void func_80800230_choctopus(Actor* arg0, s32 arg1);
void func_80800428_choctopus(Actor* arg0, s32 arg1);
void func_80800790_choctopus(Actor* arg0);
void _subaddiecustomhits_entrypoint_0(Actor*, void*);
extern void _choctopus_entrypoint_1(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/octopus/func_80800348_choctopus.s")
#else
// NONMATCHING: arg2 spilled to stack in original vs kept in a2; jump table label
s32 func_80800348_choctopus(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x40:
        func_80800428_choctopus(arg0, arg2);
        return 1;
    case 0x1F:
        func_80800230_choctopus(arg0, arg2);
        return 1;
    case 0x29:
        func_80800790_choctopus(arg0);
        return 1;
    case 0x2A:
        func_808007E4_choctopus(arg0);
        return 1;
    case 0x1C:
        if (arg0->unk70_10 == 1)
        {
            return 2;
        }
        return 1;
    case 0x95:
        _subaddiecustomhits_entrypoint_0(arg0, _choctopus_entrypoint_1);
        return 1;
    default:
        return 0;
    }
    return 1;
}
#endif

void func_80800428_choctopus(Actor* arg0, s32 arg1)
{
    s32 a;
    s32 b;
    void* mem;

    a = arg0->unk6C_0 == 1;
    b = func_800CB854(NULL) == 5;
    if (a || b) {
        mem = actor_getAdditionalMem(arg0, 1);
        switch (arg0->unk70_10) {
        case 1:
            func_80102424(arg0, 2);
            _subaddieDll_entrypoint_4(arg0, 1);
            arg0->unk58 = 1.25f;
            if (mem) {
                _suexpression_entrypoint_18(mem, 2);
            }
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808008C0_choctopus);
            if (!b) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_8080098C_choctopus);
            }
            break;
        case 3:
            arg0->unk58 = 8.0f;
            break;
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/octopus/func_80800540_choctopus.s")
#else
// NONMATCHING: register allocation, scheduling and stack slots
s32 func_80800540_choctopus(Unk80132ED0* arg0, f32* arg1, f32 arg2, s32 arg3)
{
    f32 sp68[3];
    f32 sp58[3];
    f32 angle;
    s32 sp48;
    f32* sp3C;
    s32 sp78;
    Actor* actor;
    s32 flags;
    s32 hit;
    f32 f;
    f32 d;

    actor = func_80106790(arg0);
    if (_subaddiecustomhits_entrypoint_3(actor, arg1, arg2)) {
        return 0;
    }
    switch (func_800CB854(&sp78)) {
    case 2:
        return position_isWithinRangeOf(sp68, arg2 + func_80103F38(actor, sp68) * 0.8f, arg1);
    case 5:
        hit = position_isWithinRangeOf(sp58, arg2 + func_80103F38(actor, sp58) * 0.8f, arg1);
        break;
    default:
        sp48 = func_80103D98(arg0);
        if (!sp48) {
            return 0;
        }
        sp3C = actor->position;
        angle = func_800F1DCC(actor->rotation[1], func_800F1DF4(sp3C, arg1));
        f = mlAbsF(angle);
        flags = 0;
        if (f < 90.0f) {
            flags |= 8;
        }
        if (f > 35.0f) {
            flags |= 2;
        }
        if (angle < 35.0f) {
            flags |= 0x10;
        }
        if (angle > -35.0f) {
            flags |= 4;
        }
        d = actor->scale * 800.0f;
        if (d * d < func_800EFC7C(actor->position, arg1)) {
            flags |= 0x201;
        }
        hit = func_800B1F8C(sp48, sp3C, actor->rotation, actor->scale, 0, func_801040A8(actor), arg1, arg2, arg3, flags);
        break;
    }
    if (hit) {
        actor->unk6C_0 = hit;
    }
    return hit;
}
#endif

extern ActorData D_80800998_choctopus;
ActorData* choctopus_entrypoint_1()
{
    return &D_80800998_choctopus;
}

void func_80800790_choctopus(Actor* arg0)
{
    if (!actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_7(arg0, 1, 0xB6);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 80.0f, 30.0f);
    }
}

void func_808007E4_choctopus(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
