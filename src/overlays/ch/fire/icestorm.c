#include "ch/fireicestorm.h"

void func_800C3FF0(s32, f32, s32);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);

extern ActorData D_80800EA8_chfireicestorm;
ActorData* chfireicestorm_entrypoint_0()
{
    return &D_80800EA8_chfireicestorm;
}
extern ActorData D_80800EF0_chfireicestorm;
ActorData* chfireicestorm_entrypoint_1()
{
    return &D_80800EF0_chfireicestorm;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_80800018_chfireicestorm.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_808001CC_chfireicestorm.s")

void func_80800360_chfireicestorm(s32 arg0)
{
    flag_setValueFalse(FLAG3_9FB_UNK);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_80800384_chfireicestorm.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_8080048C_chfireicestorm.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_80800558_chfireicestorm.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_80800608_chfireicestorm.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_808007EC_chfireicestorm.s")

void func_80800940_chfireicestorm(s32 arg0)
{
    func_800C3FF0(0x605, 0.8f, 0x7FFF);
    func_800C3FF0(0x604, 1.0f, 0x7FFF);
}

void func_80800980_chfireicestorm(Actor* arg0, u32 arg1, u32 arg2)
{
    s32 sp10;

    if (arg0->unk64_20) {
        sp10 = 0x75;
    } else {
        sp10 = 0x76;
    }
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, NULL, sp10);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_808009C8_chfireicestorm.s")

void func_80800A40_chfireicestorm(Actor* arg0)
{
    arg0->unk58 = 8.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_80800A50_chfireicestorm.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_80800BA4_chfireicestorm.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_80800D0C_chfireicestorm.s")

extern s32 D_80800F94_chfireicestorm;

void func_80800DC8_chfireicestorm(Actor* arg0)
{
    func_800BBCB8(arg0->position, NULL, arg0->scale, 1, &D_80800F94_chfireicestorm);
}

extern s32 D_80800FCC_chfireicestorm;
extern s32 D_80800FFC_chfireicestorm;

void func_80800E08_chfireicestorm(Actor* arg0)
{
    func_800BBCB8(arg0->position, NULL, arg0->scale, 1, &D_80800FCC_chfireicestorm);
    func_800BBCB8(arg0->position, NULL, arg0->scale, 2, &D_80800FFC_chfireicestorm);
}
