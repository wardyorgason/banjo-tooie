#include "common.h"

/* prototypes and data used by the functions in this file */
void* actor_getAdditionalMem(Actor*, u32);
u32 character_getActiveIndex(void);
void func_8010D12C(s32, f32*, f32, s32);
void func_800C8E84(s32, u32[3]);
void func_800C8E54(s32, f32, f32);
void func_800C8CB8(s32, f32[3]);
s32 func_800C8A98(void);
void ml_vec3f_copy(f32*, f32*);
void ml_vec3f_clear(f32*);
void ml_vec3f_add(f32*, f32*);
void ml_vec3f_assign_value(f32*, f32, f32, f32);
void ml_vec3f_getVecFromYaw(f32*, f32, f32);
void ml_vec3f_translate_scale(f32*, f32*, f32);
void ml_translateAngleDist(f32*, f32, f32);
f32 rand_fBounded(f32, f32);
int rand_percentChance(f32);
Actor* _subaddiefind_entrypoint_2(s32, s32);
void func_80108A30(s32, s32*, f32, s32);
void func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void func_800BA77C(s32, s16, s16, s16);
void func_800BA22C(s32, s32);
s32 func_800C6A7C(f32*, f32*, f32*, s32);
s32 func_800BFA1C(f32*);
void func_80103DFC(Actor*, f32*);
f32 func_800F1DF4(f32[3], f32[3]);
s32 func_800F1988(f32*, f32*, f32*);
s32 func_8010B990(Actor*, s32);
f32 mlAbsF(f32);
f32 ml_normalizeAngle_f(f32);
f32 time_getDelta(void);
s32 timer_reachedZero(f32*);
s32 timer_reachedZero_dupe(f32*);
void rare_memcpy(void*, void*, int);
void* asset_load(s32);
void func_800E2588(u32);
void func_800E2594(u32, void*);
void func_800E24D8(s32);
void func_800E2530(f32);
void func_800E2720(s32, s32, s32, void*, f32*, s32);
void func_800E2A14(s32);
void _subaddieskeleton_entrypoint_3(Unk80132ED0*, s32, f32*);
s32 _chlightfader_entrypoint_1(s32, f32, s32);
void actor_mark_delete(Actor*);
s32 actor_disableCollision(Actor*);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
void func_80101FDC(Actor*, u32);
void func_808003C8_chklungophial(Actor*, s32);
s32 func_808006B4_chklungophial(Actor*, f32*, f32*);
s32 func_80800AEC_chklungophial(s32, f32*, f32);
void func_80800828_chklungophial(Actor*);

typedef struct {
    f32 pos[3];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
} KlungoPhialEntry;

typedef struct {
    s32 unk0;
    KlungoPhialEntry entries[1];
} KlungoPhialMem;

extern u32 D_80800CC0_chklungophial;
extern u32 D_80800CCC_chklungophial;
extern u32 D_80800CDC_chklungophial;
extern u32 D_80800D18_chklungophial;
extern u32 D_80800D28_chklungophial;
extern u32 D_80800D50_chklungophial;
extern u32 D_80800D6C_chklungophial;
extern u32 D_80800D90_chklungophial;
extern u32 D_80800DCC_chklungophial;

extern ActorData D_80800C30_chklungophial;
ActorData* chklungophial_entrypoint_0()
{
    return &D_80800C30_chklungophial;
}
extern ActorData D_80800C78_chklungophial;
ActorData* chklungophial_entrypoint_1()
{
    return &D_80800C78_chklungophial;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/phial/func_80800018_chklungophial.s")
#else
// NONMATCHING: all stack slots 4 bytes high (one extra local); 0.15f from .rodata not late_rodata
void func_80800018_chklungophial(Actor *arg0)
{
    s32 i;
    f32 sp40[3];
    void *mem;
    f32 sp30[3];
    f32 sign;

    mem = actor_getAdditionalMem(arg0, 0);
    func_8010D12C(character_getActiveIndex(), sp40, arg0->unk58, 5);
    for (i = 0; i < 3; i++) {
        ((f32 *)((u8 *)arg0 + 0x28))[i] = (sp40[i] - arg0->position[i]) / *(f32 *)((u8 *)arg0 + 0x24);
    }
    *(f32 *)((u8 *)arg0 + 0x2C) += 400.0f * *(f32 *)((u8 *)arg0 + 0x24);
    if (rand_percentChance(0.5f)) {
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    *(f32 *)((u8 *)arg0 + 0x50) = rand_fBounded(250.0f, 350.0f) * sign;
    if (rand_percentChance(0.5f)) {
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    *(f32 *)((u8 *)arg0 + 0x54) = rand_fBounded(150.0f, 250.0f) * sign;
    ml_vec3f_copy((f32 *)mem, arg0->position);
    *(f32 *)((u8 *)mem + 0x10) = 0.15f;
    *(s32 *)((u8 *)mem + 0xC) = func_800C8A98();
    func_800C8E84(*(s32 *)((u8 *)mem + 0xC), (u32 *)&D_80800CC0_chklungophial);
    func_800C8E54(*(s32 *)((u8 *)mem + 0xC), 250.0f, 600.0f);
    func_800C8CB8(*(s32 *)((u8 *)mem + 0xC), arg0->position);
    if (_subaddiefind_entrypoint_2(0x423, 0) == NULL) {
        ml_vec3f_clear(sp30);
        func_80108A30(0x423, (s32 *)sp30, 0.0f, 0x32);
    }
}

#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/phial/func_80800204_chklungophial.s")
#else
// NONMATCHING: delta/found swap two stack slots, float regs and add.s operands swapped; 0.6f from .rodata
void func_80800204_chklungophial(Actor *arg0)
{
    f32 sp28[3];
    Actor *found;
    f32 delta;
    void *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (timer_reachedZero((f32 *)((u8 *)mem + 0x10))) {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, (s32 *)&D_80800CCC_chklungophial);
    }
    if (arg0->unk70_10 == 1) {
        delta = time_getDelta();
        found = _subaddiefind_entrypoint_2(0x423, 0);
        *(f32 *)((u8 *)arg0 + 0x48) = ml_normalizeAngle_f(*(f32 *)((u8 *)arg0 + 0x48) + delta * *(f32 *)((u8 *)arg0 + 0x50));
        *(f32 *)((u8 *)arg0 + 0x44) = ml_normalizeAngle_f(*(f32 *)((u8 *)arg0 + 0x44) + delta * *(f32 *)((u8 *)arg0 + 0x54));
        *(f32 *)((u8 *)arg0 + 0x2C) = *(f32 *)((u8 *)arg0 + 0x2C) - 800.0f * delta;
        if (func_8010B990(arg0, 0x400007) & 0x20) {
            func_808003C8_chklungophial(arg0, 1);
        }
        if (rand_percentChance(0.6f) && found != NULL) {
            _subaddieskeleton_entrypoint_3(arg0->unk0, 4, sp28);
            func_80800AEC_chklungophial((s32)found, sp28, 0.0f);
        }
    }
    if (!func_800BFA1C(arg0->position)) {
        actor_mark_delete(arg0);
        if (*(s32 *)((u8 *)mem + 0xC) != 0) {
            func_800C8B84(*(s32 *)((u8 *)mem + 0xC));
            *(s32 *)((u8 *)mem + 0xC) = 0;
        }
    }
    if (*(s32 *)((u8 *)mem + 0xC) != 0) {
        func_800C8CB8(*(s32 *)((u8 *)mem + 0xC), arg0->position);
    }
}

#endif

s32 func_8080038C_chklungophial(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x40:
        func_808003C8_chklungophial(arg0, 0);
        break;
    default:
        return 0;
    }
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/phial/func_808003C8_chklungophial.s")
#else
// NONMATCHING: stack layout (frame 168 vs 160, mem slot), .rodata vs R_ labels for float literals
void func_808003C8_chklungophial(Actor *arg0, s32 arg1)
{
    f32 sp94[3];
    f32 sp88[3];
    void *mem;
    f32 sp74[3];
    f32 sp58[7];
    Actor *found;
    s32 light;
    f32 angle;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80103DFC(arg0, sp94);
    ml_vec3f_copy(sp88, sp94);
    ml_translateAngleDist(sp88, func_800F1DF4((f32 *)((u8 *)arg0 + 4), mem), arg0->scale * 60.0f);
    sp88[1] -= arg0->scale * 40.0f;
    func_800BBCB8(sp94, sp88, arg0->scale, 0xA, (s32 *)&D_80800CDC_chklungophial);
    _subaddieaudioquick_entrypoint_2(arg0, sp94, (s32 *)&D_80800D18_chklungophial);
    _subaddieaudioquick_entrypoint_2(arg0, sp94, (s32 *)&D_80800D50_chklungophial);
    if (arg1 == 1) {
        found = _subaddiefind_entrypoint_2(0x423, 0);
        if (func_808006B4_chklungophial(arg0, sp94, sp74)) {
            light = func_800BABB8(0, sp94, 0, arg0->scale * 0.25f, (s32 *)&D_80800D6C_chklungophial);
            func_800BA77C(light, (s16)sp74[0], (s16)sp74[1], (s16)sp74[2]);
            func_800BA22C(light, 1);
        }
        func_800BABB8(0, sp94, 0, arg0->scale, (s32 *)&D_80800D90_chklungophial);
        _subaddieaudioquick_entrypoint_2(arg0, sp94, (s32 *)&D_80800DCC_chklungophial);
        if (found != NULL) {
            angle = 0.35f;
            for (i = 0; i < 6; i++) {
                ml_vec3f_getVecFromYaw(sp58, rand_fBounded(0.0f, 359.0f), rand_fBounded(5.0f, 80.0f));
                ml_vec3f_add(sp58, sp94);
                func_80800AEC_chklungophial((s32)found, sp58, angle);
                angle += rand_fBounded(0.1f, 0.2f);
            }
        }
    } else {
        func_800BBCB8(sp94, sp94, 1.0f, 2, (s32 *)&D_80800D28_chklungophial);
    }
    if (*(s32 *)((u8 *)mem + 0xC) != 0) {
        *(s32 *)((u8 *)mem + 0xC) = _chlightfader_entrypoint_1(*(s32 *)((u8 *)mem + 0xC), 1.5f, 2);
    }
    actor_mark_delete(arg0);
    actor_disableCollision(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/phial/func_808006B4_chklungophial.s")
#else
// NONMATCHING: stack slot offsets (8 bytes off), .rodata vs R_ labels for float literals
s32 func_808006B4_chklungophial(Actor *arg0, f32 *arg1, f32 *arg2)
{
    f32 *pos;
    f32 *rot;
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];

    pos = (f32 *)((u8 *)arg0 + 4);
    rot = (f32 *)((u8 *)arg0 + 0x28);
    ml_vec3f_copy(sp44, pos);
    ml_vec3f_translate_scale(sp44, rot, time_getDelta() * -6.0f);
    ml_vec3f_copy(sp38, pos);
    ml_vec3f_translate_scale(sp38, rot, time_getDelta() * 3.0f);
    if (func_800C6A7C(sp44, sp38, sp2C, *(s32 *)((u8 *)arg0 + 0x14))) {
        if (func_800F1988(sp2C, arg2, &arg2[1]) != 0) {
            arg2[2] = 0.0f;
            ml_vec3f_copy(arg1, sp38);
            return 1;
        }
        if (!(mlAbsF(sp2C[0]) < 0.0001f)) {
            return 0;
        }
        if (!(mlAbsF(sp2C[2]) < 0.0001f)) {
            return 0;
        }
        if (!(0.9999f < mlAbsF(sp2C[1]))) {
            return 0;
        }
        ml_vec3f_clear(arg2);
        ml_vec3f_copy(arg1, sp38);
        return 1;
    }
    return 0;
}
#endif

void func_80800820_chklungophial(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/phial/func_80800828_chklungophial.s")
#else
// NONMATCHING: loop-tail scheduling (lw count/addiu s0/addiu s2 order) and register choice
void func_80800828_chklungophial(Actor *arg0)
{
    KlungoPhialMem *mem;
    KlungoPhialEntry *e;
    f32 delta;
    s32 i;

    delta = time_getDelta();
    mem = actor_getAdditionalMem(arg0, 0);
    e = mem->entries;
    for (i = 0; i < mem->unk0; i++, e++) {
        if (timer_reachedZero_dupe(&e->unk14)) {
            if (timer_reachedZero_dupe(&e->unkC)) {
                e->unk10 += delta * 15.0f;
            }
            if (e->unk10 > 11.0f) {
                rare_memcpy(e, (u8 *)mem + mem->unk0 * 0x24 - 0x20, 0x24);
                mem->unk0 -= 1;
            } else {
                e->pos[1] += delta * e->unk1C;
            }
        }
    }
    if (arg0->unk70_10 == 2 && mem->unk0 == 0) {
        actor_mark_delete(arg0);
    }
}

#endif

s32 func_80800980_chklungophial(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x4F:
        func_80101FDC(arg0, 2);
        break;
    default:
        return 0;
    }
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/phial/func_808009BC_chklungophial.s")
#else
// NONMATCHING: register numbers only (t6/t7 vs t7/t8, v0 vs v1), li t1 scheduling
void func_808009BC_chklungophial(Actor *arg0, s32 arg1)
{
    KlungoPhialMem *mem;
    KlungoPhialEntry *e;
    void *model;
    s32 i;
    f32 sc[3];
    f32 v;

    mem = actor_getAdditionalMem(arg0, 0);
    e = mem->entries;
    *(u8 *)((u8 *)arg0 + 0x7E) |= 0x10;
    if (mem->unk0 == 0) {
        return;
    }
    model = asset_load(0x9CF);
    func_800E2588(1);
    func_800E2594(arg1, model);
    func_800E24D8(1);
    for (i = 0; i < mem->unk0; i++, e++) {
        if (e->unk14 == 0.0f) {
            v = e->unk18;
            ml_vec3f_assign_value(sc, v, v, v);
            func_800E2530(e->unk20);
            func_800E2720(arg1, (s32)e->unk10, 0, e, sc, 0xFF);
        }
    }
    func_800E2A14(arg1);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/phial/func_80800AEC_chklungophial.s")
#else
// NONMATCHING: addu operands swapped (s0,s1,t8 vs s0,t8,s1); float literals in .rodata not late_rodata R_ labels
s32 func_80800AEC_chklungophial(s32 arg0, f32 *arg1, f32 arg2)
{
    u8 *mem;
    u8 *base;

    mem = actor_getAdditionalMem((Actor *)arg0, 0);
    if (*(u32 *)mem == 0x32) {
        return 0;
    }
    base = mem + *(u32 *)mem * 0x24;
    base += 4;
    bzero(base, 0x24);
    ml_vec3f_copy((f32 *)base, arg1);
    *(f32 *)(base + 0xC) = rand_fBounded(0.55f, 1.25f);
    *(f32 *)(base + 0x10) = 0.0f;
    *(f32 *)(base + 0x14) = arg2;
    *(f32 *)(base + 0x18) = rand_fBounded(0.85f, 1.15f);
    *(f32 *)(base + 0x1C) = rand_fBounded(40.0f, 80.0f);
    *(f32 *)(base + 0x20) = rand_fBounded(0.0f, 359.0f);
    *(u32 *)mem = *(u32 *)mem + 1;
    return 1;
}

#endif
