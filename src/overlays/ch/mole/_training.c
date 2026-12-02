#include "ch/mole_training.h"

void func_80800000_chmole_training(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 0U) != NULL)
    {
        _gcnewoption_entrypoint_6((OptionState*)arg0, 0U);
    }
}

void func_80800034_chmole_training(Actor *arg0, GraphicsBuffers *arg1)
{
    if ((arg0->unk70_10 == 5) || (arg0->unk70_10 == 7) || (arg0->unk70_10 == 6)) {
        _gcnewoption_entrypoint_1(actor_getAdditionalMem(arg0, 0), arg1);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mole/_training/func_80800088_chmole_training.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mole/_training/func_80800270_chmole_training.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mole/_training/func_808003D4_chmole_training.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mole/_training/func_808004D0_chmole_training.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mole/_training/chmole_training_entrypoint_0.s")

void func_808008E4_chmole_training(Actor *arg0, OptionState *arg1, s32 arg2)
{
    s32 i;

    _gcnewoption_entrypoint_32(arg1, (s16)(flag_getValue(0x578) ? 0xF : 0x9E));
    for (i = 0; i < arg2; i++) {
        _gcnewoption_entrypoint_31(arg1, i, (i & 1) ? 0xD : 0xC);
    }
}

extern u32 _chmole_training_entrypoint_0;

void func_80800988_chmole_training(Actor *arg0, u32 arg1, s32 arg2)
{
    OptionState *opt;

    _gcnewoption_entrypoint_4(arg0, 0, &_chmole_training_entrypoint_0, 0, 0x184A);
    opt = actor_getAdditionalMem(arg0, 0);
    _gcnewoption_entrypoint_8(opt, arg1);
    _gcnewoption_entrypoint_9(opt, arg2);
    _gcnewoption_entrypoint_10(opt, 0);
    func_808008E4_chmole_training(arg0, opt, arg2);
    _gcnewoption_entrypoint_14(opt, 0, 1, 3, 4.0f);
    _gcnewoption_entrypoint_11(opt);
    func_80101FDC(arg0, 5);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mole/_training/func_80800A48_chmole_training.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mole/_training/func_80800BA8_chmole_training.s")

void func_80800C28_chmole_training(Actor *arg0)
{
    arg0->unk70_10 = 0xD;
}

void func_80800C3C_chmole_training(Actor *arg0)
{
    arg0->unk54 = (s32)arg0->rotation[1];
    arg0->unk70_10 = 1;
}

void func_80800C70_chmole_training(Actor *arg0)
{
    arg0->unk54 = (s32)arg0->rotation[1];
    _sumole_entrypoint_0(arg0, 1);
}

extern ActorData D_80800F30_chmole_training;
ActorData* chmole_training_entrypoint_1()
{
    return &D_80800F30_chmole_training;
}
