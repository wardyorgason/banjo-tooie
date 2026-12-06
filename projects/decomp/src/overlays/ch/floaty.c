#include "common.h"
#include "ch/baddiesetup.h"
#include "su/baddietaxi.h"
#include "core1/1E29B60.h"
#include "core2/1E8F430.h"
#include "core2/1E93440.h"
#include "core2/1EA4CD0.h"
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
#include "core2/1EBA250.h"
#include "core2/1ECA640.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"

extern ActorData D_80800E00_chfloaty;
extern s32 D_80800EA8_chfloaty[];

void func_80102BAC(Actor*, f32, f32, f32);
void _subaddietaxi_entrypoint_5(Actor*, s32);
void func_8010C964(Actor*);
extern f32 D_80800E84_chfloaty[][3];
f32 func_800C6920(f32*, f32, f32, s32);
void func_800CB698(s32, s32);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_copy(f32[3], f32[3]);
f32 func_80800B68_chfloaty(Actor*);
void func_80800BD8_chfloaty(Actor*, s32);
void func_80102424(Actor*, s32);
void func_808006AC_chfloaty(Actor*, s32);
void func_80800CA0_chfloaty(Actor*);
s32 _chfloaty_entrypoint_0(Actor*);

ActorData* chfloaty_entrypoint_0()
{
    return &D_80800E00_chfloaty;
}

s32 func_8080000C_chfloaty(s32 arg0, s32 arg1, s32 arg2)
{
    return 1;
}

void func_80800020_chfloaty(s32 arg0, s32* arg1, s32 arg2, s32 arg3)
{
    _chbaddiesetup_entrypoint_6(_subaddietaxi_entrypoint_16, *(s32*)&arg0, arg1[0], arg1[1], arg1[2], arg2, (Unk80132ED0*)arg3);
}

void func_8080007C_chfloaty(Actor* arg0, s32 arg1)
{
    func_80102FDC(arg0, 1.0f);
    switch (func_800CB3E0(arg1))
    {
    case 1:
        func_808006AC_chfloaty(arg0, flag_getValue(arg0->unk74_7 + 0x320) ? 4 : 1);
        break;
    case 3:
    case 4:
    case 6:
        func_808006AC_chfloaty(arg0, 6);
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/floaty/func_80800118_chfloaty.s")
#else
// NONMATCHING: stack slots 4 bytes off, 0.5f constant loaded via fpr instead of immediate, scheduling, jump table label
void func_80800118_chfloaty(Actor* arg0)
{
    f32 sp48;
    f32 sp44;
    f32 sp40;
    s32 sp3C;
    f32 sp38;
    f32* pos;

    switch (arg0->unk70_10)
    {
    case 1:
        sp3C = _plsu_entrypoint_3(arg0->unk0);
        if (sp3C != -1)
        {
            func_800F7BC8(sp3C, 0x53, arg0->unk0);
        }
        return;
    case 2:
        if (func_80101E14(arg0, 0.47f) != 0)
        {
            func_80108B04(arg0, 0);
            func_800C4140(0x7FFB5D61, arg0->position, 0x4B000FA);
        }
        if (func_80101DDC(arg0) != 0)
        {
            func_800FFA88(arg0->unk0);
        }
        return;
    case 3:
        if (timer_reachedZero_dupe(&arg0->unk50) != 0)
        {
            if (flag_getValue(0x340) == 0)
            {
                flag_setValueTrue(0x340);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1431, 0xE, arg0->position, 0x6F);
            }
            func_808006AC_chfloaty(arg0, 4);
        }
        else
        {
            sp48 = ml_map_f(arg0->unk50, 1.5f, 0.0f, 0.01f, 1.0f);
            sp44 = ml_map_f(arg0->unk50, 1.5f, 0.75f, 0.0f, 1.0f);
            sp40 = ml_map_f(arg0->unk50, 0.75f, 0.0f, 0.0f, 1.0f);
            sp48 = mlAbsF(func_80013970(sp48 * 720.0f) * 0.25f) + sp48;
            sp38 = func_80013970(sp44 * 180.0f);
            sp44 = mlAbsF(sp38 + sp38) + sp44;
            sp38 = func_80013970(sp40 * 180.0f);
            sp40 = mlAbsF(sp38 + sp38) + sp40;
            sp3C = func_8010262C(arg0->unk0, 8);
            if (sp3C != 0)
            {
                func_800E0B8C((Unkfunc_800E0960_1*)sp3C, 0x2A, -1.0f, sp44, sp44, sp44);
                func_800E0B8C((Unkfunc_800E0960_1*)sp3C, 0x2D, -1.0f, sp40, sp40, sp40);
                func_800E0B8C((Unkfunc_800E0960_1*)sp3C, 0x30, -1.0f, sp44, sp44, sp44);
                func_800E0B8C((Unkfunc_800E0960_1*)sp3C, 0x33, -1.0f, sp40, sp40, sp40);
                func_800E0B8C((Unkfunc_800E0960_1*)sp3C, 0x39, -1.0f, sp44, sp44, sp44);
                func_800E0B8C((Unkfunc_800E0960_1*)sp3C, 0x3C, -1.0f, sp40, sp40, sp40);
                func_800E0B8C((Unkfunc_800E0960_1*)sp3C, 0x3F, -1.0f, sp44, sp44, sp44);
                func_800E0B8C((Unkfunc_800E0960_1*)sp3C, 0x36, -1.0f, sp40, sp40, sp40);
            }
            arg0->scale = sp48;
        }
        func_80800BD8_chfloaty(arg0, 1);
        func_8010C964(arg0);
        return;
    case 4:
        pos = arg0->position;
        if (character_includedInTransformMask(character_getActiveIndex(), 0xA) != 0)
        {
            if (flag_getValue(0x6DD) == 0)
            {
                if (_subaddiedialog_entrypoint_4(pos, 500, 0) != 0)
                {
                    flag_setValueTrue(0x6DD);
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x1432, 0xE, pos, 0x6F);
                }
            }
        }
        else
        {
            if (flag_getValue(0x6DE) == 0)
            {
                if (_subaddiedialog_entrypoint_4(pos, 500, 0) != 0)
                {
                    flag_setValueTrue(0x6DE);
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x1433, 0xE, pos, 0x6F);
                }
            }
        }
        arg0->unk54 = func_8010CD28(arg0);
        func_80102BAC(arg0, 0.1f, 0.5f, 8.0f);
        func_8010C964(arg0);
        func_80800BD8_chfloaty(arg0, 1);
        return;
    case 6:
        if (timer_reachedZero_dupe((f32*)&arg0->actorData[3]) != 0)
        {
            _subaddieDll_entrypoint_4(arg0, 0);
            _subaddietaxi_entrypoint_5(arg0, arg0->unk74_7 - 0x25);
            func_808006AC_chfloaty(arg0, 4);
        }
        else if (7.0f <= *(f32*)&arg0->actorData[3])
        {
            sp38 = func_800F12D4(*(f32*)&arg0->actorData[3], 8.0f, 7.0f, 0.0f, 1.0f);
            arg0->scale = sp38 * 0.5f + 0.5f;
            func_800EFE50(arg0->position, (f32*)&arg0->actorData[4], (f32*)arg0->actorData, sp38);
            arg0->position[1] += func_80013970(sp38 * 180.0f) * 100.0f;
        }
        if (*(f32*)&arg0->actorData[3] < 1.0f)
        {
            *((u8*)arg0 + 0x9B) = (s32)func_800F12D4(*(f32*)&arg0->actorData[3], 1.0f, 0.0f, 255.0f, 0.0f);
        }
        func_8010C964(arg0);
        func_80800BD8_chfloaty(arg0, 1);
        return;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/floaty/func_808006AC_chfloaty.s")
#else
// NONMATCHING: stack frame 16 bytes larger (slot offsets), jump table label
void func_808006AC_chfloaty(Actor* arg0, s32 arg1)
{
    f32* p;
    f32* q;
    s32 idx;

    switch (arg1)
    {
    case 1:
        func_8010A63C(arg0);
        func_80103140(arg0, 0x923, arg0->unk0->unk16);
        func_80102FDC(arg0, 1.0f);
        func_8010A63C(arg0);
        break;
    case 2:
        flag_setValueTrue(arg0->unk74_7 + 0x320);
        func_8010A624(arg0);
        actor_disableCollision(arg0);
        func_800F77E8(character_getActiveIndex(), D_80800E84_chfloaty[arg0->unk74_7 - 0x32]);
        break;
    case 3:
        func_80104580(arg0);
        arg0->unk50 = 1.5f;
        func_80103140(arg0, 0x924, arg0->unk0->unk16);
        arg0->rotation[1] = func_8010CD28(arg0);
        func_80800BD8_chfloaty(arg0, 0xA);
        arg0->position[1] = func_800C6920(arg0->position, 1000.0f, -1000.0f, 0) + 100.0f;
        break;
    case 4:
        func_80104580(arg0);
        func_8010A624(arg0);
        func_80103140(arg0, 0x924, arg0->unk0->unk16);
        func_80102FDC(arg0, 1.0f);
        arg0->position[1] = func_800C6920(arg0->position, 1000.0f, -1000.0f, 0) + 100.0f;
        break;
    case 5:
        idx = character_getActiveIndex();
        func_800F7C0C(idx, 0x6E, func_80800B68_chfloaty(arg0));
        break;
    case 6:
        func_800CB698(arg0->unk74_7 - 0x25, 5);
        p = (f32*)arg0->actorData;
        ml_vec3f_getVecFromYaw(p, arg0->rotation[1], 300.0f);
        q = arg0->position;
        ml_vec3f_add(p, q);
        *(f32*)&arg0->actorData[1] = func_800C6920(p, 1000.0f, -1000.0f, 0) + 100.0f;
        ml_vec3f_copy((f32*)&arg0->actorData[4], q);
        *(f32*)&arg0->actorData[3] = 8.0f;
        _subaddieDll_entrypoint_4(arg0, 1);
        break;
    }
    func_80102424(arg0, arg1);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/floaty/func_8080090C_chfloaty.s")
#else
// NONMATCHING: the halfword read for the inner switch lands in v1 instead of v0
typedef struct {
    u8 pad[0x78];
    u32 unk78_31_6 : 26;
    u32 unk78_5 : 1;
    u32 unk78_4_0 : 5;
} FloatyLocal;

s32 func_8080090C_chfloaty(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* temp;

    switch (arg1)
    {
    case 0x18:
        if (arg0->unk70_10 != 2)
        {
            func_808006AC_chfloaty(arg0, 2);
        }
        return 1;
    case 0x44:
        func_8080007C_chfloaty(arg0, arg2);
        return 1;
    case 0x3E:
        if (flag_getValue(arg0->unk74_7 + 0x320))
        {
            if (_subaddietaxi_entrypoint_2(arg0, arg0->unk74_7 - 0x25))
            {
                func_808006AC_chfloaty(arg0, 5);
            }
        }
        return 1;
    case 0x1F:
        func_801015D0(arg0);
        switch (arg0->unk70_10)
        {
        case 1:
            func_800DF744(3, 1);
            break;
        case 2:
            func_800DF744(3, 2);
            break;
        }
        return 1;
    case 0x3D:
        temp = func_80108528(0x486, arg0->position, (s32)arg0->rotation[1], &arg0);
        func_808006AC_chfloaty(temp, 3);
        temp->unk74_7 = arg0->unk74_7;
        return 1;
    case 0x95:
        if (_subaddietaxi_entrypoint_13(arg0, arg0->unk74_7 - 0x25, &_chfloaty_entrypoint_0, 1))
        {
            func_80102FDC(arg0, 1.0f);
            if (!flag_getValue(arg0->unk74_7 + 0x320))
            {
                func_808006AC_chfloaty(arg0, 1);
            }
            else
            {
                func_808006AC_chfloaty(arg0, 4);
            }
        }
        else if (((FloatyLocal*)arg0)->unk78_5)
        {
            func_800FFA88(arg0->unk0);
            return 1;
        }
        if (arg0->unk0->unk14 == 0x924)
        {
            func_8010A3E8(arg0, 0.5f);
            *(s16*)((u8*)arg0->unk0 + 0x20) = -0x50;
        }
        return 1;
    }
    return 0;
}
#endif

f32 func_80800B68_chfloaty(Actor* arg0)
{
    s32 idx;

    idx = ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) - 0x32;
    switch (idx)
    {
    case 0:
        return 15.0f;
    case 1:
        return 15.0f;
    case 2:
        return 15.0f;
    default:
        return 1000.0f;
    }
}

void func_80800BD8_chfloaty(Actor* arg0, s32 arg1)
{
    s32 temp;

    if (func_8001210C(1))
    {
        temp = func_800B5BE4(0x1C);
        func_800BABB8(temp, arg0->position, arg0->position, 1.0f, D_80800EA8_chfloaty);
        func_800BA22C(temp, arg1);
    }
    func_80800CA0_chfloaty(arg0);
}

void func_80800C4C_chfloaty(Actor* arg0)
{
    if (arg0->unk64_19)
    {
        func_800FCAE0(0x1C, 0, 0x7D0);
        func_800FCA90(0x1C);
        arg0->unk64_19 = 0;
    }
}

void func_80800CA0_chfloaty(Actor* arg0)
{
    f32 val;

    val = func_8010C710(arg0);
    if (val > 250000.0f)
    {
        if (arg0->unk64_19)
        {
            func_800FCAE0(0x1C, 0, 0x7D0);
            func_800FCA90(0x1C);
            arg0->unk64_19 = 0;
        }
    }
    else if (arg0->unk64_19)
    {
        func_800FCAE0(0x1C, (s32)ml_map_f(val, 0.0f, 250000.0f, 22000.0f, 0), 0x7D0);
    }
    else if (!arg0->unk64_19)
    {
        func_800FC618(0x1C, (s32)ml_map_f(val, 0.0f, 250000.0f, 22000.0f, 0.0f));
        arg0->unk64_19 = 1;
    }
}

extern ActorData D_80800EF0_chfloaty;
ActorData* chfloaty_entrypoint_1()
{
    return &D_80800EF0_chfloaty;
}
