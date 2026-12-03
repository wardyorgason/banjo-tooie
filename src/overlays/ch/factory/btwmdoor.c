#include "common.h"

#include "core2/1EE5DF0.h"
#include "core2/1EB2840.h"
#include "core2/1ECE0B0.h"
#include "core2/1ECA640.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "su/baddiedialog.h"
#include "su/baddieaudioquick.h"
#include "su/baddieaudioloop.h"
#include "ch/mrtannoy.h"

extern s32 D_80800320_chfactorybtwmdoor;
extern s32 D_8080032C_chfactorybtwmdoor;
extern s32 D_80800338_chfactorybtwmdoor;

typedef struct {
    u8 pad0[0x34];
    f32 unk34;
} BtwmdoorActor;

void func_80800000_chfactorybtwmdoor(Actor* arg0)
{
    ((BtwmdoorActor*)arg0)->unk34 = arg0->position[1];
    if ((func_8010C500(arg0) != 0) && (character_includedInTransformMask(character_getActiveIndex(), ALLOW_WASHINGMACHINE) != 0))
    {
        arg0->unk58 = 3.0f;
    }
    else
    {
        arg0->unk58 = 0.0f;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/btwmdoor/func_80800068_chfactorybtwmdoor.s")

extern ActorData D_80800344_chfactorybtwmdoor;
ActorData* chfactorybtwmdoor_entrypoint_0()
{
    return &D_80800344_chfactorybtwmdoor;
}
