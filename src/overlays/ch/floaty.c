#include "common.h"
#include "ch/baddiesetup.h"
#include "su/baddietaxi.h"
#include "core1/1E29B60.h"
#include "core2/1E8F430.h"
#include "core2/1E93440.h"
#include "core2/1EA4CD0.h"
#include "core2/1EB3750.h"
#include "core2/1ECA640.h"
#include "core2/1ED4E30.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE5DF0.h"

extern ActorData D_80800E00_chfloaty;
extern s32 D_80800EA8_chfloaty[];

void func_808006AC_chfloaty(Actor*, s32);
void func_80800CA0_chfloaty(Actor*);

ActorData* chfloaty_entrypoint_0()
{
    return &D_80800E00_chfloaty;
}

s32 func_8080000C_chfloaty(s32 arg0, s32 arg1, s32 arg2)
{
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/floaty/func_80800020_chfloaty.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/floaty/func_80800B68_chfloaty.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/floaty/func_80800C4C_chfloaty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/floaty/func_80800CA0_chfloaty.s")

extern ActorData D_80800EF0_chfloaty;
ActorData* chfloaty_entrypoint_1()
{
    return &D_80800EF0_chfloaty;
}
