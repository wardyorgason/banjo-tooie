#include "common.h"
#include "core2/1EB3750.h"
#include "su/baddieaudioquick.h"

extern s32 D_80800E10_chblackeye[];
extern s32 D_80800E20_chblackeye[];
extern s32 D_80800E68_chblackeye[];
extern s32 D_80800E80_chblackeye[];
extern s32 D_80800EAC_chblackeye[];
extern s32 D_80800EB8_chblackeye[];
extern s32 D_80800EE0_chblackeye[];
extern s32 D_80800F18_chblackeye[];
extern s32 D_80800F6C_chblackeye[];
extern s16 D_80800EA0_chblackeye[];
extern s32 D_8080102C_chblackeye[];
extern s32 D_8080103C_chblackeye[];

void func_80800000_chblackeye(Actor* arg0, s32* arg1);

void func_80800000_chblackeye(Actor* arg0, s32* arg1)
{
    if (flag_getValue(0) == 0)
    {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, arg1);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/blackeye/func_8080003C_chblackeye.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/blackeye/func_80800128_chblackeye.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/blackeye/func_80800224_chblackeye.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/blackeye/func_80800314_chblackeye.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/blackeye/func_808003C0_chblackeye.s")

void func_80800444_chblackeye(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/blackeye/func_80800478_chblackeye.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/blackeye/func_8080061C_chblackeye.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/blackeye/func_80800774_chblackeye.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/blackeye/func_80800838_chblackeye.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/blackeye/func_80800BC4_chblackeye.s")

extern ActorData D_8080104C_chblackeye;
ActorData* chblackeye_entrypoint_0()
{
    return &D_8080104C_chblackeye;
}
