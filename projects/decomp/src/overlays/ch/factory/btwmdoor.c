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
    u8 pad0[0x24];
    f32 unk24;
    u8 pad28[0xC];
    f32 unk34;
    u8 pad38[0x20];
    f32 unk58;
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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/btwmdoor/func_80800068_chfactorybtwmdoor.s")
#else
// NONMATCHING: identical instruction text, but branch displacement words differ (block layout)
void func_80800068_chfactorybtwmdoor(Actor* arg0)
{
    BtwmdoorActor* self;
    s32 state;

    self = (BtwmdoorActor*)arg0;
    state = (u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10;
    switch (state)
    {
    case 1:
        if (timer_reachedZero_dupe(&self->unk24) != 0)
        {
            self->unk24 = 0.5f;
            if (func_8010C500(arg0) != 0)
            {
                if (self->unk58 != 3.0f)
                {
                    if (character_includedInTransformMask(character_getActiveIndex(), ALLOW_WASHINGMACHINE) != 0)
                    {
                        if (!arg0->unk74_30)
                        {
                            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1336, 7, arg0->position, 0xA3);
                            arg0->unk74_30 = 1;
                            _chmrtannoy_entrypoint_0();
                        }
                        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800338_chfactorybtwmdoor);
                        func_80101FDC(arg0, 2);
                    }
                    else
                    {
                        if (!arg0->unk74_29)
                        {
                            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1335, 7, arg0->position, 0xA3);
                            arg0->unk74_29 = 1;
                            _chmrtannoy_entrypoint_0();
                        }
                    }
                }
            }
            else
            {
                if ((func_8010C500(arg0) == 0) || (character_includedInTransformMask(character_getActiveIndex(), ALLOW_WASHINGMACHINE) == 0))
                {
                    if (self->unk58 != 0.0f)
                    {
                        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800338_chfactorybtwmdoor);
                        func_80101FDC(arg0, 3);
                    }
                }
            }
        }
        break;
    case 2:
        if (timer_reachedValueInc(&self->unk58, 3.0f) != 0)
        {
            self->unk24 = 0.5f;
            _subaddieaudioloop_entrypoint_2(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_8080032C_chfactorybtwmdoor);
            func_80101FDC(arg0, 1);
        }
        else
        {
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, (u32*)&D_80800320_chfactorybtwmdoor);
        }
        break;
    case 3:
        if (timer_reachedZero_dupe(&self->unk58) != 0)
        {
            self->unk24 = 0.5f;
            _subaddieaudioloop_entrypoint_2(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_8080032C_chfactorybtwmdoor);
            func_80101FDC(arg0, 1);
        }
        else
        {
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, (u32*)&D_80800320_chfactorybtwmdoor);
        }
        break;
    }

    arg0->position[1] = ml_map_f(self->unk58, 0.0f, 3.0f, 0.0f, func_80103EF4(arg0)) + self->unk34;
}
#endif

extern ActorData D_80800344_chfactorybtwmdoor;
ActorData* chfactorybtwmdoor_entrypoint_0()
{
    return &D_80800344_chfactorybtwmdoor;
}
