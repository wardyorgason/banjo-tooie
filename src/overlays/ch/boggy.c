#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1EB57A0.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDD9C0.h"
#include "gl/cutDll.h"
#include "su/baddiedialog.h"

extern s32 D_80800790_chboggy[];
extern s32 D_808007C8_chboggy[];

void func_80800000_chboggy(Actor* arg0)
{
    arg0->scale = 0.18f;
    if (flag_getValue(0x439) || _glcutDll_entrypoint_20())
    {
        func_80101FDC(arg0, 3);
    }
}

void func_80800054_chboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 sp1C;
    s32 v;

    sp1C = _subaddiedialog_entrypoint_9(arg0, arg1, (s32)D_80800790_chboggy, 7);
    v = _subaddiedialog_entrypoint_9(arg0, arg1, (s32)D_808007C8_chboggy, 7);
    if (sp1C == 1)
    {
        func_80101FDC(arg0, 1);
        flag_setValueTrue(0x447);
    }
    else if (v == 1)
    {
        func_800F82D4(character_getActiveIndex(), 0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/func_808000EC_chboggy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/func_80800220_chboggy.s")

void func_80800504_chboggy(Actor* arg0)
{
    func_801018A4(arg0);
    if (arg0->unk7C_12)
    {
        func_800DBEFC((UNKfunc_800DBEB0_ARG0*)func_80104130(), 4, (f32*)arg0->actorData);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/func_80800554_chboggy.s")

extern ActorData D_80800840_chboggy;
ActorData* chboggy_entrypoint_0()
{
    return &D_80800840_chboggy;
}
void func_80800634_chboggy(Actor* arg0)
{
    arg0->rotation[0] = arg0->unk74_7;
    arg0->rotation[2] = arg0->scale * 100.0f;
    arg0->scale = 2.0f;
}

extern ActorData D_80800888_chboggy;
ActorData* chboggy_entrypoint_1()
{
    return &D_80800888_chboggy;
}
