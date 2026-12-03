#include "common.h"

extern ActorData D_80802EB4_changlerboss;
ActorData* changlerboss_entrypoint_0()
{
    return &D_80802EB4_changlerboss;
}
extern ActorData D_80802EFC_changlerboss;
ActorData* changlerboss_entrypoint_1()
{
    return &D_80802EFC_changlerboss;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80800018_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_808002E0_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80800B7C_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80800F14_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80800FEC_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80801070_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_808012E0_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_808015F4_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_808016A8_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_8080170C_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_808018E8_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80801948_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80801A10_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80801AF0_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80801BC8_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80801C50_changlerboss.s")

extern s32 func_8001210C(s32);
extern void func_80108B04(Actor*, u32);

void func_80801CD8_changlerboss(Actor *arg0)
{
    if (func_8001210C(3) == 0) {
        func_80108B04(arg0, 2);
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80801D0C_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80801DA0_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80801E3C_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80801F54_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80802108_changlerboss.s")

extern void func_80802210_changlerboss(Actor *, s32, s32, s32);

void func_808021E4_changlerboss(Actor *arg0, s32 arg1, s32 arg2)
{
    func_80802210_changlerboss(arg0, arg0->unk0, arg1, arg2);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80802210_changlerboss.s")

extern void* actor_getAdditionalMem(Actor*, u32);
extern void _capod_entrypoint_14(void);

void func_80802288_changlerboss(Actor *arg0)
{
    u8 *temp;

    temp = actor_getAdditionalMem(arg0, 0);
    if (temp[0x12B] != 0) {
        _capod_entrypoint_14();
        temp[0x12B] = 0;
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_808022C4_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80802340_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80802430_changlerboss.s")

extern s32 func_8010D290(s32);
extern u32 character_getActiveIndex(void);

s32 func_808025AC_changlerboss(Actor *arg0)
{
    s32 ret;

    ret = func_8010D290(0x400);
    if (ret == -1) {
        ret = character_getActiveIndex();
    }
    return ret;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_808025EC_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80802680_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_808027F8_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80802844_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80802888_changlerboss.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80802A90_changlerboss.s")
