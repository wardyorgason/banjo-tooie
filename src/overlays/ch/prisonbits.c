#include "common.h"

void func_8080003C_chprisonbits();
void func_80800344_chprisonbits(Actor* arg0);
void func_80800DAC_chprisonbits(Actor* arg0);

s32 flag_getValue();
void flag_setValueTrue();
void _chswitch_entrypoint_7();
void _chswitch_entrypoint_10();
Actor* _subaddiefind_entrypoint_2(s32, s32);
void _suexpression_entrypoint_8(Actor*, u32);
void _susubgame_entrypoint_0(Actor*, void*, s32);
void _susubgame_entrypoint_4(Actor*, void*);
void _susubgame_entrypoint_5(Actor*, s32, s32, s32, s32);
void _susubgame_entrypoint_6(Actor*, void*, s32, s32, s32);
void _susubgame_entrypoint_12(s32, s32*);
void _chdoormake_entrypoint_0(Actor*, f32, u32, s32);
void _chdoormake_entrypoint_5(Actor*, f32);
void _chdoormake_entrypoint_8(Actor*, u32);
void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);
void func_80102424(Actor*, s32);
void* actor_getAdditionalMem(Actor*, u32);
void func_800CD08C(s32, f32*);
void actor_mark_delete(Actor*);
void func_80105834(Actor*);
s32 func_80105A5C(Actor*);
s32 _subaddiedialog_entrypoint_7(Actor*, s32, s32*);
void _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
void _subaddieaudioquick_entrypoint_4(Actor*, f32*, u32*, u32*);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
void* _gccubesearch_entrypoint_0(s32, Actor*);
void _gspropctrl_entrypoint_11(void*, f32*);
void _glcutDll_entrypoint_17();
s32 _glcutDll_entrypoint_20();
s32 map_getCurrent();
s32 event_sendToActorsOfType(s32, s32, s32);

extern s32 D_80801100_chprisonbits;
extern s32 D_8080111C_chprisonbits;
extern s32 D_8080112C_chprisonbits;
extern s32 D_80801138_chprisonbits;
extern s32 D_80801144_chprisonbits;
extern s32 D_80801098_chprisonbits;


extern ActorData D_80800F78_chprisonbits;
ActorData* chprisonbits_entrypoint_0()
{
    return &D_80800F78_chprisonbits;
}
extern ActorData D_80800FC0_chprisonbits;
ActorData* chprisonbits_entrypoint_1()
{
    return &D_80800FC0_chprisonbits;
}
extern ActorData D_80801008_chprisonbits;
ActorData* chprisonbits_entrypoint_2()
{
    return &D_80801008_chprisonbits;
}
extern ActorData D_80801050_chprisonbits;
ActorData* chprisonbits_entrypoint_3()
{
    return &D_80801050_chprisonbits;
}
extern ActorData D_808010A8_chprisonbits;
ActorData* chprisonbits_entrypoint_4()
{
    return &D_808010A8_chprisonbits;
}
void func_8080003C_chprisonbits()
{
    _chswitch_entrypoint_7();
}

void func_8080005C_chprisonbits(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* actor;

    actor = _subaddiefind_entrypoint_2(0x120, 0);
    arg0->position[0] = actor->position[0] + arg2;
    arg0->position[2] = actor->position[2];
    func_8080003C_chprisonbits(arg0, arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_808000C0_chprisonbits.s")

void func_808001E0_chprisonbits(s32 arg0)
{
    func_8080003C_chprisonbits(arg0,1);
}

void func_80800200_chprisonbits(Actor* arg0)
{
    func_8080005C_chprisonbits(arg0, 2, 0xAF);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_80800224_chprisonbits.s")

void func_80800280_chprisonbits()
{
    flag_getValue();
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_808002A0_chprisonbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_80800344_chprisonbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_8080044C_chprisonbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_80800518_chprisonbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_8080090C_chprisonbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_80800970_chprisonbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_808009C4_chprisonbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_80800BB4_chprisonbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_80800C18_chprisonbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_80800C84_chprisonbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_80800CC4_chprisonbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_80800DAC_chprisonbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_80800DFC_chprisonbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/chprisonbits_entrypoint_5.s")
