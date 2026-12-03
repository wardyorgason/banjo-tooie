#include "common.h"
#include "core2/1E9A960.h"
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
#include "core2/1EDFED0.h"
#include "su/baddieaudioquick.h"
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
Unk80132ED0* func_800D10D4(s32, s32, f32*, s32, Unk80132ED0*);
f32* _chbounce_entrypoint_9(Actor*);
extern s32 D_80800820_chboggy[];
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

s32 func_808000EC_chboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
        case 0x2E:
            func_80800054_chboggy(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;
        case 0x1F:
            func_800DF3E0();
            func_801015D0(arg0);
            func_800DF744(3, (arg0->unk70_10 == 1) ? 1 : 2);
            break;
        case 0x7D:
            func_80101FDC(arg0, 2);
            break;
        case 0x3D:
            if (arg2 == 0x22B)
            {
                _subaddieaudioquick_entrypoint_2(arg0, (f32*)&arg0->actorData[4], D_80800820_chboggy);
                ((f32*)arg0->actorData)[1] -= 60.0f;
                _chbounce_entrypoint_9(func_80106790(func_800D10D4(0x40, 1, (f32*)arg0->actorData, 0, NULL)))[1] = 0.0f;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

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
