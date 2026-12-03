#include "common.h"
#include "core2/1E9A960.h"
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
extern s16 D_80800830_chboggy[];
void* _idworld_entrypoint_0(s32);
f32 _idglowa_entrypoint_1(void*);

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

void func_80800554_chboggy(Actor* arg0)
{
    s32 v;
    void* w;
    u8 id;

    w = _idworld_entrypoint_0(0x35C);
    if (w != NULL)
    {
        v = _idglowa_entrypoint_1(w) * 32.0f;
        if (v == 0x13)
        {
            flag_setValueTrue(0xA2E);
        }
        if (v == 0x12 && flag_getValue(0xA2E))
        {
            id = func_800C4350(0, NULL, D_80800830_chboggy);
            func_800C36F4(id, 1);
            func_800C3A40(id, 1.0f, 1.4f, 1.0f);
            func_800C3BDC(id);
            flag_setValueFalse(0xA2E);
        }
    }
}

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
