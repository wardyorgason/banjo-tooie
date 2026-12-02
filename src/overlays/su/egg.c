#include "common.h"
#include "core2/1EC8070.h"
#include "core2/1EDFED0.h"
#include "core2/1ED8C80.h"
#include "gc/egg.h"
#include "core2/1EE7080.h"

extern s32 D_80800E40_suegg[];
extern s32 D_80800E64_suegg[];

void *suegg_entrypoint_0(void)
{
    return D_80800E40_suegg;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/func_8080000C_suegg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/func_80800064_suegg.s")

void suegg_entrypoint_1(Actor *arg0, f32 arg1)
{
    *(f32 *)actor_getAdditionalMem(arg0, 0) = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/suegg_entrypoint_2.s")

void suegg_entrypoint_3(s32 arg0)
{
    suegg_entrypoint_4(arg0,1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/suegg_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/suegg_entrypoint_5.s")


s32 suegg_entrypoint_6(Unk80132ED0 *arg0, f32 *arg1, s32 *arg2)
{
    Actor *actor;
    u8 *mem;

    actor = func_80106790(arg0);
    mem = actor_getAdditionalMem(actor, 0);
    ml_getdiff_vec3f(arg1, actor->position, (f32 *)actor->actorData);
    *arg2 = _gcegg_entrypoint_0(arg0->unk24_22);
    return *(s16 *)(mem + 0x3A);
}

s32 suegg_entrypoint_7(Unk80132ED0 *arg0)
{
    return *(s16 *)((u8 *)actor_getAdditionalMem(func_80106790(arg0), 0) + 0x3A);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/func_80800390_suegg.s")

void suegg_entrypoint_8(s32 arg0)
{
    suegg_entrypoint_9(arg0,1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/suegg_entrypoint_9.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/suegg_entrypoint_10.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/suegg_entrypoint_11.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/suegg_entrypoint_12.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/suegg_entrypoint_13.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/suegg_entrypoint_14.s")

void suegg_entrypoint_15(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/suegg_entrypoint_16.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/suegg_entrypoint_17.s")

void suegg_entrypoint_18(Actor *arg0, f32 *arg1)
{
    ml_getdiff_vec3f(arg1, arg0->position, (f32 *)arg0->actorData);
}

void suegg_entrypoint_19(Actor *arg0, f32 *arg1)
{
    ml_vec3f_copy(arg1, (f32 *)arg0->actorData);
}

void suegg_entrypoint_20(Actor *arg0, f32 *arg1)
{
    ml_vec3f_copy(arg1, (f32 *)&arg0->actorData[4]);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/suegg_entrypoint_21.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/suegg_entrypoint_22.s")

void suegg_entrypoint_23(Actor *arg0)
{
    func_8010D930(8, 0, arg0->position, D_80800E64_suegg);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/func_80800DC0_suegg.s")
