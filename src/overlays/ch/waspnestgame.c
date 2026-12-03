#include "common.h"

typedef struct {
    /* 0x00 */ s32 pad0[3];
    /* 0x0C */ s32 unk24;
    /* 0x10 */ s32 pad10[3];
    /* 0x1C */ s32 unk34;
} WaspLocal;

#define WASP_LOCAL(a) ((WaspLocal *)&(a)->actorData)

Actor *func_80106790(Unk80132ED0 *);
void func_8010DCB4(s32);

extern ActorData D_80801F80_chwaspnestgame;
ActorData* chwaspnestgame_entrypoint_0()
{
    return &D_80801F80_chwaspnestgame;
}
extern ActorData D_80801FC8_chwaspnestgame;
ActorData* chwaspnestgame_entrypoint_1()
{
    return &D_80801FC8_chwaspnestgame;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80800018_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_808002EC_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80800400_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_8080047C_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80800724_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80800AF8_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80800B80_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80800C00_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80800C7C_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80800D7C_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80800DE4_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80800EB8_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80800F98_chwaspnestgame.s")

void func_80801260_chwaspnestgame(Unk80132ED0 *arg0, s32 arg1) {
    Actor *actor = func_80106790(arg0);

    WASP_LOCAL(actor)->unk24 += arg1;
    WASP_LOCAL(actor)->unk34--;
}

void func_8080129C_chwaspnestgame(Unk80132ED0 *arg0) {
    Actor *actor = func_80106790(arg0);

    WASP_LOCAL(actor)->unk34--;
}

void func_808012C8_chwaspnestgame(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_808012D0_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80801324_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80801364_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_808014BC_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80801590_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_808017DC_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80801880_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80801954_chwaspnestgame.s")

void func_808019D4_chwaspnestgame(Actor *arg0) {
    if (arg0->unk70_10 == 2 || arg0->unk70_10 == 5) {
        func_8010DCB4(10);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80801A10_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80801B9C_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80801CE4_chwaspnestgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80801D28_chwaspnestgame.s")
