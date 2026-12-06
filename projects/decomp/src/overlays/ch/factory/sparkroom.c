#include "common.h"

/* prototypes for this unit */
void _subaddiefade_entrypoint_14(Actor*);
void func_8010A63C(Actor*);
s32 _chswitch_entrypoint_7(Actor*, s32);
void* actor_getAdditionalMem(Actor*, u32);
void ml_vec3f_copy(f32*, f32*);
s32 func_800C8A98(void);
void func_800C8B84(s32);
void func_800C8CB8(s32, f32*);
void func_800C8D4C(s32, f32*);
void func_800C8E84(s32, u32*);
void func_800C8F64(s32, s32);
void func_800C8FE0(s32, s32);
f32 rand_fBounded(f32, f32);
s8 _subaddieaudioloop_entrypoint_3(u8);
void func_80800DC8_chfactorysparkroom(Actor*);
s32 _gccubesearch_entrypoint_9(s32, void**, s32);
s32 _gspropctrl_entrypoint_8(void*);
void _gspropctrl_entrypoint_11(void*, f32*);
s32 _glsplinefind_entrypoint_3(f32*);
s32 _subaddieaudioloop_entrypoint_7(s32, f32*, s32, s32*, s32);
extern s32 D_80801070_chfactorysparkroom[];
extern s32 D_80801060_chfactorysparkroom[];
typedef struct {
    f32 v[3];
} SparkVec3;
extern SparkVec3 D_8080107C_chfactorysparkroom;
extern SparkVec3 D_80801088_chfactorysparkroom;
extern SparkVec3 D_808010E4_chfactorysparkroom;
extern SparkVec3 D_808010F0_chfactorysparkroom;
extern SparkVec3 D_808010FC_chfactorysparkroom;
s32 rand_i(void);
extern SparkVec3 D_80801150_chfactorysparkroom;
s32 flag_getValue(s32);
void flag_setValueTrue(s32);
void flag_setValueFalse(s32);
void _glcutDll_entrypoint_6(u32, u32);
void _chmrtannoy_entrypoint_0(void);
s32 _subaddiedialog_entrypoint_11(void*, u32, u32, f32*, u32);
void func_80108B04(Actor*, u32);
void* func_80108528(s32, f32*, s32, Actor**);
s32 _chswitch_entrypoint_10(Actor*);
s32 timer_reachedZero_dupe(f32*);
void func_800E3980(f32*);
s32 func_800F1E6C(f32*, f32*, f32*);
f32 func_80013970(f32);
s32 rand_iBounded(s32, s32);
void func_800DF830(s32);
void func_800DF744(s32, s32);
s32 func_8010347C(void*);
void* func_800DE498(void*, f32*, f32*, f32, f32*, s32);
void* asset_load(s32);
void func_800F5A2C(s32, s32, f32*);
f32 func_800F1828(f32*, f32*);
f32 ml_vec3f_distance(f32*, f32*);
f32 ml_map_f(f32, f32, f32, f32, f32);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32*);
void* func_800D7520(s32);
void func_800C7A68(void*, f32, f32*);
f32 func_800EFC7C(f32*, f32*);
f32 rand_f(void);
s32 func_800F3214(f32*, f32*, f32*, f32);
s32 func_800F581C(s32);
s32 func_800F55FC(s32);
s32 character_isStable(s32);
void func_800F796C(s32, s32);
void _chelectricfence_entrypoint_1(Actor*, f32*);
void func_80018820(s32, f32, f32);
void _subaddieaudioloop_entrypoint_2(Actor*);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, s32*);
void func_808005E0_chfactorysparkroom(Actor*, f32*);
void func_808006D0_chfactorysparkroom(Actor*, f32);
void func_808007E0_chfactorysparkroom(Actor*);
void func_80800B60_chfactorysparkroom(Actor*, s32);
void func_80800BE0_chfactorysparkroom(Actor*, s32);

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
} SparkItem; /* size 0x20 */

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/sparkroom/func_80800000_chfactorysparkroom.s")
#else
// NONMATCHING: stack slots of props/pos arrays differ by 4/-4
void func_80800000_chfactorysparkroom(Actor* arg0)
{
    SparkItem* mem;
    void* props[16];
    f32 pos[3];
    u32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    arg0->unk6C_0 = _gccubesearch_entrypoint_9(0x299, props, 0x10);
    for (i = 0; i < arg0->unk6C_0; i++) {
        mem[i].unk10 = _gspropctrl_entrypoint_8(props[i]) * 10.0f;
        mem[i].unk14 = _gspropctrl_entrypoint_8(props[i]) * 20.0f;
        _gspropctrl_entrypoint_11(props[i], pos);
        mem[i].unk18 = _glsplinefind_entrypoint_3(pos);
    }
    *(u8*)((u8*)arg0 + 0x50) = _subaddieaudioloop_entrypoint_7(*(u8*)((u8*)arg0 + 0x50), arg0->position, 0, D_80801070_chfactorysparkroom, arg0->unk70_0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/sparkroom/func_8080013C_chfactorysparkroom.s")
#else
// NONMATCHING: stack slots of local vec arrays, a move scheduling, R_ rodata labels
void func_8080013C_chfactorysparkroom(Actor* arg0)
{
    SparkItem* p;
    u32 i;
    f32 f20;
    f32 closest;
    f32 d;
    f32 f;
    f32 posCC[3];
    f32 posB4[3];
    f32 posA8[3];
    f32 pos94[3];
    f32 pos88[3];
    f32 pos7C[3];
    f32 pos70[3];

    closest = 10000000.0f;
    p = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < arg0->unk6C_0; i++, p++) {
        if (p->unk4 == 0.0f) {
            if (timer_reachedZero_dupe(&p->unk0) && *(s32*)((u8*)arg0 + 0x34) < 4) {
                func_80800BE0_chfactorysparkroom(arg0, i);
            }
        } else if (timer_reachedZero_dupe(&p->unk4)) {
            func_80800B60_chfactorysparkroom(arg0, i);
        } else {
            f20 = ml_map_f(p->unk4, p->unk0, 0.0f, p->unk8, p->unkC);
            *(SparkVec3*)pos94 = D_8080107C_chfactorysparkroom;
            *(SparkVec3*)pos88 = D_80801088_chfactorysparkroom;
            character_getCoords(character_getActiveIndex(), posA8);
            func_800C7A68(func_800D7520(p->unk18), f20, posB4);
            d = func_800EFC7C(posA8, posB4);
            if (d < closest) {
                closest = d;
                ml_vec3f_copy(posCC, posB4);
            }
            posB4[1] += 50.0f;
            func_800F3214(pos7C, pos94, pos88, rand_f() * 0.2f + 0.8f);
            func_800C8E84(p->unk1C, (u32*)pos7C);
            func_800C8CB8(p->unk1C, posB4);
        }
    }
    if (closest < 10000000.0f) {
        *(u8*)((u8*)arg0 + 0x50) = _subaddieaudioloop_entrypoint_7(*(u8*)((u8*)arg0 + 0x50), posCC, 1, D_80801060_chfactorysparkroom, arg0->unk70_0);
    } else {
        *(u8*)((u8*)arg0 + 0x50) = _subaddieaudioloop_entrypoint_7(*(u8*)((u8*)arg0 + 0x50), posCC, 0, D_80801060_chfactorysparkroom, arg0->unk70_0);
    }
    if (arg0->unk54 == 0.0f) {
        if (!(func_800F581C(character_getActiveIndex()) & 0x8000000) && !(func_800F55FC(character_getActiveIndex()) & 0x8000000)) {
            return;
        }
        if (!character_isStable(character_getActiveIndex())) {
            return;
        }
        character_getCoords(character_getActiveIndex(), arg0->position);
        func_800F796C(character_getActiveIndex(), 3);
        _chelectricfence_entrypoint_1(arg0, arg0->position);
        func_80018820(0, 5.0f, (f32)arg0->unk74_7 / 10.0f);
        arg0->unk54 = (f32)arg0->unk74_7 / 10.0f;
        ml_vec3f_copy(pos70, arg0->position);
        pos70[1] += 500.0f;
        func_808005E0_chfactorysparkroom(arg0, pos70);
    } else if (timer_reachedZero_dupe(&arg0->unk54)) {
        func_808007E0_chfactorysparkroom(arg0);
        _subaddieaudioloop_entrypoint_2(arg0);
    } else {
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80801070_chfactorysparkroom);
        f = (f32)arg0->unk74_7 / 10.0f * 0.3f;
        if (arg0->unk54 < f) {
            func_808006D0_chfactorysparkroom(arg0, ml_map_f(arg0->unk54, 0.0f, f, 0.0f, 1.0f));
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/sparkroom/func_808005E0_chfactorysparkroom.s")
#else
// NONMATCHING: frame 0x48 vs 0x50 (sp40 at 0x3C vs 0x40), D_808010D8 address kept in s2 (CSE) instead of reloaded, registers shifted
extern u32 D_80801094_chfactorysparkroom[];
extern f32 D_808010A0_chfactorysparkroom[];
extern f32 D_808010A8_chfactorysparkroom[];
extern f32 D_808010D8_chfactorysparkroom[];

typedef struct {
    u32 v[3];
} SparkWords3;

void func_808005E0_chfactorysparkroom(Actor* arg0, f32* arg1)
{
    SparkWords3 sp40;
    u8* mem;
    f32* p;

    sp40 = *(SparkWords3*)D_80801094_chfactorysparkroom;
    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_copy(D_808010D8_chfactorysparkroom, arg1);
    p = D_808010A8_chfactorysparkroom;
    do {
        *(s32*)(mem + 0x200) = func_800C8A98();
        func_800C8CB8(*(s32*)(mem + 0x200), p);
        func_800C8D4C(*(s32*)(mem + 0x200), D_808010A0_chfactorysparkroom);
        func_800C8F64(*(s32*)(mem + 0x200), 3);
        func_800C8FE0(*(s32*)(mem + 0x200), 3);
        func_800C8E84(*(s32*)(mem + 0x200), sp40.v);
        p += 3;
        mem += 4;
    } while (p != D_808010D8_chfactorysparkroom);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/sparkroom/func_808006D0_chfactorysparkroom.s")
#else
// NONMATCHING: stack slot of v38 (+4) and R_ rodata labels
void func_808006D0_chfactorysparkroom(Actor* arg0, f32 arg1)
{
    f32 v54[3];
    f32 v48[3];
    f32 v38[3];
    u8* mem;
    s32 i;

    *(SparkVec3*)v54 = D_808010E4_chfactorysparkroom;
    *(SparkVec3*)v48 = D_808010F0_chfactorysparkroom;
    mem = actor_getAdditionalMem(arg0, 0);
    if (arg1 > 0.5f) {
        arg1 = rand_f() * 0.2f + 0.8f;
    } else {
        arg1 = arg1 + arg1;
    }
    func_800F3214(v38, v54, v48, arg1);
    for (i = 0; i < 4; i++) {
        func_800C8E84(*(s32*)(mem + 0x200 + i * 4), (u32*)v38);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/sparkroom/func_808007E0_chfactorysparkroom.s")
#else
// NONMATCHING: only the order of two register copies (p=... / i=0) differs
void func_808007E0_chfactorysparkroom(Actor* arg0)
{
    u8* p;
    s32 i;

    p = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 4; i++) {
        func_800C8B84(*(s32*)(p + 0x200));
        p += 4;
        *(s32*)(p + 0x1FC) = 0;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/sparkroom/func_80800838_chfactorysparkroom.s")
#else
// NONMATCHING: stack frame 8 bytes smaller, local vec slots, a move scheduling, R_ rodata labels
void func_80800838_chfactorysparkroom(Actor* arg0, void* arg1)
{
    SparkItem* p;
    u32 i;
    f32 f20;
    f32 f;
    void* asset;
    f32 posB4[3];
    f32 posA8[3];
    f32 pos94[3];
    f32 pos88[3];

    p = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < arg0->unk6C_0; i++, p++) {
        if (p->unk4 > 0.0f) {
            f20 = ml_map_f(p->unk4, p->unk0, 0.0f, p->unk8, p->unkC);
            func_800C7A68(func_800D7520(p->unk18), f20, posB4);
            func_800E3980(posA8);
            func_800F1E6C(posB4, posA8, &arg0->rotation[1]);
            arg0->scale = func_80013970(f20 * 180.0f);
            if (arg0->scale > 0.5f) {
                arg0->scale = rand_f() * 0.2f + 0.8f;
            } else {
                arg0->scale = arg0->scale + arg0->scale;
            }
            posA8[0] = -90.0f;
            posA8[2] = 0.0f;
            posA8[1] = arg0->rotation[1] - 90.0f;
            func_800DF830(1);
            func_800DF744(1, rand_iBounded(1, 5));
            func_800DE498(arg1, posB4, posA8, arg0->scale, 0, func_8010347C(arg0->unk0));
        }
    }
    f = (f32)arg0->unk74_7 / 10.0f * 0.3f;
    if (f < arg0->unk54) {
        asset = asset_load(0x6B9);
        for (i = 0; i != 10; i++) {
            func_800F5A2C(character_getActiveIndex(), i, pos94);
            func_800F1E6C(arg0->position, pos94, &pos88[1]);
            pos88[0] = func_800F1828(pos94, arg0->position);
            pos88[2] = 0.0f;
            pos88[1] = pos88[1] - 90.0f;
            f20 = ml_vec3f_distance(arg0->position, pos94) / 100.0f;
            func_800DF830(1);
            func_800DF744(1, rand_iBounded(1, 5));
            func_800DE498(arg1, arg0->position, pos88, f20, 0, (s32)asset);
        }
    }
}
#endif

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ s32 pad[5];
    /* 0x1C */ s32 unk1C;
} SparkStruct; /* size 0x20 */

void func_80800B60_chfactorysparkroom(Actor* arg0, s32 arg1)
{
    SparkStruct* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem[arg1].unk0 = rand_fBounded(1.0f, 3.0f);
    mem[arg1].unk4 = 0.0f;
    func_800C8B84(mem[arg1].unk1C);
    mem[arg1].unk1C = 0;
    *(s32*)((u8*)arg0 + 0x34) -= 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/sparkroom/func_80800BE0_chfactorysparkroom.s")
#else
// NONMATCHING: frame 8 bytes bigger, stack slots, scheduling and order of two swc1 stores around rand_i call
void func_80800BE0_chfactorysparkroom(Actor* arg0, s32 arg1)
{
    f32 v3C[3];
    f32 v30[3];
    SparkItem* mem;
    SparkItem* it;

    *(SparkVec3*)v3C = D_808010FC_chfactorysparkroom;
    mem = actor_getAdditionalMem(arg0, 0);
    it = &mem[arg1];
    it->unk4 = it->unk0 = rand_fBounded(4.0f, 5.0f);
    if (rand_i() & 1) {
        it->unk8 = 0.0f;
        it->unkC = 1.0f;
    } else {
        it->unk8 = 1.0f;
        it->unkC = 0.0f;
    }
    func_800C7A68(func_800D7520(it->unk18), it->unk8, v30);
    v30[1] += 50.0f;
    if (it->unk1C == 0) {
        it->unk1C = func_800C8A98();
        func_800C8F64(it->unk1C, 3);
    }
    func_800C8FE0(it->unk1C, 1);
    func_800C8E84(it->unk1C, (u32*)v3C);
    func_800C8CB8(it->unk1C, v30);
    func_800C8D4C(it->unk1C, &it->unk10);
    *(s32*)((u8*)arg0 + 0x34) += 1;
}
#endif

void func_80800D30_chfactorysparkroom(Actor* arg0)
{
    s32 i;

    i = 0;
    while (i < arg0->unk6C_0) {
        _subaddieaudioloop_entrypoint_3(*(u8*)((u8*)arg0 + 0x50));
        i++;
        *(u8*)((u8*)arg0 + 0x50) = 0;
    }
}

s32 func_80800D90_chfactorysparkroom(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x95) {
        func_80800DC8_chfactorysparkroom(arg0);
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/sparkroom/func_80800DC8_chfactorysparkroom.s")
#else
// NONMATCHING: only register choice and the loop-end store's delay slot differ
void func_80800DC8_chfactorysparkroom(Actor* arg0)
{
    SparkStruct* p;
    s32 i;

    p = actor_getAdditionalMem(arg0, 0);
    *(s32*)((u8*)arg0 + 0x34) = 0;
    *(f32*)((u8*)arg0 + 0x54) = 0.0f;
    i = 0;
    if (arg0->unk6C_0 != 0) {
        *(s32*)((u8*)p + 0x1C) = 0;
        do {
            p[i].unk0 = rand_fBounded(0.0f, 3.0f);
            p[i].unk4 = 0.0f;
            i++;
            if (i < arg0->unk6C_0) {
                p[i].unk1C = 0;
            }
        } while (i < arg0->unk6C_0);
    }
    *(s32*)((u8*)p + 0x204) = 0;
    *(s32*)((u8*)p + 0x208) = 0;
    *(s32*)((u8*)p + 0x20C) = 0;
    *(s32*)((u8*)p + 0x200) = 0;
}
#endif

extern ActorData D_80801108_chfactorysparkroom;
ActorData* chfactorysparkroom_entrypoint_0()
{
    return &D_80801108_chfactorysparkroom;
}
void func_80800E94_chfactorysparkroom(Actor* arg0)
{
    _subaddiefade_entrypoint_14(arg0);
    func_8010A63C(arg0);
    _chswitch_entrypoint_7(arg0, 0xA2F);
}

s32 func_80800EC8_chfactorysparkroom(Actor* arg0, s32 arg1)
{
    SparkVec3 v24;

    switch (arg1) {
    case 7:
        if (flag_getValue(0x1BD)) {
            if (!flag_getValue(0x1BC)) {
                flag_setValueTrue(0xA04);
                _glcutDll_entrypoint_6(0x10D, 0x41);
                return 1;
            }
            _chmrtannoy_entrypoint_0();
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1365, 7, arg0->position, 0xA3);
            flag_setValueFalse(0x1BD);
            func_80108B04(arg0, 0);
            return 1;
        }
        if (!flag_getValue(0x1BD) && !arg0->unk74_30) {
            arg0->unk74_30 = 1;
            _chmrtannoy_entrypoint_0();
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x133C, 7, arg0->position, 0xA3);
        }
        return 1;
    case 0x3D:
        v24 = D_80801150_chfactorysparkroom;
        func_80108528(0x47C, v24.v, 0, &arg0);
        return 1;
    default:
        return _chswitch_entrypoint_10(arg0);
    }
}

extern ActorData D_8080115C_chfactorysparkroom;
ActorData* chfactorysparkroom_entrypoint_1()
{
    return &D_8080115C_chfactorysparkroom;
}
