#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1E9A960.h"
#include "core2/1EA9160.h"
#include "core2/1EDB4D0.h"
#include "core2/1EC8070.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1EB57A0.h"
#include "core2/1EAAD80.h"
#include "core2/1EB5E70.h"
#include "core2/1ED4E30.h"
#include "core2/1EDAEA0.h"
#include "core2/1ED8C80.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/expression.h"
#include "gc/dialogcamera.h"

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

void func_8080003C_chblackeye(Actor* arg0)
{
    f32 delta;

    delta = time_getDelta();
    if (0.0f < *(f32*)&arg0->actorData[3]) {
        *(f32*)&arg0->actorData[3] -= delta;
    } else {
        func_800C4B7C(D_80800EA0_chblackeye[rand_iBounded(0, 5)]);
        func_80800000_chblackeye(arg0, D_80800E68_chblackeye);
        *(f32*)&arg0->actorData[3] = rand_fBounded(2.5f, 5.0f);
    }
    if (0.0f < *(f32*)&arg0->actorData[7]) {
        *(f32*)&arg0->actorData[7] -= delta;
    } else {
        func_80800000_chblackeye(arg0, D_80800E80_chblackeye);
        *(f32*)&arg0->actorData[7] = rand_fBounded(2.5f, 5.0f);
    }
}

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
