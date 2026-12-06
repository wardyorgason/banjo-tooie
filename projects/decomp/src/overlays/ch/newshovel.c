#include "common.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "su/baddieaudioquick.h"
#include "su/baddiejoy.h"
#include "su/baddierouteDll.h"
#include "core2/1E9A960.h"
#include "core2/1EE5DF0.h"
/* core2/1EE4270.h declares func_8010C3A8 as void; this file uses its return value. */
#include "core1/1E2B200.h"
#include "core2/1E97EF0.h"
#include "core2/1EA0210.h"
#include "core2/1EAD6C0.h"
#include "core2/1EB2840.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDDC40.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"
void func_8010AA54(f32[3]);
void func_8010AA78(f32[3]);
void func_8010AA9C(f32[3]);
s32 func_8010B990(Actor*, s32);
s32 func_8010C3A8(Actor*, u32, f32);
#include "core2/1EDC070.h"
#include "core2/1ECD170.h"
#include "core2/1E93440.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} NewShovelMem;

extern s32 D_808010B0_chnewshovel;
extern s32 D_80801064_chnewshovel;
s32 func_80107B70(Actor*, f32*);
extern u32 D_80801008_chnewshovel;
extern u32 D_80801018_chnewshovel;
extern u32 D_80801024_chnewshovel;
s32 _suchase_entrypoint_1(Actor*);
s32 _subaddiejoy_entrypoint_7(Actor*, s32);
s16 func_80800BC0_chnewshovel(Actor*);
s32 func_80800A50_chnewshovel(Actor*);
void func_800F2EA0(u8*, u8*);
void func_800BAB60(s32, void*);
extern ActorData D_80801074_chnewshovel;
extern s32 D_80801034_chnewshovel[];
extern s32 D_8080104C_chnewshovel[];
void func_80800D18_chnewshovel(Actor*);
s32 func_80800930_chnewshovel(Actor*);
void func_80800570_chnewshovel(Actor*);
s32 func_80800610_chnewshovel(Actor*);
s32 func_80800C58_chnewshovel(Actor*);
s32 func_80800B5C_chnewshovel(Actor*);
typedef struct {
    u8 pad0[0x78];
    u32 pad78_3 : 29;
    u32 unk78_2 : 1;
    u32 pad78_0 : 2;
} NewShovelActor78;
s32 func_80800DC8_chnewshovel(Actor*);
extern s32 D_80800FFC_chnewshovel[];
void _suexpression_entrypoint_12(void*, f32, f32);
void _suexpression_entrypoint_14(void*, f32, f32);
void _chskeletonexplode_entrypoint_8(Actor*, s32);
void _subaddiejoy_entrypoint_10(Actor*, f32, f32);
void _suexpression_entrypoint_13(s32, f32*, f32*);
void func_80800CC4_chnewshovel(Actor*);
s32 func_808006B0_chnewshovel(Actor*, s32);

extern ActorData D_80800FB4_chnewshovel;
ActorData* chnewshovel_entrypoint_0()
{
    return &D_80800FB4_chnewshovel;
}
typedef struct {
    u8 pad0[0x24];
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 scale;
    u8 pad3C[0x5C];
    f32 unk98;
} NewShovelActor;

s32 func_808007F8_chnewshovel(Actor*, s32);
void func_8080000C_chnewshovel(Actor* arg0)
{
    void* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddierouteDll_entrypoint_3(arg0, mem, arg0->position);
    func_808007F8_chnewshovel(arg0, 0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newshovel/func_8080004C_chnewshovel.s")
#else
// NONMATCHING: jump table label, 0.9f .rodata label, ?: state selection tail (beqzl vs beqz)
void func_8080004C_chnewshovel(Actor* arg0)
{
    s32 ret;
    NewShovelMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (((NewShovelActor78*)arg0)->unk78_2)
    {
        return;
    }
    _suexpression_entrypoint_10((u32*)_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    ret = func_80800930_chnewshovel(arg0);
    func_80800570_chnewshovel(arg0);
    switch (arg0->unk70_10)
    {
        case 1:
            if (func_80800610_chnewshovel(arg0))
            {
                func_808006B0_chnewshovel(arg0, 2);
            }
            break;
        case 2:
            if (func_80101DDC(arg0))
            {
                func_808006B0_chnewshovel(arg0, func_80800610_chnewshovel(arg0) ? 3 : 1);
            }
            break;
        case 3:
            func_80800BC0_chnewshovel(arg0);
            if (func_80800610_chnewshovel(arg0))
            {
                character_getCoords(func_8010D290(0x10000), (f32*)arg0->actorData);
                if (mem->unkC == 2)
                {
                    func_808006B0_chnewshovel(arg0, func_80800C58_chnewshovel(arg0) ? 4 : 3);
                }
            }
            else if (mem->unkC == 2)
            {
                func_808006B0_chnewshovel(arg0, 6);
            }
            break;
        case 4:
            if (func_80800610_chnewshovel(arg0))
            {
                character_getCoords(func_8010D290(0x10000), (f32*)arg0->actorData);
            }
            if (ret & 8)
            {
                ((NewShovelActor*)arg0)->unk24 = 0.0f;
            }
            if (mem->unkC == 2)
            {
                func_808006B0_chnewshovel(arg0, 5);
            }
            break;
        case 5:
            if (func_80101DDC(arg0))
            {
                s32 st;

                if (func_80800610_chnewshovel(arg0))
                {
                    st = 3;
                }
                else
                {
                    st = func_80800B5C_chnewshovel(arg0) ? 1 : 6;
                }
                func_808006B0_chnewshovel(arg0, st);
            }
            break;
        case 6:
            if (func_80800610_chnewshovel(arg0))
            {
                if (mem->unkC == 2)
                {
                    func_808006B0_chnewshovel(arg0, 3);
                }
            }
            else
            {
                if (func_80800B5C_chnewshovel(arg0))
                {
                    ((NewShovelActor*)arg0)->unk24 *= 0.9f;
                }
                if (mem->unkC == 2)
                {
                    func_808006B0_chnewshovel(arg0, func_80800B5C_chnewshovel(arg0) ? 1 : 6);
                }
            }
            break;
    }
}
#endif

void func_80800310_chnewshovel(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newshovel/func_80800330_chnewshovel.s")
#else
// NONMATCHING: arg2 kept in a2 vs reloaded from stack home, 1.0f built via f0 vs lui, delay slots (bnezl), vec slot offset, jump table label
s32 func_80800330_chnewshovel(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 sp3C;
    f32 sp28[3];
    s32 obj;

    switch (arg1)
    {
        case 0x1F:
            func_801015D0(arg0);
            func_800DF744(3, 1);
            return 1;
        case 0x95:
            sp3C = _suexpression_entrypoint_7(arg0, 1, 0x5A);
            _suexpression_entrypoint_12((void*)sp3C, 70.0f, 10.0f);
            _suexpression_entrypoint_14((void*)sp3C, 1.0f, 1.0f);
            _subaddierouteDll_entrypoint_1(arg0);
            return 1;
        case 0x40:
            _chskeletonexplode_entrypoint_8(arg0, *(s32*)arg2 + 4);
            actor_disableCollision(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800FFC_chnewshovel);
            _subaddiejoy_entrypoint_10(arg0, 1.0f, 0.25f);
            arg0->unk64_24 = 0;
            break;
        case 0xF:
            _chskeletonexplode_entrypoint_3(func_80106790(func_80101080()), 3, 2);
            if (!func_80107070(arg0, 3))
            {
                actor_mark_delete(arg0);
            }
            return 1;
        case 0x8F:
            if (arg2 == 0)
            {
                func_808006B0_chnewshovel(arg0, 1);
                return 1;
            }
            break;
        case 2:
            if (!_subaddieDll_entrypoint_3(arg0))
            {
                if (!func_80107070(arg0, 1))
                {
                    _subaddiefade_entrypoint_3(arg0);
                }
            }
            else
            {
                func_808006B0_chnewshovel(arg0, 6);
            }
            return 1;
        case 0x38:
            return func_80800DC8_chnewshovel(arg0);
        case 0x94:
            obj = _suexpression_entrypoint_20(arg0);
            if (obj == 0)
            {
                return 0;
            }
            ml_vec3f_clear(sp28);
            _suexpression_entrypoint_13(obj, &sp28[1], sp28);
            func_80101010(sp28);
            return 1;
        case 1:
            break;
        default:
            return 0;
    }
    return 1;
}
#endif

void func_80800570_chnewshovel(Actor* arg0)
{
    switch (func_801022E4(arg0))
    {
        case 0x1BB:
            _subaddieaudioquick_entrypoint_4(arg0, arg0->position, &D_80801008_chnewshovel, &D_80801018_chnewshovel);
            if (func_80101E14(arg0, 0.7f))
            {
                func_80800CC4_chnewshovel(arg0);
                func_80800D18_chnewshovel(arg0);
            }
            break;
        case 0x1BA:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80801024_chnewshovel, 0.4f);
            break;
    }
}

s32 func_8010C550(Actor *, u32);

s32 func_80800610_chnewshovel(Actor* arg0)
{
    s32 temp;

    if (arg0->unk64_29)
    {
        return TRUE;
    }
    temp = func_8010D290(0x10000);
    if (temp == -1)
    {
        return FALSE;
    }
    if (!func_800F6478(temp))
    {
        return FALSE;
    }
    if (!func_8010C550(arg0, temp))
    {
        return FALSE;
    }
    if (!_suchase_entrypoint_1(arg0))
    {
        return FALSE;
    }
    return TRUE;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newshovel/func_808006B0_chnewshovel.s")
#else
// NONMATCHING: jump table label/rodata only
s32 func_808006B0_chnewshovel(Actor* arg0, s32 arg1)
{
    NewShovelMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk10 = 0;
    switch (arg1)
    {
        case 1:
            func_80102424(arg0, arg1);
            func_808007F8_chnewshovel(arg0, 0);
            break;
        case 2:
            func_80102424(arg0, arg1);
            break;
        case 3:
            func_80102424(arg0, arg1);
            func_808007F8_chnewshovel(arg0, 1);
            break;
        case 4:
            character_getCoords(func_8010D290(0x10000), (f32*)arg0->actorData);
            func_80102424(arg0, arg1);
            func_808007F8_chnewshovel(arg0, 3);
            break;
        case 5:
            func_80102424(arg0, arg1);
            func_808007F8_chnewshovel(arg0, 0);
            break;
        case 6:
            func_80107B70(arg0, (f32*)arg0->actorData);
            func_80102424(arg0, arg1);
            func_808007F8_chnewshovel(arg0, 1);
            break;
        default:
            func_80102424(arg0, arg1);
            break;
    }
    return 1;
}
#endif

s32 func_808007F8_chnewshovel(Actor* arg0, s32 arg1)
{
    NewShovelMem* mem;
    f32 temp;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1)
    {
        case 0:
            ((NewShovelActor*)arg0)->unk24 = 0.0f;
            ((NewShovelActor*)arg0)->unk2C = 0.0f;
            break;
        case 1:
            temp = ((NewShovelActor*)arg0)->scale * 450.0f;
            ml_vec3f_assign_value(&((NewShovelActor*)arg0)->unk28, 0, temp, 0);
            ((NewShovelActor*)arg0)->unk34 = (-temp - temp) / 0.6f;
            break;
        case 2:
            func_80800D18_chnewshovel(arg0);
            func_80800CC4_chnewshovel(arg0);
            ((NewShovelActor*)arg0)->unk24 = 0.0f;
            ((NewShovelActor*)arg0)->unk2C = 0.0f;
            break;
        case 3:
            temp = ((NewShovelActor*)arg0)->scale * 550.0f;
            ml_vec3f_assign_value(&((NewShovelActor*)arg0)->unk28, 0, temp, 0);
            ((NewShovelActor*)arg0)->unk34 = (-temp - temp) / 0.765f;
            break;
    }
    mem->unkC = arg1;
    return 1;
}

s32 func_80800930_chnewshovel(Actor* arg0)
{
    u8* mem;
    s32 ret;
    s32 state;

    mem = actor_getAdditionalMem(arg0, 0);
    ret = 0;
    state = ((NewShovelMem*)mem)->unkC;
    switch (state)
    {
        case 0:
            break;
        case 1:
            ((NewShovelActor*)arg0)->unk24 =
                func_800F3780(func_80101F24(arg0), D_80801034_chnewshovel, 3) * 550.0f;
            ret = func_80800A50_chnewshovel(arg0);
            if (func_80101DDC(arg0) && (ret & 8))
            {
                func_808007F8_chnewshovel(arg0, 2);
            }
            break;
        case 2:
            break;
        case 3:
            ((NewShovelActor*)arg0)->unk24 =
                func_800F3780(func_80101F24(arg0), D_8080104C_chnewshovel, 3) * 600.0f;
            ret = func_80800A50_chnewshovel(arg0);
            if (func_80101DDC(arg0) && (ret & 8))
            {
                func_808007F8_chnewshovel(arg0, 2);
            }
            break;
    }
    return ret;
}

s32 func_80800A50_chnewshovel(Actor* arg0)
{
    s32 ret;
    void* mem;
    f32 v;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk64_29)
    {
        v = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
        func_80102BF8(arg0, 0.12f, 5.0f, 180.0f);
        ret = func_8010C3A8(arg0, 0x200025, v);
        ret |= func_8010B990(arg0, 0x4004);
    }
    else
    {
        arg0->unk54 = func_80102D78(arg0, (f32*)arg0->actorData);
        _subaddierouteDll_entrypoint_7(arg0, mem, arg0->rotation[1], arg0->unk54, 200.0f, 0x5000);
        func_80102BF8(arg0, 0.12f, 5.0f, 180.0f);
        ret = func_8010B990(arg0, 0x325);
        ret |= func_8010B990(arg0, 0x4004);
    }
    return ret;
}

s32 func_80800B5C_chnewshovel(Actor* arg0)
{
    f32 sp1C[3];

    if (func_80107B70(arg0, sp1C))
    {
        return ml_vec3f_distance_sq(arg0->position, sp1C) < 10000.0f;
    }
    return 0;
}

s16 func_80800BC0_chnewshovel(Actor* arg0)
{
    NewShovelMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (!arg0->unk64_29)
    {
        return 0;
    }
    if ((_subaddiejoy_entrypoint_6(arg0, 0) == 1)
        || (_subaddiejoy_entrypoint_6(arg0, 1) == 1)
        || (_subaddiejoy_entrypoint_7(arg0, 0) == 1))
    {
        mem->unk10 = 1;
    }
    return mem->unk10;
}

s32 func_80800C58_chnewshovel(Actor* arg0)
{
    f32* vec = (f32*)arg0->actorData;

    if (arg0->unk64_29)
    {
        return func_80800BC0_chnewshovel(arg0);
    }
    if (40000.0f < ml_vec3f_distance_sq(arg0->position, vec))
    {
        return FALSE;
    }
    else
    {
        return TRUE;
    }
}

void func_80800CC4_chnewshovel(Actor* arg0)
{
    func_800C4B7C(rand_percentChance(0.5f) ? 0x517 : 0x518);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80801064_chnewshovel);
}

typedef struct {
    u8 unk0[4];
    f32 unk4[3];
} NewShovelD18;

void func_80800D18_chnewshovel(Actor* arg0)
{
    NewShovelD18 sp28;
    s32 obj;

    if (arg0->unk7C_12)
    {
        func_800F2EA0(sp28.unk0, (u8*)arg0 + 0x98);
        sp28.unk0[3] = 0xFF;
        ml_vec3f_copy(sp28.unk4, arg0->position);
        sp28.unk4[1] -= 20.0f;
        obj = func_800B53A4(3);
        func_800BABB8(obj, arg0->position, sp28.unk4, 0.8f, (s32*)&D_80801074_chnewshovel);
        func_800BAB60(obj, sp28.unk0);
        func_800BA22C(obj, 3);
    }
}

void func_80101074(void*);
extern s32 D_808010B0_chnewshovel;
s32 func_80800DC8_chnewshovel(Actor* arg0)
{
    func_80101074(&D_808010B0_chnewshovel);
    return 2;
}
