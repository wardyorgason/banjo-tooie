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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/floaty/func_8080090C_chfloaty.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/floaty/func_80800CA0_chfloaty.s")

extern ActorData D_80800EF0_chfloaty;
ActorData* chfloaty_entrypoint_1()
{
    return &D_80800EF0_chfloaty;
}
