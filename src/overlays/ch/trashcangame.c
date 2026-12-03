#include "common.h"

typedef struct {
    s32 unk0;
    s32 pad4[3];
    s32 unk10;
    s32 unk14;
    s32 unk18;
} ChTrashCanGameLocal;

#define LOCAL(a) ((ChTrashCanGameLocal *)&(a)->actorData)

s32 func_80800014_chtrashcangame(Actor *arg0, s32 arg1);
void func_80800098_chtrashcangame(Actor *arg0, s32 arg1, s32 arg2);
void _capod_entrypoint_3(u32);

void func_80800000_chtrashcangame(Actor *arg0) {
    LOCAL(arg0)->unk0 = 0;
    LOCAL(arg0)->unk18 = 0;
    LOCAL(arg0)->unk14 = 0;
    LOCAL(arg0)->unk10 = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_80800014_chtrashcangame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_80800098_chtrashcangame.s")

void func_80800144_chtrashcangame(Actor *arg0, s32 arg1, s32 arg2) {
    func_80800098_chtrashcangame(arg0, arg1, func_80800014_chtrashcangame(arg0, arg1) + arg2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_80800180_chtrashcangame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_808003D0_chtrashcangame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_80800728_chtrashcangame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_8080093C_chtrashcangame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_80800B64_chtrashcangame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_80800BA8_chtrashcangame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_8080134C_chtrashcangame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_80801558_chtrashcangame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_808016B4_chtrashcangame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_80801740_chtrashcangame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_808017F0_chtrashcangame.s")

void func_8080189C_chtrashcangame(Actor *arg0) {
    if (arg0->unk74_7) {
        _capod_entrypoint_3(0);
        arg0->unk74_7 = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_808018E4_chtrashcangame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_808019EC_chtrashcangame.s")

extern ActorData D_808031B4_chtrashcangame;
ActorData* chtrashcangame_entrypoint_0()
{
    return &D_808031B4_chtrashcangame;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_80801CF0_chtrashcangame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_80801D54_chtrashcangame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_80801EE8_chtrashcangame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_808020D8_chtrashcangame.s")

extern ActorData D_808031FC_chtrashcangame;
ActorData* chtrashcangame_entrypoint_1()
{
    return &D_808031FC_chtrashcangame;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_808021BC_chtrashcangame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_8080223C_chtrashcangame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_8080292C_chtrashcangame.s")

extern ActorData D_808033A0_chtrashcangame;
ActorData* chtrashcangame_entrypoint_2()
{
    return &D_808033A0_chtrashcangame;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_80802C40_chtrashcangame.s")

extern ActorData D_808033E8_chtrashcangame;
ActorData* chtrashcangame_entrypoint_3()
{
    return &D_808033E8_chtrashcangame;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_80802CC0_chtrashcangame.s")

extern ActorData D_80803430_chtrashcangame;
ActorData* chtrashcangame_entrypoint_4()
{
    return &D_80803430_chtrashcangame;
}
