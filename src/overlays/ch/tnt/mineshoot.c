#include "common.h"

void *actor_getAdditionalMem(Actor *, u32);
extern s32 D_80802590_chtntmineshoot;
extern s32 D_8080259C_chtntmineshoot;
void func_800C4AF0(f32 *, void *);
void func_80800000_chtntmineshoot(Actor *arg0)
{
    func_800C4AF0(arg0->position, &D_80802590_chtntmineshoot);
    func_800C4AF0(arg0->position, &D_8080259C_chtntmineshoot);
}

extern s32 D_808025A8_chtntmineshoot;
s32 func_800BBCB8(f32 *, f32 *, f32, s32, s32 *);
void func_8080003C_chtntmineshoot(Actor *arg0)
{
    func_800BBCB8(arg0->position, 0, 1.0f, 4, &D_808025A8_chtntmineshoot);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80800078_chtntmineshoot.s")

void _subaddieaudioloop_entrypoint_4(Actor *, f32 *, u32, u32 *);
extern u32 D_808025DC_chtntmineshoot;
void func_80800150_chtntmineshoot(Actor *arg0)
{
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, &D_808025DC_chtntmineshoot);
    arg0->unk5F = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80800188_chtntmineshoot.s")

void func_80800BCC_chtntmineshoot(Actor *);
void func_80800440_chtntmineshoot(Actor *, s32);
void _subaddierouteDll_entrypoint_3(Actor *, void *, f32 *);
void func_80800228_chtntmineshoot(Actor *arg0)
{
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    func_80800BCC_chtntmineshoot(arg0);
    func_80800440_chtntmineshoot(arg0, 0);
    _subaddierouteDll_entrypoint_3(arg0, p + 0x18, arg0->position);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80800280_chtntmineshoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80800440_chtntmineshoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_808004BC_chtntmineshoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_808005AC_chtntmineshoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_808006D0_chtntmineshoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80800830_chtntmineshoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80800A1C_chtntmineshoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80800AD0_chtntmineshoot.s")

void func_80800BCC_chtntmineshoot(Actor *arg0)
{
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    p[1] = 0;
    p[4] = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80800BF4_chtntmineshoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80800C90_chtntmineshoot.s")

extern ActorData D_80802690_chtntmineshoot;
ActorData* chtntmineshoot_entrypoint_0()
{
    return &D_80802690_chtntmineshoot;
}
u8 func_800C2E04(void);
void func_800C330C(u8, s32);
s32 func_800C431C(u8, s32);
void _susubgame_entrypoint_11(s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80800E10_chtntmineshoot.s")
#else
// NONMATCHING: register allocation of the additional-mem pointer only
void func_80800E10_chtntmineshoot(Actor *arg0)
{
    u32 v;
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    v = func_800C2E04();
    p[0xC] = v;
    func_800C330C(v, 3);
    func_800C431C(p[0xC], 0);
    _susubgame_entrypoint_11(0);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80800E64_chtntmineshoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80801128_chtntmineshoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_808011D4_chtntmineshoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80801318_chtntmineshoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_8080146C_chtntmineshoot.s")

s32 func_800D284C(s32);
s32 func_800C2FDC(u8);
void func_80801604_chtntmineshoot(Actor *arg0)
{
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    _susubgame_entrypoint_11(0);
    func_800D284C(0x102);
    if (p[0xC] != 0)
    {
        func_800C2FDC(p[0xC]);
        p[0xC] = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80801658_chtntmineshoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80801714_chtntmineshoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80801974_chtntmineshoot.s")

s16 func_800D211C(s32);
s32 func_80801A18_chtntmineshoot(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0xFB3)
    {
        return func_800D211C(0x95);
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80801A54_chtntmineshoot.s")

extern ActorData D_808026D8_chtntmineshoot;
ActorData* chtntmineshoot_entrypoint_1()
{
    return &D_808026D8_chtntmineshoot;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80801BA0_chtntmineshoot.s")

void func_80801C10_chtntmineshoot(s32 arg0) 
{
}
void func_80801C18_chtntmineshoot(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80801C20_chtntmineshoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80801D6C_chtntmineshoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80801DEC_chtntmineshoot.s")

extern ActorData D_80802774_chtntmineshoot;
ActorData* chtntmineshoot_entrypoint_2()
{
    return &D_80802774_chtntmineshoot;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80801F90_chtntmineshoot.s")

void func_80802140_chtntmineshoot(s32 arg0) 
{
}
void func_800DF5D8(u32, u32, u32, s32);
void func_80101870(Actor *, void *);
void func_80802320_chtntmineshoot(Actor *);
void func_80802148_chtntmineshoot(Actor *arg0, void *arg1)
{
    func_800DF5D8(arg0->unk98, arg0->unk99, arg0->unk9A, arg0->alpha);
    func_80101870(arg0, arg1);
    func_80802320_chtntmineshoot(arg0);
}

s32 func_808021C4_chtntmineshoot(Actor *);
void func_808022A8_chtntmineshoot(Actor *, s32);
void func_80802198_chtntmineshoot(Actor *arg0)
{
    func_808022A8_chtntmineshoot(arg0, func_808021C4_chtntmineshoot(arg0));
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_808021C4_chtntmineshoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_808022A8_chtntmineshoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80802320_chtntmineshoot.s")

extern ActorData D_808028E4_chtntmineshoot;
ActorData* chtntmineshoot_entrypoint_3()
{
    return &D_808028E4_chtntmineshoot;
}
