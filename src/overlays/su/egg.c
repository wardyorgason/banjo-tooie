#include "common.h"
#include "core2/1EC8070.h"
#include "core2/1EDFED0.h"
#include "core2/1ED8C80.h"
#include "gc/egg.h"
#include "core2/1EE7080.h"
#include "core2/1EA1DA0.h"
#include "core2/1EBCFC0.h"
#include "core2/1E97EF0.h"
#include "ch/light/fader.h"
#include "su/eggmisc.h"
#include "core2/1EC3810.h"
#include "core2/1EA5130.h"
#include "core2/1EAD6C0.h"
#include "core2/1ECE0B0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"
#include "core2/1ECA640.h"
#include "core2/1E82660.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"

extern s32 D_80800E40_suegg[];
extern s32 D_80800E64_suegg[];

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ u8 padC[0x8];
    /* 0x14 */ u8 unk14[0x14];
    /* 0x28 */ f32 unk28;
    /* 0x2C */ u8 pad2C[4];
    /* 0x30 */ f32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ u8 unk38;
    /* 0x39 */ u8 unk39_7 : 1;
    /* 0x39 */ u8 unk39_6 : 1;
    /* 0x39 */ u8 unk39_5 : 1;
    /* 0x39 */ u8 unk39_0 : 5;
    /* 0x3A */ s16 unk3A;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ f32 unk40[3];
} SuEggMem;

typedef struct {
    /* 0x00 */ u8 pad0[0x38];
    /* 0x38 */ u32 unk38_24 : 8;
    /* 0x38 */ u32 unk38_23 : 1;
    /* 0x38 */ u32 unk38_22 : 1;
    /* 0x38 */ u32 unk38_21 : 1;
    /* 0x38 */ u32 unk38_0 : 21;
} SuEggMemW;

void suegg_entrypoint_15(s32 arg0);
void _bsfirstp_entrypoint_7(PlayerState *, f32 *, f32 *);
void func_800F551C(s32, f32 *, f32 *, f32 *);
s32 func_800F0734(f32 *, f32 *, f32 *, f32, f32, f32 *, f32 *);
s32 func_800CD820(Unk80132ED0 *, f32 *, f32 *, f32);
void _glhittableDll_entrypoint_1(Unk80132ED0 *, s32);
s32 func_80800390_suegg(Actor *arg0);
void suegg_entrypoint_18(Actor *arg0, f32 *arg1);
void _sumissilehome_entrypoint_0(Actor *, void *);
void _sumissilehome_entrypoint_1(Actor *, void *, s32);
void _sumissilehome_entrypoint_2(Actor *, void *, f32);
void _sumissilehome_entrypoint_3(Actor *, void *, s32);
void _sueggmove_entrypoint_4(Actor *);
void suegg_entrypoint_4(Actor *arg0, s32 arg1);
s32 suegg_entrypoint_9(Actor *arg0, s32 arg1);
extern s32 D_80800E54_suegg[];
s32 _gcegg_entrypoint_1(s32);
void _fxegg_entrypoint_0(s32, f32 *, f32);

typedef struct {
    /* 0x00 */ u8 pad0[0xA];
    /* 0x0A */ u8 unkA_3 : 5;
    /* 0x0A */ u8 unkA_0 : 3;
} SuEggUnk2;
f32 func_800C5190(s32);
void _sueggmove_entrypoint_9(Actor *);
void _sumissilehome_entrypoint_5(Actor *, void *, f32, f32);
void _sumissilehome_entrypoint_6(Actor *, void *);
void suegg_entrypoint_22(Actor *arg0);

void *func_800EC3E8(Unk80132ED0 *);
s32 func_800AF5A0(void *);
s32 _glhittableDll_entrypoint_6(s32);
s32 _glhittableDll_entrypoint_9(s32);
s32 func_80800DC0_suegg(Actor *arg0, s32 arg1);

void *suegg_entrypoint_0(void)
{
    return D_80800E40_suegg;
}

void func_8080000C_suegg(Actor *arg0)
{
    SuEggMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk4 = 0.0f;
    mem->unk8 = func_800AF5A0(func_800EC3E8(arg0->unk0));
    mem->unk0 = 1.0f;
}

void func_80800064_suegg(Actor *arg0)
{
    SuEggMem *mem;
    f32 f;

    mem = actor_getAdditionalMem(arg0, 0);
    f = time_getDelta() * mem->unk0;
    f += mem->unk4;
    mem->unk4 = ml_remainder_f(f, (f32)mem->unk8);
    ((SuEggUnk2 *)arg0->unk0->unk0)->unkA_3 = (s32)mem->unk4 % mem->unk8;
}

void suegg_entrypoint_1(Actor *arg0, f32 arg1)
{
    *(f32 *)actor_getAdditionalMem(arg0, 0) = arg1;
}

void suegg_entrypoint_2(Actor *arg0)
{
    SuEggMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk3C) {
        if (((SuEggMemW *)mem)->unk38_21) {
            func_800C8B84(mem->unk3C);
        } else {
            func_800C8CB8(mem->unk3C, arg0->position);
            mem->unk3C = _chlightfader_entrypoint_1(mem->unk3C, 1.0f, 2);
        }
        mem->unk3C = 0;
    }
    suegg_entrypoint_15((s32)arg0);
}

void suegg_entrypoint_3(s32 arg0)
{
    suegg_entrypoint_4((Actor *)arg0, 1);
}

void suegg_entrypoint_4(Actor *arg0, s32 arg1)
{
    SuEggMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk64_17) {
        return;
    }
    if (!((SuEggMemW *)mem)->unk38_22) {
        mem->unk39_7 = 0;
        func_8010D930(0, arg0->unk70_0, arg0->position, D_80800E54_suegg);
        if (arg1) {
            _fxegg_entrypoint_0(_gcegg_entrypoint_1(arg0->unk6C_9), arg0->position, arg0->scale);
        }
    }
    actor_mark_delete(arg0);
}

void suegg_entrypoint_5(Actor *arg0)
{
    if (!func_80800DC0_suegg(arg0, ((SuEggMem *)actor_getAdditionalMem(arg0, 0))->unk3A)) {
        arg0->unk0->unk28_10 = 1;
    }
}


s32 suegg_entrypoint_6(Unk80132ED0 *arg0, f32 *arg1, s32 *arg2)
{
    Actor *actor;
    u8 *mem;

    actor = func_80106790(arg0);
    mem = actor_getAdditionalMem(actor, 0);
    ml_getdiff_vec3f(arg1, actor->position, (f32 *)actor->actorData);
    *arg2 = _gcegg_entrypoint_0(arg0->unk24_22);
    return *(s16 *)(mem + 0x3A);
}

s32 suegg_entrypoint_7(Unk80132ED0 *arg0)
{
    return *(s16 *)((u8 *)actor_getAdditionalMem(func_80106790(arg0), 0) + 0x3A);
}

s32 func_80800390_suegg(Actor *arg0)
{
    SuEggMem *mem;
    s32 i;
    s32 best;
    s32 fp;
    f32 sp9C[3];
    f32 sp90[3];
    f32 d;
    f32 sp84[2];
    f32 sp7C[2];
    f32 bestDist;
    f32 sp6C[3];
    f32 sp68;
    f32 sp64;

    mem = actor_getAdditionalMem(arg0, 0);
    best = -1;
    if (func_800EA068(0x4000)) {
        suegg_entrypoint_18(arg0, sp9C);
        ml_vec3f_copy(sp90, arg0->position);
        bestDist = 0.0f;
        fp = func_800EA068(8);
        for (i = 0; i < character_getMaxCharacters(); i++) {
            if (func_800F6438(i) && i != mem->unk3A) {
                character_getCoords(i, sp6C);
                d = ml_vec3f_distance_sq(sp6C, sp9C);
                if (best < 0 || d < bestDist) {
                    if (fp) {
                        _bsfirstp_entrypoint_7(character_getPlayerState(i), &sp68, &sp64);
                    } else {
                        func_800F551C(i, &sp68, sp7C, &sp64);
                    }
                    if (func_800F0734(sp9C, sp90, sp6C, sp68, sp64, sp84, sp84)) {
                        best = i;
                        bestDist = d;
                    }
                }
            }
        }
    }
    return best;
}

void suegg_entrypoint_8(s32 arg0)
{
    suegg_entrypoint_9((Actor *)arg0, 1);
}

s32 suegg_entrypoint_9(Actor *arg0, s32 arg1)
{
    SuEggMem *mem;
    s32 hit;
    Unk80132ED0 *obj;
    f32 sp38[3];
    s32 chr;
    Actor *other;
    f32 dist;
    f32 sp20[3];

    mem = actor_getAdditionalMem(arg0, 0);
    obj = arg0->unk0;
    chr = func_80800390_suegg(arg0);
    func_800CB840(3, (s32)arg0);
    *(s16 *)((u8 *)obj + 0x20) = 0;
    suegg_entrypoint_18(arg0, sp38);
    actor_enableCollision(arg0);
    hit = func_800CD820(obj, sp38, arg0->position, 38.0f);
    if (hit != 0 && chr >= 0) {
        other = func_80106790((Unk80132ED0 *)hit);
        dist = ml_vec3f_distance_sq(sp38, other->position);
        character_getCoords(chr, sp20);
        if (ml_vec3f_distance_sq(sp38, sp20) < dist) {
            hit = 0;
        } else {
            chr = -1;
        }
    }
    if (hit != 0) {
        if (arg1) {
            _glhittableDll_entrypoint_1(obj, hit);
        } else {
            mem->unk39_7 = 1;
        }
    }
    if (chr >= 0) {
        func_800F7BC8(chr, 0x47, obj);
        mem->unk39_7 = 1;
    }
    func_800CB870();
    actor_disableCollision(arg0);
    return mem->unk39_7;
}

void suegg_entrypoint_10(Unk80132ED0 *arg0, s32 arg1, s32 arg2)
{
    if (_glhittableDll_entrypoint_6(arg2) && _glhittableDll_entrypoint_9(arg2)) {
        ((SuEggMem *)actor_getAdditionalMem(func_80106790(arg0), 0))->unk39_7 = 1;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/suegg_entrypoint_11.s")
#else
/* NONMATCHING: actor/mem callee-saved registers swapped (s0/s1) */
Actor *suegg_entrypoint_11(u32 arg0, f32 *arg1, s32 arg2)
{
    SuEggMem *mem;
    Actor *actor;
    void *missile;

    actor = func_80108474(arg0, arg1, 0);
    mem = actor_getAdditionalMem(actor, 0);
    func_8080000C_suegg(actor);
    mem->unk3A = arg2;
    mem->unk34 = 0;
    mem->unk38 = 1;
    mem->unk28 = 0.0f;
    mem->unk30 = 0.0f;
    if (cheat_isActive(0xC) && !flag_getValue(0xA31)) {
        missile = mem->unk14;
        _sumissilehome_entrypoint_0(actor, missile);
        _sumissilehome_entrypoint_3(actor, missile, mem->unk3A);
        _sumissilehome_entrypoint_1(actor, missile, -1);
        _sumissilehome_entrypoint_2(actor, missile, 6000.0f);
        mem->unk38 = 2;
    }
    _sueggmove_entrypoint_4(actor);
    actor_disableCollision(actor);
    if (func_800F693C(arg2)) {
        actor->unk74_20 = 0;
    } else if (func_800F690C(arg2)) {
        actor->unk74_20 = 0;
    }
    return actor;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/suegg_entrypoint_12.s")
#else
/* NONMATCHING: boolean result kept in v1 (plus move v0,v1) instead of v0 */
s32 suegg_entrypoint_12(Actor *arg0)
{
    s32 ret;
    f32 sp28[3];
    f32 sp1C[3];

    ret = (s32)actor_getAdditionalMem(arg0, 0);
    if (func_800D3948()) {
        return 0;
    }
    if (((SuEggMem *)ret)->unk30 < 0.6f) {
        return 0;
    }
    func_8010D254(sp28);
    ml_getdiff_vec3f(sp1C, sp28, arg0->position);
    ret = sp28[1] < arg0->position[1];
    if (ret) {
        ret = arg0->position[1] < sp28[1] + 100.0f;
        if (ret) {
            ret = sp1C[0] * sp1C[0] + sp1C[2] * sp1C[2] < 4900.0f;
        }
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/egg/suegg_entrypoint_13.s")
#else
/* NONMATCHING: boolean result in v1/a0 and mem in a1 instead of v0/t6 and v1, plus move v0,v1 at the end */
s32 suegg_entrypoint_13(Actor *arg0)
{
    SuEggMem *mem;
    s32 ret;

    mem = actor_getAdditionalMem(arg0, 0);
    ret = 2.8f < mem->unk30;
    if (ret) {
        ret = _sueggmove_entrypoint_3(arg0) || (3.5f < mem->unk30);
    }
    return ret;
}
#endif

int suegg_entrypoint_14(Actor *arg0)
{
    SuEggMem *mem;
    f32 f;

    mem = actor_getAdditionalMem(arg0, 0);
    f = func_800C5190(func_800A940C(mem->unk3A));
    if (2.0f < f) {
        f = 2.0f;
    }
    return (f + f < mem->unk30) || !flag_getValue(0x662);
}

void suegg_entrypoint_15(s32 arg0) 
{
}
void suegg_entrypoint_16(Actor *arg0)
{
    SuEggMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk38 != 1) {
        if (mem->unk38 == 2) {
            mem->unk38 = 3;
            _sumissilehome_entrypoint_5(arg0, mem->unk14, 4500.0f, 1400.0f);
        }
        _sumissilehome_entrypoint_6(arg0, mem->unk14);
    }
    _sueggmove_entrypoint_9(arg0);
    func_80800064_suegg(arg0);
    suegg_entrypoint_22(arg0);
    mem->unk30 += time_getDelta();
}

s32 suegg_entrypoint_17(Actor *arg0, s32 arg1, s32 arg2)
{
    SuEggMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 5:
            mem->unk39_7 = 1;
            actor_disableCollision(arg0);
            return 1;
        case 0x2C:
            mem->unk39_6 = 1;
            actor_disableCollision(arg0);
            actor_mark_delete(arg0);
            return 1;
        case 0x92:
            mem->unk39_5 = 1;
            break;
        case 0x98:
            mem->unk39_6 = 1;
            break;
        case 0x9F:
            func_80800DC0_suegg(arg0, arg2);
            return 1;
        default:
            return 0;
    }
    return 1;
}

void suegg_entrypoint_18(Actor *arg0, f32 *arg1)
{
    ml_getdiff_vec3f(arg1, arg0->position, (f32 *)arg0->actorData);
}

void suegg_entrypoint_19(Actor *arg0, f32 *arg1)
{
    ml_vec3f_copy(arg1, (f32 *)arg0->actorData);
}

void suegg_entrypoint_20(Actor *arg0, f32 *arg1)
{
    ml_vec3f_copy(arg1, (f32 *)&arg0->actorData[4]);
}

void suegg_entrypoint_21(Actor *arg0, u32 *arg1)
{
    SuEggMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (func_800BF8E4() > 0) {
        mem->unk3C = func_800C8A98();
        func_800C8CB8(mem->unk3C, arg0->position);
        func_800C8E84(mem->unk3C, arg1);
        func_800C8E54(mem->unk3C, 80.0f, 450.0f);
        ml_vec3f_copy(mem->unk40, arg0->position);
    }
}

void suegg_entrypoint_22(Actor *arg0)
{
    SuEggMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk3C) {
        if (func_800E3E8C((s32)arg0->position, 450.0f) || func_800E3E8C((s32)mem->unk40, 450.0f)) {
            func_800C8CB8(mem->unk3C, arg0->position);
            ml_vec3f_copy(mem->unk40, arg0->position);
        }
    }
}

void suegg_entrypoint_23(Actor *arg0)
{
    func_8010D930(8, 0, arg0->position, D_80800E64_suegg);
}

s32 func_80800DC0_suegg(Actor *arg0, s32 arg1)
{
    if (func_800D3948() == 0) {
        if (func_800F6CC8(arg1)) {
            ((SuEggMem *)actor_getAdditionalMem(arg0, 0))->unk39_6 = 1;
            suegg_entrypoint_3((s32)arg0);
            return 1;
        }
    }
    return 0;
}
