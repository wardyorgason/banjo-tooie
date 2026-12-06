#include "common.h"
#include "ca/pod.h"
#include "ch/switch.h"
#include "core2/1E97EF0.h"
#include "core2/1E9A960.h"
#include "core2/1EB2840.h"
#include "core2/1ECA640.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDDC40.h"
#include "core2/1EE27C0.h"
#include "id/wibble.h"
#include "id/world.h"
#include "id/worldmake.h"
#include "gl/cutDll.h"
#include "gl/id.h"
#include "core2/1EC8070.h"
#include "core2/1EA5180.h"
#include "gc/cubesearch.h"

typedef struct {
    u8 pad0[2];
    s16 unk2;
    u8 pad4[12];
} ToxicEntry;

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
} ToxMem;

void func_80800270_chfactorytoxicpools(Actor*);
void func_808004A4_chfactorytoxicpools(Actor*);
extern void _chfactorytoxicpools_entrypoint_3();
void func_80800898_chfactorytoxicpools(Actor*);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
extern s32 D_80800A38_chfactorytoxicpools[];
extern s32 D_80800A74_chfactorytoxicpools[];
extern s32 D_80800AB0_chfactorytoxicpools[];
extern f32 D_80800AC8_chfactorytoxicpools[];

extern f32 D_80800A18_chfactorytoxicpools[];

extern ActorData D_80800940_chfactorytoxicpools;
ActorData* chfactorytoxicpools_entrypoint_0()
{
    return &D_80800940_chfactorytoxicpools;
}
extern ActorData D_80800988_chfactorytoxicpools;
ActorData* chfactorytoxicpools_entrypoint_1()
{
    return &D_80800988_chfactorytoxicpools;
}
extern ActorData D_808009D0_chfactorytoxicpools;
ActorData* chfactorytoxicpools_entrypoint_2()
{
    return &D_808009D0_chfactorytoxicpools;
}
void func_80800024_chfactorytoxicpools(Actor* arg0)
{
    ToxMem* p;
    s32 f;

    p = actor_getAdditionalMem(arg0, 1);
    f = flag_getValue(0x18E);
    if (_chswitch_entrypoint_7(arg0, 0x18E)) {
        func_80103110(arg0, 0);
    }
    p->unk4 = 8.0f;
    if (f) {
        p->unk0 = 0x384;
    } else {
        p->unk0 = 0;
    }
    if (f) {
        p->unk2 = 2;
    } else {
        p->unk2 = 0;
    }
    if (f) {
        actor_disableCollision(arg0);
    }
}

void func_808000D0_chfactorytoxicpools(Actor* arg0)
{
    ToxMem* p;
    s32 r;

    p = actor_getAdditionalMem(arg0, 1);
    switch (p->unk2) {
    case 0:
        _chswitch_entrypoint_6(arg0);
        break;
    case 1:
        r = timer_reachedZero(&p->unk4);
        p->unk0 = func_800F12D4(p->unk4, 0.0f, 8.0f, 900.0f, 0.0f);
        if (r) {
            p->unk2 = 2;
            func_80103110(arg0, 0);
        }
        break;
    }
    func_80800270_chfactorytoxicpools(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxicpools/func_80800190_chfactorytoxicpools.s")
#else
// NONMATCHING: only the epilogue differs (original reloads $ra twice with a branch between; ours shares one epilogue)
s32 func_80800190_chfactorytoxicpools(Actor* arg0, s32 arg1, s32 arg2)
{
    ToxMem* p;

    switch (arg1) {
    case 7:
        p = actor_getAdditionalMem(arg0, 1);
        func_80103110(arg0, 1);
        actor_disableCollision(arg0);
        p->unk2 = 1;
        _capod_entrypoint_13(arg0->unk0, 0, 0, 0x10);
        func_800C4AF0(arg0->position, D_80800A18_chfactorytoxicpools);
        return 1;
    case 0x95:
        _idworldmake_entrypoint_1(func_800BEA88(1), 0x659, 1, 1);
        func_80800270_chfactorytoxicpools(arg0);
        break;
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}
#endif

void func_80800270_chfactorytoxicpools(Actor* arg0)
{
    s16* p;

    p = actor_getAdditionalMem(arg0, 1);
    _idwibble_entrypoint_5(_idworld_entrypoint_4(func_800BEA88(1), 1), p[0]);
}

void func_808002B8_chfactorytoxicpools(Actor* arg0)
{
    ToxMem* p;
    s32 f;

    p = actor_getAdditionalMem(arg0, 1);
    f = flag_getValue(0x166);
    _chswitch_entrypoint_14(arg0, 0x166);
    p->unk4 = 1.0f;
    if (f) {
        p->unk2 = 2;
    } else {
        p->unk2 = 0;
    }
    if (f) {
        actor_disableCollision(arg0);
    }
    func_80105010(arg0);
}

void func_80800338_chfactorytoxicpools(Actor* arg0)
{
    ToxMem* p;

    p = actor_getAdditionalMem(arg0, 1);
    switch (p->unk2) {
    case 0:
        _chswitch_entrypoint_13(arg0);
        break;
    case 1:
        if (timer_reachedZero(&p->unk4)) {
            func_80103110(arg0, 0);
            p->unk2 = 2;
            func_800F82D4(character_getActiveIndex(), 0);
            _capod_entrypoint_13(arg0->unk0, 0, 0x12, 0x2030);
        }
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxicpools/func_808003DC_chfactorytoxicpools.s")
#else
// NONMATCHING: arg0 kept in $s0 by the original (frame 40, move a0,s0) vs our stack slot (frame 32, lw a0)
s32 func_808003DC_chfactorytoxicpools(Actor* arg0, s32 arg1, s32 arg2)
{
    ToxMem* p;

    switch (arg1) {
    case 0x95:
        func_808004A4_chfactorytoxicpools(arg0);
        return 1;
    case 7:
        p = actor_getAdditionalMem(arg0, 1);
        func_80103110(arg0, 1);
        actor_disableCollision(arg0);
        p->unk2 = 1;
        func_800F8300(character_getActiveIndex(), 2, arg0->position);
        return 1;
    case 0xB:
        _capod_entrypoint_14();
        _glcutDll_entrypoint_6(0x1A7, 0x2A);
        return 4;
    }
    return 0;
}
#endif

void func_808004A4_chfactorytoxicpools(Actor* arg0)
{
    s32 t;

    t = func_800BEA88(1);
    if (t) {
        _idworldmake_entrypoint_1(t, 0x7D, 2, 1);
        _glid_entrypoint_0(t, 2, _chfactorytoxicpools_entrypoint_3, arg0->unk0);
    }
}

void chfactorytoxicpools_entrypoint_3(s32 arg0, ToxicEntry* arg1, ToxicEntry* arg2, s32 arg3)
{
    s32 v;
    ToxicEntry* end;

    v = flag_getValue(0x166) ? -300 : 0;
    for (end = arg1 + arg3; arg1 < end; arg1++, arg2++) {
        arg2->unk2 = arg1->unk2 + v;
    }
}

typedef struct {
    s16 unk0;
    u8 pad2[2];
    f32 unk4[3];
    f32 unk10[3];
} ToxSlot;

typedef struct {
    s16 unk0;
    s16 unk2;
    ToxSlot slots[1];
} ToxPoolMem;

void func_8080057C_chfactorytoxicpools(Actor* arg0)
{
    s32 i;
    Prop* props[8];
    ToxPoolMem* p;
    f32 vec[3];

    p = actor_getAdditionalMem(arg0, 0);
    p->unk2 = _gccubesearch_entrypoint_9(0x154, props, 8);
    for (i = 0; i < p->unk2; i++) {
        ml_vec3s_to_vec3f(vec, (s16*)props[i]);
        p->slots[i].unk0 = func_800CBC3C(vec);
        ml_vec3f_clear(p->slots[i].unk10);
        ml_vec3f_copy(p->slots[i].unk4, vec);
    }
    p->unk0 = -1;
    arg0->unk58 = 1.2f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxicpools/func_80800670_chfactorytoxicpools.s")
#else
// NONMATCHING: frame 0x60 vs 0x68, s1/s0 register choice for func_800F5C94 result, .rodata vs R_ labels
void func_80800670_chfactorytoxicpools(Actor* arg0) {
    ToxPoolMem* p;
    s32 idx;
    s32 i;
    s32 cond;
    s32 var;
    f32 h;
    f32 vec[3];

    p = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
    case 1:
        idx = character_getActiveIndex();
        if (func_800F6A38(idx) != 0) {
            i = func_800F5C94(idx);
            var = func_800F5D18(idx);
            if (i != 0xC && var != 0xE && var != 0 && timer_reachedZero(&arg0->unk58)) {
                func_800F7D90(idx, 0x52, p->slots[p->unk0].unk10, 1);
                func_80101FDC(arg0, 2);
                func_80800898_chfactorytoxicpools(arg0);
                arg0->unk58 = 2.5f;
            }
        } else {
            character_getCoords(idx, vec);
            for (i = 0; i < p->unk2; i++) {
                h = character_getGroundHeight(idx);
                cond = (h != -18000.0f);
                if (cond) {
                    vec[1] = h;
                } else {
                    vec[1] = p->slots[i].unk10[1];
                }
                if (func_800CC338(vec, p->slots[i].unk0, 0) != -1) {
                    if (!cond) {
                        ml_vec3f_copy(p->slots[i].unk10, p->slots[i].unk4);
                    } else {
                        ml_vec3f_copy(p->slots[i].unk10, vec);
                    }
                    p->unk0 = i;
                }
            }
            arg0->unk58 = 1.2f;
        }
        break;
    case 2:
        if (timer_reachedZero(&arg0->unk58)) {
            if (character_getCurrentHealth(character_getActiveIndex()) > 0) {
                func_80101FDC(arg0, 1);
                arg0->unk58 = 1.2f;
            }
        }
        break;
    }
}
#endif

void func_80800898_chfactorytoxicpools(Actor* arg0)
{
    f32 sum[3];
    f32 vec[3];

    character_getCoords(character_getActiveIndex(), vec);
    func_800BBCB8(vec, NULL, 1.0f, 8, D_80800A38_chfactorytoxicpools);
    ml_vec3f_sum(sum, vec, D_80800AC8_chfactorytoxicpools);
    func_800BBCB8(vec, sum, 1.0f, 4, D_80800A74_chfactorytoxicpools);
    _subaddieaudioquick_entrypoint_2(arg0, vec, D_80800AB0_chfactorytoxicpools);
}
