#include "common.h"

extern ActorData D_80800648_chloggo;
ActorData* chloggo_entrypoint_0()
{
    return &D_80800648_chloggo;
}
extern ActorData D_80800690_chloggo;
ActorData* chloggo_entrypoint_1()
{
    return &D_80800690_chloggo;
}
extern s32 _glcutDll_entrypoint_20();
extern Prop* _gccubesearch_entrypoint_0(s32, Actor*);
extern void ml_vec3s_to_vec3f(f32*, s16*);
extern void func_80102424(Actor*, s32);
extern s32 collectable_isSpawned(s32, s32);
extern s32 actor_disableCollision(Actor*);
extern s32 actor_setCollision(Actor*, s32);
extern s32 flag_getValue(s32);

void func_80800018_chloggo(Actor* arg0)
{
    Prop* prop;

    prop = _gccubesearch_entrypoint_0(0x201, arg0);
    ml_vec3s_to_vec3f((f32*)((u8*)arg0 + 0x18), prop->position);
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 4);
    } else if (collectable_isSpawned(0x10, 4)) {
        actor_disableCollision(arg0);
    } else {
        actor_setCollision(arg0, flag_getValue(0x169));
    }
}

extern s32 func_800F52B8(s32, Unk80132ED0*);
extern s32 _subaddiedialog_entrypoint_8(Actor*, f32*, s32, s32, s32);
extern u32 D_808006D8_chloggo;
extern u32 D_80800610_chloggo;
extern u32 D_808005E0_chloggo;
extern u32 character_getActiveIndex(void);
void func_80800460_chloggo(Actor*);
void func_80800398_chloggo(Actor*);

void func_808000AC_chloggo(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
    case 1:
        func_80800460_chloggo(arg0);
        if (collectable_isSpawned(0x10, 4)) {
            _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_808006D8_chloggo, (s32)&D_80800610_chloggo, 2);
        } else {
            _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_808006D8_chloggo, (s32)&D_808005E0_chloggo, 6);
        }
        break;
    case 2:
    case 4:
        func_80800460_chloggo(arg0);
        break;
    case 3:
        if (func_800F52B8(character_getActiveIndex(), arg0->unk0) != 0xB) {
            func_80800398_chloggo(arg0);
        }
        break;
    }
    arg0->unk94_30 = 0;
}

extern void collectable_spawnItem(u32, s32, f32*, u32, Unk80132ED0*);
extern void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
extern s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, s32, s32, f32*, s32);
extern void _capod_entrypoint_14(void);
extern void _capod_entrypoint_13(Unk80132ED0*, s32, s32, s32);
extern s32 _subaddiedialog_entrypoint_9(Actor*, s32, s32, s32);
extern s32 actor_enableCollision(Actor*);
extern u32 D_808006E8_chloggo;

s32 func_808001B8_chloggo(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x2E:
        switch (*(s16*)&arg2)
        {
        case 0x1343:
        case 0x1380:
            collectable_spawnItem(0x10, 4, (f32*)((u8*)arg0 + 0x18), 1, 0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, (s32*)&D_808006E8_chloggo);
            _capod_entrypoint_14();
            _capod_entrypoint_13(arg0->unk0, 0, 6, 0x2030);
            return 1;
        case 0x1367:
            _capod_entrypoint_14();
            func_80102424(arg0, 1);
            return 1;
        }
        if (_subaddiedialog_entrypoint_9(arg0, *(s16*)&arg2, (s32)&D_808005E0_chloggo, 6) == 1) {
            actor_enableCollision(arg0);
        }
        func_80102424(arg0, 1);
        return 1;
    case 0x3E:
        if ((*(Unk80132ED0**)&arg2)->unk18_16) {
            return 0;
        }
        if (func_800F52B8((*(Unk80132ED0**)&arg2)->unk18_5, arg0->unk0) == 0xB && arg0->unk70_10 != 3) {
            func_80102424(arg0, 3);
        }
        break;
    case 0x40:
        func_80800398_chloggo(arg0);
        return 1;
    case 0xB:
        if (*(s32*)&arg2 == 6) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1367, 6, arg0->position, 0xAD);
        }
        return 3;
    case 0x91:
        arg0->unk94_30 = 1;
        break;
    default:
        return 0;
    }
    return 1;
}

extern void ml_vec3f_copy(f32*, f32*);
extern void ml_translateAngleDist(f32*, f32, f32);
extern void func_800F77E8(u32, f32*);
extern s32 character_includedInTransformMask(s32, s32);
extern void _capod_entrypoint_13(Unk80132ED0*, s32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/loggo/func_80800398_chloggo.s")
#else
// NONMATCHING: frame 72 vs 64 and sp2C/sp28 spill slots 0x40/0x2C vs 0x2C/0x28
void func_80800398_chloggo(Actor* arg0)
{
    f32* sp28;
    u32 sp2C;
    f32 sp34[3];
    s32 temp_v1;

    sp2C = character_getActiveIndex();
    sp28 = arg0->position;
    ml_vec3f_copy(sp34, arg0->position);
    ml_translateAngleDist(sp34, arg0->rotation[1] - 40.0f, 200.0f);
    func_800F77E8(sp2C, sp34);
    if (character_includedInTransformMask(sp2C, 0x201)) {
        temp_v1 = 0x1343;
    } else {
        temp_v1 = 0x1380;
    }
    _subaddiedialog_entrypoint_11(arg0->unk0, temp_v1, 6, sp28, 0xAD);
    func_80102424(arg0, 2);
    actor_disableCollision(arg0);
    _capod_entrypoint_13(arg0->unk0, 0, 3, 0x30);
}
#endif

extern s32 _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
extern u32 D_808006F8_chloggo;
extern u32 D_80800710_chloggo;
extern u32 D_80800728_chloggo;
extern u32 D_80800740_chloggo;

void func_80800460_chloggo(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_808006F8_chloggo, 0.09f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800740_chloggo, 0.16f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800710_chloggo, 0.22f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800728_chloggo, 0.6f);
}

extern void actor_mark_delete(Actor*);

void func_808004F8_chloggo(Actor* arg0)
{
    if (_glcutDll_entrypoint_20()) {
        actor_mark_delete(arg0);
    }
}

extern void _chexploder_entrypoint_3(void*, void*, u32);
extern void flag_setValueTrue(s32);
extern void* func_80101080(void);
extern Actor* func_80106790(void*);
extern void _chexploder_entrypoint_13(s32, u32);

s32 func_80800528_chloggo(Actor* arg0, s32 arg1, f32 arg2)
{
    f32 sp24[3];

    switch (arg1)
    {
    case 0x40:
        ml_vec3f_copy(sp24, arg0->position);
        ml_translateAngleDist(sp24, arg0->rotation[1], -200.0f);
        _chexploder_entrypoint_3(arg0, sp24, 0xF);
        flag_setValueTrue(0x181);
        break;
    case 0x90:
        _chexploder_entrypoint_13((s32)func_80106790(func_80101080()), 1);
        break;
    default:
        return 0;
    }
    return 1;
}
