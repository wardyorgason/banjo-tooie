#include "common.h"
#include "ch/baddiesetup.h"
#include "su/baddietaxi.h"
#include "core1/1E29B60.h"
#include "core2/1E8F430.h"
#include "core2/1E93440.h"
#include "core2/1EA4CD0.h"
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/floaty/func_80800118_chfloaty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/floaty/func_808006AC_chfloaty.s")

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
