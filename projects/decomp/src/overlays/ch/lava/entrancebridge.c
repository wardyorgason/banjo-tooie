#include "common.h"
#include "gameflags.h"
#include "core2/1EDB4D0.h"

void func_80800000_chlavaentrancebridge(Actor* arg0)
{
    arg0->unk58 = -2750.0f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/entrancebridge/func_80800010_chlavaentrancebridge.s")
#else
// NONMATCHING: block layout reversed (beq vs bne, case bodies emitted after all compares)
s32 func_80800010_chlavaentrancebridge(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x60)
    {
        func_80101FDC(arg0, 2);
        return 1;
    }
    if (arg1 == 0x95)
    {
        if (flag_getValue(FLAG_391_PROGRESS_IoH_HFP_BRIDGE_EXTENDED) != 0)
        {
            func_80101FDC(arg0, 4);
        }
        return 1;
    }
    return 0;
}
#endif

#include "core2/1EB2840.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"

extern void* _idworld_entrypoint_3(s32);
extern void func_800EDCEC(void*, f32);
extern s32 func_800E15CC(s32, f32, f32);
extern void func_80018820(s32, f32, f32);
extern u32 D_80800220_chlavaentrancebridge[2];
extern u32 D_80800228_chlavaentrancebridge[2];

void func_8080008C_chlavaentrancebridge(Actor* arg0)
{
    void* sp34;
    void* sp30;
    f32 f0;

    sp34 = _idworld_entrypoint_3(0x190);
    sp30 = _idworld_entrypoint_3(0x191);
    f0 = -2750.0f;
    switch (arg0->unk70_10) {
        case 2:
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800220_chlavaentrancebridge);
            arg0->unk58 += 450.0f * time_getDelta();
            if (arg0->unk58 >= 0.0f) {
                arg0->unk58 = 0.0f;
                func_80101FDC(arg0, 4);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, (s32*)D_80800228_chlavaentrancebridge);
                func_800E15CC(0, 20.0f, 0.85f);
                func_80018820(0, 1.0f, 0.4f);
            }
            f0 = arg0->unk58;
            break;
        case 4:
            f0 = 0.0f;
            break;
    }
    if (sp34 != NULL) {
        func_800EDCEC(sp34, f0);
    }
    if (sp30 != NULL) {
        func_800EDCEC(sp30, (f0 >= -1350.0f) ? f0 : -1350.0f);
    }
}

extern ActorData D_80800230_chlavaentrancebridge;
ActorData* chlavaentrancebridge_entrypoint_0()
{
    return &D_80800230_chlavaentrancebridge;
}
