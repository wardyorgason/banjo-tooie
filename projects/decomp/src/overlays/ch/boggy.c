#include "common.h"
#include "core2/1E9A960.h"
#include "core2/1EB3750.h"
#include "core2/1E691A0.h"
#include "core2/1EA9160.h"
#include "core2/1EAAD80.h"
#include "core2/1EE1510.h"
#include "su/deflect.h"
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
s32 func_800F640C(s32, s32);
void func_80800554_chboggy(Actor* arg0);
extern u32 D_808006A0_chboggy[];
extern u32 D_808006B0_chboggy[];
extern u32 D_808006B8_chboggy[];
extern u32 D_808006C8_chboggy[];
extern u32 D_808006D8_chboggy[];
extern u32 D_808006E8_chboggy[];
extern u32 D_808006F8_chboggy[];
extern u32 D_80800704_chboggy[];
extern u32 D_80800710_chboggy[];
extern u32 D_80800720_chboggy[];
extern u32 D_80800730_chboggy[];
extern u32 D_80800740_chboggy[];
extern u32 D_8080074C_chboggy[];
extern u32 D_80800760_chboggy[];
extern s32 D_80800800_chboggy[];
extern s32 D_80800810_chboggy[];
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

void func_80800220_chboggy(Actor* arg0)
{
    _sudeflect_entrypoint_0(arg0->position, 175.0f, 175.0f, 0xE);
    func_80800554_chboggy(arg0);
    switch (arg0->unk70_10)
    {
        case 1:
            _subaddieaudioquick_entrypoint_3(arg0, (f32*)&arg0->actorData[4], D_808006A0_chboggy, 0.1298f);
            _subaddieaudioquick_entrypoint_4(arg0, (f32*)&arg0->actorData[4], D_80800704_chboggy, D_80800740_chboggy);
            _subaddieaudioquick_entrypoint_3(arg0, (f32*)&arg0->actorData[4], D_80800710_chboggy, 0.42f);
            _subaddieaudioquick_entrypoint_3(arg0, (f32*)&arg0->actorData[4], D_808006F8_chboggy, 0.58f);
            _subaddieaudioquick_entrypoint_4(arg0, (f32*)&arg0->actorData[4], D_808006C8_chboggy, D_8080074C_chboggy);
            if (flag_getValue(0x447))
            {
                func_800902E4(arg0->position, 400.0f, 0x4D7, &arg0);
                if (func_800F640C(character_getActiveIndex(), 0x4D7) || func_8008FE14() == 0x4D7)
                {
                    if (func_80090818())
                    {
                        func_80090768(arg0->actorData);
                        inventory_showValue(0x51);
                        func_800F8300(character_getActiveIndex(), 2, arg0->position);
                    }
                }
            }
            if (flag_getValue(0x439))
            {
                flag_setValueTrue(0x437);
            }
            _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)D_80800800_chboggy, (s32)D_80800790_chboggy, 7);
            break;
        case 2:
            _subaddieaudioquick_entrypoint_3(arg0, (f32*)&arg0->actorData[4], D_808006B0_chboggy, 0.05f);
            _subaddieaudioquick_entrypoint_4(arg0, (f32*)&arg0->actorData[4], D_808006E8_chboggy, D_80800760_chboggy);
            _subaddieaudioquick_entrypoint_4(arg0, (f32*)&arg0->actorData[4], D_808006B8_chboggy, D_80800730_chboggy);
            if (func_80101E14(arg0, 0.6f) && !collectable_isCollected(0x40, 1) && !collectable_isSpawned(0x40, 1))
            {
                func_80108B04(arg0, 0x22B);
            }
            if (func_80101E14(arg0, 0.99f))
            {
                func_80101FDC(arg0, 3);
            }
            break;
        case 3:
            _subaddieaudioquick_entrypoint_3(arg0, (f32*)&arg0->actorData[4], D_808006D8_chboggy, 0.22f);
            _subaddieaudioquick_entrypoint_4(arg0, (f32*)&arg0->actorData[4], D_808006B8_chboggy, D_80800720_chboggy);
            _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)D_80800810_chboggy, (s32)D_808007C8_chboggy, 7);
            break;
    }
}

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
