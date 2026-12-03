#include "ch/intro/ticker.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/ticker/func_80800000_chintroticker.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/ticker/func_808000B0_chintroticker.s")

void func_80800188_chintroticker(Actor* actor, s32 arg1)
{
    if ((arg1 == MAP_A1_CS_INTRO) || (arg1 == MAP_18B_CS_STARTUP_INTRO) || (arg1 == MAP_18E_MEANWHILE) || (arg1 == MAP_194_CS_ABOUT_TO_BOB) || (arg1 == MAP_196_CS_GRUNTY_HEAD_PLAYING))
    {
        switch (actor->unk79_4)
        {

        case 1:
            if (controller_getError())
            {
                _chattract_entrypoint_1(3);
                return;
            }
            break;
        case 2:
            flag_setValueTrue(FLAG_578_PROGRESS_BOTTLES_ENERGY_RESTORED);
            return;
        case 3:
            flag_setValueFalse(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED);
            flag_setValueFalse(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY);
            return;
        case 4:
            flag_setValueTrue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED);
            flag_setValueFalse(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY);
            flag_setValueFalse(FLAG_578_PROGRESS_BOTTLES_ENERGY_RESTORED);
            break;
        case 0:
        case 5:
        default:
            return;
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/ticker/func_80800254_chintroticker.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/ticker/func_808002DC_chintroticker.s")

void func_808003BC_chintroticker(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/ticker/func_808003C4_chintroticker.s")

void _glcutDll_entrypoint_14();
void func_808003C4_chintroticker(Actor* actor);

void func_808004A8_chintroticker(Actor* arg0, s32 arg1)
{
    if (func_800A8264() == 0)
    {
        if (arg1 >= 0)
        {
            if (arg0->unk64_20)
            {
                _glcutDll_entrypoint_14(1);
                _glcutDll_entrypoint_24(arg1, -1, -1);
                return;
            }
            func_800A7990(arg1, 0, 1);
            return;
        }
        func_808003C4_chintroticker(arg0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/ticker/func_80800530_chintroticker.s")
#else
// NONMATCHING: only the order of `li a0,28` and `move v0,zero` differs
typedef struct {
    s16 unk0;
    s16 unk1;
} CtickerIntroEntry;

extern CtickerIntroEntry D_808008C4_chintroticker[];

void func_808004A8_chintroticker(Actor* actor, s32 arg1);

void func_80800530_chintroticker(Actor* arg0, s32 arg1)
{
    CtickerIntroEntry* p;
    u32 i;
    s16 v;

    p = D_808008C4_chintroticker;
    i = 0;
    while (i != 0x1C)
    {
        if (arg1 == p->unk0)
        {
            break;
        }
        i++;
        p++;
    }
    while (i < 0x1C)
    {
        v = p->unk1;
        i++;
        if (v < 0)
        {
            func_808004A8_chintroticker(arg0, v);
            break;
        }
        p++;
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/ticker/func_808005AC_chintroticker.s")

extern ActorData D_80800934_chintroticker;
ActorData* chintroticker_entrypoint_0()
{
    return &D_80800934_chintroticker;
}
