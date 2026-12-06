#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1EDB4D0.h"
#include "core2/1EB5980.h"
#include "core2/1ECE0B0.h"
#include "core2/1EC8070.h"
#include "core2/1E9A960.h"
#include "core2/1EDA900.h"
#include "core2/1EE5DF0.h"
#include "ca/pod.h"
#include "ch/doormake.h"
#include "su/baddieDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"

s32 func_80800898_chmadamegrunty(f32, f32, f32);
void func_8080082C_chmadamegrunty(Actor*, s32);
void func_80800460_chmadamegrunty(Actor*);
s32 func_80800564_chmadamegrunty(Actor*);
void func_80800784_chmadamegrunty(Actor*, s32, s32);

extern ActorData D_80800B50_chmadamegrunty;
ActorData* chmadamegrunty_entrypoint_0()
{
    return &D_80800B50_chmadamegrunty;
}
extern ActorData D_80800B98_chmadamegrunty;
ActorData* chmadamegrunty_entrypoint_1()
{
    return &D_80800B98_chmadamegrunty;
}
void func_80800018_chmadamegrunty(Actor* arg0)
{
    if (flag_getValue(0xA02) != 0)
    {
        func_80101FDC(arg0, 7);
        arg0->unk58 = 20.0f;
    }
}

void func_80800200_chmadamegrunty(Actor*);
s32 func_808008D4_chmadamegrunty(Actor*);
void func_808003B0_chmadamegrunty(Actor*);

void func_8080005C_chmadamegrunty(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
    case 1:
        func_80800200_chmadamegrunty(arg0);
        break;
    case 5:
        if (func_808008D4_chmadamegrunty(arg0) == 0)
        {
            character_affectCurrentHealth(character_getActiveIndex(), -1);
            func_808003B0_chmadamegrunty(arg0);
        }
        break;
    case 6:
        if (timer_reachedZero(&arg0->unk58) != 0)
        {
            func_8080082C_chmadamegrunty(arg0, (arg0->unk64_20 != 0) ? 7 : 1);
            arg0->unk64_20 = 0;
        }
        break;
    case 7:
        if (timer_reachedZero_dupe(&arg0->unk58) != 0)
        {
            if (_subaddiedialog_entrypoint_16() != 0)
            {
                if (_subaddiedialog_entrypoint_11(arg0->unk0, 0x10CB, 0, NULL, 0x43) != 0)
                {
                    func_8080082C_chmadamegrunty(arg0, 1);
                    event_sendToActorsOfType(0x3D4, 7, 0);
                    _subaddieDll_entrypoint_4(arg0, 0);
                }
            }
        }
        break;
    case 2:
    case 3:
    case 4:
    default:
        break;
    }
}

s32 func_80800198_chmadamegrunty(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x2E:
        func_80800784_chmadamegrunty(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        break;
    case 0x32:
        func_80800460_chmadamegrunty(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800200_chmadamegrunty(Actor* arg0)
{
    s32 idx;

    idx = character_getActiveIndex();
    if (func_800F6438(idx) == 0)
    {
        return;
    }
    if (func_800F6478(idx) == 0)
    {
        return;
    }
    if (func_8010C500(arg0) != 0)
    {
        if (character_includedInTransformMask(idx, 0x10000) == 0)
        {
            func_800F497C(idx);
            func_800F49D4(idx, func_8010D5DC, arg0->unk0);
            func_800F4AC0(idx, arg0->position, 170.0f);
            func_8080082C_chmadamegrunty(arg0, 2);
            _capod_entrypoint_13(arg0->unk0, NULL, 0xAE, 0x20);
        }
    }
}

void func_808002BC_chmadamegrunty(Actor* arg0)
{
    f32 sp24[3];

    ml_vec3f_getVecFromYaw(sp24, arg0->rotation[1], 400.0f);
    ml_vec3f_add(sp24, arg0->position);
    func_800F82D4(character_getActiveIndex(), 0);
    func_800F497C(character_getActiveIndex());
    func_800F49D4(character_getActiveIndex(), func_8010D5DC, arg0->unk0);
    func_800F4AC0(character_getActiveIndex(), sp24, 170.0f);
    func_8080082C_chmadamegrunty(arg0, 4);
    arg0->unk64_20 = rand_percentChance(0.25f);
    if (arg0->unk64_20 != 0)
    {
        event_sendToActorsOfType(0x3D4, 8, 0);
    }
    _capod_entrypoint_14();
}

void func_808003B0_chmadamegrunty(Actor* arg0)
{
    func_800F82D4(character_getActiveIndex(), 0);
    func_800F7C0C(character_getActiveIndex(), 0x44, arg0->rotation[1]);
    func_8080082C_chmadamegrunty(arg0, 6);
    arg0->unk58 = 1.5f;
    arg0->unk64_20 = rand_percentChance(0.25f);
    if (arg0->unk64_20 != 0)
    {
        event_sendToActorsOfType(0x3D4, 8, 0);
    }
    _capod_entrypoint_14();
}

void func_80800460_chmadamegrunty(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
    case 2:
        if (character_includedInTransformMask(character_getActiveIndex(), 0x201) == 0)
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x10A0, 0xF, NULL, 0x43);
            func_8080082C_chmadamegrunty(arg0, 3);
        }
        else
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x109F, 0xF, NULL, 0x43);
            func_8080082C_chmadamegrunty(arg0, 3);
        }
        func_800F82D4(character_getActiveIndex(), 2);
        break;
    case 4:
        func_8080082C_chmadamegrunty(arg0, (arg0->unk64_20 != 0) ? 7 : 1);
        arg0->unk64_20 = 0;
        break;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    f32 unk8;
} MadameGruntyItem;

extern MadameGruntyItem D_80800AF0_chmadamegrunty[];

s32 func_80800564_chmadamegrunty(Actor* arg0)
{
    f32 total;
    f32 total2;
    s32 i;

    total = 0.0f;
    total2 = 0.0f;
    for (i = 0; i < 8; i++) {
        if (D_80800AF0_chmadamegrunty[i].unk2 == -1 || ability_getValue(D_80800AF0_chmadamegrunty[i].unk2) != 0) {
            total += D_80800AF0_chmadamegrunty[i].unk8;
        }
    }
    total = rand_fBounded(0.0f, total);
    for (i = 0; i < 8; i++) {
        if (D_80800AF0_chmadamegrunty[i].unk2 == -1 || ability_getValue(D_80800AF0_chmadamegrunty[i].unk2) != 0) {
            total2 += D_80800AF0_chmadamegrunty[i].unk8;
            if (total <= total2) {
                *(s32*)&arg0->unk50 = i;
                return i + 0x10A1;
            }
        }
    }
    return 0;
}

void func_80800670_chmadamegrunty(Actor* arg0)
{
    f32 sp34[3];
    s32 state;

    state = *(s32*)&arg0->unk50;
    ml_vec3f_copy(sp34, arg0->position);
    ml_translateAngleDist(sp34, arg0->rotation[1], 400.0f);
    switch (state)
    {
    case 0:
        func_800D3EF4(6);
        func_800FC660(0xE);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x10A9, 0xE, NULL, 0x43);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        inventory_addValue(D_80800AF0_chmadamegrunty[state].unk0, D_80800AF0_chmadamegrunty[state].unk4);
        func_808002BC_chmadamegrunty(arg0);
        break;
    case 6:
        character_affectCurrentHealth(character_getActiveIndex(), 1);
        func_808002BC_chmadamegrunty(arg0);
        break;
    case 7:
        func_80101FDC(arg0, 5);
        arg0->unk58 = 4.0f;
        break;
    }
}

void func_80800784_chmadamegrunty(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x109F:
        _subaddiedialog_entrypoint_11(arg0->unk0, func_80800564_chmadamegrunty(arg0), 0xE, NULL, 0x43);
        break;
    case 0x10A9:
        func_808002BC_chmadamegrunty(arg0);
        break;
    case 0x10A0:
        func_808002BC_chmadamegrunty(arg0);
        break;
    case 0x10CA:
        break;
    case 0x10CB:
        break;
    default:
        func_80800670_chmadamegrunty(arg0);
        break;
    }
}

void func_8080082C_chmadamegrunty(Actor* arg0, s32 arg1)
{
    func_80101FDC(arg0, arg1);
    if (arg1 == 7)
    {
        _subaddieDll_entrypoint_4(arg0, 1);
        arg0->unk58 = 60.0f;
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x10CA, 4, NULL, 0x43);
    }
}

s32 func_80800898_chmadamegrunty(f32 arg0, f32 arg1, f32 arg2)
{
    if ((arg0 <= arg2) && (arg2 < arg1)) {
        return 1;
    }
    return 0;
}

extern s32 D_80800BE0_chmadamegrunty[];
extern s16 D_80800C4C_chmadamegrunty[];
void func_808009AC_chmadamegrunty(Actor*, s32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_808008D4_chmadamegrunty.s")
#else
// NONMATCHING: spill slot 84 vs 80(sp), scheduling of the ml_map_f argument setup and the bnel delay-slot reload
s32 func_808008D4_chmadamegrunty(Actor* arg0)
{
    s32 ret;
    f32 t;
    f32 v;
    s32 *tab;

    t = arg0->unk58;
    ret = timer_reachedZero(&arg0->unk58);
    tab = D_80800BE0_chmadamegrunty;
    do {
        v = ml_map_f(*(f32 *)((u8 *)tab + 4), 0.0f, 1.0f, 4.0f, 0.0f);
        if (func_80800898_chmadamegrunty(arg0->unk58, t, v)) {
            func_808009AC_chmadamegrunty(arg0, tab[0], *(f32 *)((u8 *)tab + 8));
        }
        tab += 3;
    } while (tab != (s32 *)D_80800C4C_chmadamegrunty);
    return ret == 0;
}
#endif

extern s16 D_80800C4C_chmadamegrunty[];

void func_808009AC_chmadamegrunty(Actor* arg0, s32 arg1, f32 arg2)
{
    u8 id;

    id = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
    func_800C4350(id, arg0->position, D_80800C4C_chmadamegrunty);
    func_800C301C(id, arg1);
    func_800C31DC(id, rand_fBounded(-0.05f, 0.05f) + arg2);
    func_800C3BDC(id);
}

void _chdoormake_entrypoint_7(Actor*, f32);

void func_80800A30_chmadamegrunty(Actor* arg0)
{
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, arg0->scale * 200.0f, 0x2812, 0xA02) != 0)
    {
        _chdoormake_entrypoint_5(arg0, 1.0f);
        _chdoormake_entrypoint_7(arg0, 1.0f);
    }
}
