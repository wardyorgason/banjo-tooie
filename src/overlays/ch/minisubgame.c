#include "common.h"

extern ActorData D_80801424_chminisubgame;
ActorData* chminisubgame_entrypoint_0()
{
    return &D_80801424_chminisubgame;
}
extern ActorData D_8080146C_chminisubgame;
ActorData* chminisubgame_entrypoint_1()
{
    return &D_8080146C_chminisubgame;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800018_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_808000C8_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800430_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800484_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800A64_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800AAC_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800BA8_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800EC8_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80801058_chminisubgame.s")

s32 func_800B53A4(s32);
void func_800BA670(s32, s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void func_800BA22C(s32, s32);
extern s32 D_808014B4_chminisubgame[];

void func_808011DC_chminisubgame(Actor *arg0, s32 arg1, s32 arg2)
{
    s32 v;

    v = func_800B53A4(arg2);
    func_800BA670(v, arg1);
    func_800BABB8(v, arg0->position, arg0->position, arg0->scale, D_808014B4_chminisubgame);
    func_800BA22C(v, arg2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80801248_chminisubgame.s")
