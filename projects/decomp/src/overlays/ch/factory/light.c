#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1E97EF0.h"
#include "core2/1EA1DA0.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECBCC0.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDED00.h"
#include "core2/1EDFED0.h"
#include "core2/1EE4020.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
} ChFactoryLightMem;

typedef struct {
    /* 0x00 */ s32 unk0[2];
    /* 0x08 */ f32 unk8[2];
    /* 0x10 */ s32 unk10[3];
} ChFactoryLightMem2;

extern void func_80800778_chfactorylight(Actor*, s32*);
extern void func_80800830_chfactorylight(Actor*);
extern void func_808008E4_chfactorylight(Actor*);
extern s32 func_800F3214(s32*, s32*, s32*, f32);
extern s32 _subaddiezone_entrypoint_1(Actor*);
extern void _glid_entrypoint_0(s32, s32, void*, Unk80132ED0*);

extern ActorData D_80800B90_chfactorylight;
ActorData* chfactorylight_entrypoint_0()
{
    return &D_80800B90_chfactorylight;
}

void func_8080000C_chfactorylight(Actor* arg0)
{
    func_80800830_chfactorylight(arg0);
    func_8010A800(arg0, 2);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/light/func_80800038_chfactorylight.s")
#else
// NONMATCHING: frame 128 vs 120 (stack slot offsets), commutative fp operand order (delta*data7, rot+sum), .rodata vs R_ labels
extern void _chfactorylight_entrypoint_1(s32, u8*, u8*, s32, Unk80132ED0*);

void func_80800038_chfactorylight(Actor* arg0)
{
    s32 sp6C[3];
    ChFactoryLightMem2* mem;
    f32 sp58[3];
    f32 delta;
    s32 sp50;
    s32 sp44[3];
    f32* pos;
    s32* p;
    s32 i;
    s32 state;

    mem = actor_getAdditionalMem(arg0, 0);
    delta = time_getDelta();
    pos = arg0->position;
    ml_vec3f_copy(sp58, pos);
    ml_translateAngleDist(sp58, arg0->rotation[1], arg0->scale * 300.0f);
    sp50 = func_800E3E8C((s32)sp58, arg0->scale * 1300.0f);
    state = arg0->unk70_10;
    switch (state) {
    case 1:
        ml_vec3i_copy_dupe(sp6C, mem->unk10);
        arg0->unk54 = 1.0f;
        break;
    case 2:
        ml_vec3i_clear(sp6C);
        arg0->unk54 = 0.0f;
        break;
    case 3:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            func_80101FDC(arg0, 1);
        }
        arg0->unk54 = ml_map_f(arg0->unk58, 5.0f, 0.0f, 0.0f, 1.0f);
        ml_vec3i_clear(sp44);
        func_800F3214(sp6C, sp44, mem->unk10, arg0->unk54);
        break;
    }
    arg0->rotation[2] = ml_normalizeAngle_f(arg0->rotation[2] + ((f32*)arg0->actorData)[7] * delta * arg0->unk54);
    if (arg0->unk78 != 0) {
        if (!_subaddiezone_entrypoint_1(arg0)) {
            sp50 = 0;
        }
    }
    i = 0;
    p = (s32*)mem;
    do {
        *(f32*)((u8*)p + 8) = ml_normalizeAngle_f(*(f32*)((u8*)p + 8) + ((f32*)arg0->actorData)[7] * delta * arg0->unk54);
        func_800EEC30(sp58, *(f32*)((u8*)p + 8), arg0->rotation[1] + 90.0f, arg0->scale * 500.0f);
        ml_vec3f_add(sp58, pos);
        ml_translateAngleDist(sp58, arg0->rotation[1], arg0->scale * 300.0f);
        if (sp50 != 0) {
            func_800C8CB8(*p, sp58);
            func_800C8E84(*p, (u32*)sp6C);
        }
        i += 4;
        p = (s32*)((u8*)p + 4);
    } while (i != 8);
    if (arg0->unk7C_12) {
        if (func_801065A4(arg0)) {
            _glid_entrypoint_0((s32)func_801065A4(arg0), 1, &_chfactorylight_entrypoint_1, arg0->unk0);
        }
    }
    if (map_getCurrent() == 0x10D) {
        state = arg0->unk70_10;
        if ((state == 3) || (state == 1)) {
            if (func_800D9154(&((f32*)arg0->actorData)[3], 1.3f)) {
                func_800C4140(((u32)(ml_mapNormal_f(arg0->unk54, 0.9f, 1.1f) * 1023.0f) << 21) + 0x1F4566, arg0->position, 0x138800FA);
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/light/func_80800408_chfactorylight.s")
#else
// NONMATCHING: instruction order of the loop prologue only
void func_80800408_chfactorylight(Actor* arg0)
{
    s32* ptr;
    s32 i;

    ptr = actor_getAdditionalMem(arg0, 0);
    i = 0;
    do {
        if (*ptr != 0) {
            func_800C8B84(*ptr);
            *ptr = 0;
        }
        i += 4;
        ptr++;
    } while (i != 8);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/light/chfactorylight_entrypoint_1.s")
#else
// NONMATCHING: register allocation only
void chfactorylight_entrypoint_1(s32 arg0, u8* arg1, u8* arg2, s32 arg3, Unk80132ED0* arg4)
{
    u8* end;
    Actor* actor;
    u32 v;

    actor = func_80106790(arg4);
    end = arg2 + arg3 * 16;
    while (arg2 < end) {
        v = arg1[0xF];
        arg1 += 16;
        arg2[0xF] = (u32)((f32)v * actor->unk54);
        arg2 += 16;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/light/func_8080057C_chfactorylight.s")
#else
// NONMATCHING: register allocation, delay-slot filling and rodata label of 1.3f
s32 func_8080057C_chfactorylight(Actor* arg0, s32 arg1, s32 arg2)
{
    ChFactoryLightMem* mem;
    s32* ptr;
    s32 i;
    s32 s3;

    switch (arg1) {
    case 10:
        s3 = arg2 ? 1 : 0;
        mem = actor_getAdditionalMem(arg0, 0);
        if (arg0->unk7E >= 0) {
            func_808008E4_chfactorylight(arg0);
            *(u8*)((u8*)arg0 + 0x7E) |= 0x80;
        }
        if (map_getCurrent() == 0x10D) {
            func_80101FDC(arg0, s3 ? 3 : 2);
            arg0->unk58 = 5.0f;
            ((f32*)arg0->actorData)[3] = 1.3f;
        } else {
            func_80101FDC(arg0, s3 ? 1 : 2);
        }
        ptr = (s32*)mem;
        i = 0;
        do {
            func_800C8FE0(*ptr, s3);
            i += 4;
            ptr++;
        } while (i != 8);
        return 1;
    case 0x95:
        func_808008E4_chfactorylight(arg0);
        return 1;
    }
    return 0;
}
#endif

void func_808006B8_chfactorylight(Actor* arg0, s32 arg1)
{
    ChFactoryLightMem* mem;
    s32 state;

    mem = actor_getAdditionalMem(arg0, 0);
    state = arg0->unk70_10;
    if ((state == 1) || (state == 3)) {
        func_800DF5D8((s32)(((ChFactoryLightMem2*)mem)->unk10[0] * arg0->unk54), (s32)(((ChFactoryLightMem2*)mem)->unk10[1] * arg0->unk54), (s32)(((ChFactoryLightMem2*)mem)->unk10[2] * arg0->unk54), 0xFF);
    }
    func_80101970(arg0);
    func_80101808(arg0, func_801015D0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/light/func_80800778_chfactorylight.s")
#else
// NONMATCHING: jump table label/rodata position; scheduling of three srl
void func_80800778_chfactorylight(Actor* arg0, s32* arg1)
{
    u32 color;

    switch (arg0->unk6C_0) {
    case 0:
        color = 0xFFFF2000;
        break;
    case 1:
        color = 0x20FF0000;
        break;
    case 2:
        color = 0xFF202000;
        break;
    case 3:
        color = 0x0096FF00;
        break;
    case 4:
        color = 0x20FFFF00;
        break;
    case 5:
        color = 0xFF802000;
        break;
    case 6:
        color = 0xFF60FF00;
        break;
    case 7:
        color = 0xFFFFFF00;
        break;
    default:
        color = 0xFFFF2000;
        break;
    }
    arg1[0] = (color & 0xFF000000) >> 24;
    arg1[1] = (color & 0xFF0000) >> 16;
    arg1[2] = (color & 0xFF00) >> 8;
}
#endif

void func_80800830_chfactorylight(Actor* arg0)
{
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];

    ml_vec3f_copy(sp3C, arg0->position);
    ml_translateAngleDist(sp3C, arg0->rotation[1], 100.0f);
    ml_vec3f_copy(sp30, arg0->position);
    ml_translateAngleDist(sp30, arg0->rotation[1], -200.0f);
    if (func_800BEF00(sp3C, sp30, sp24, arg0->unk14)) {
        ml_vec3f_copy(arg0->position, sp30);
        ml_translateAngleDist(arg0->position, arg0->rotation[1], arg0->scale * 5.0f);
        func_80103014(arg0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/light/func_808008E4_chfactorylight.s")
#else
// NONMATCHING: one stack slot and the rodata label of 1.3f only
void func_808008E4_chfactorylight(Actor* arg0)
{
    ChFactoryLightMem2* mem;
    s32 idx;
    s32 i;
    f32 sp84[4];
    f32 ang;

    mem = actor_getAdditionalMem(arg0, 0);
    idx = (s32)(arg0->unk74_7) - 0x32;
    if (idx < 0 || idx >= 8) {
        idx = 0;
    }
    arg0->unk6C_0 = idx;
    ((f32*)arg0->actorData)[7] = (f32)rand_iBounded(200, 300);
    func_80800778_chfactorylight(arg0, mem->unk10);
    i = 0;
    do {
        mem->unk0[i] = func_800C8A98();
        ang = (f32)i * 180.0f;
        mem->unk8[i] = ang;
        func_800C8E84(mem->unk0[i], (u32*)mem->unk10);
        func_800EEC30(sp84, ang, arg0->rotation[1] + 90.0f, arg0->scale * 500.0f);
        ml_vec3f_add(sp84, arg0->position);
        ml_translateAngleDist(sp84, arg0->rotation[1], arg0->scale * 300.0f);
        func_800C8CB8(mem->unk0[i], sp84);
        func_800C8E54(mem->unk0[i], arg0->scale * 350.0f, arg0->scale * 800.0f);
        i++;
    } while (i != 2);
    if (map_getCurrent() == 0x10D) {
        if (flag_getValue(0x1BD)) {
            func_80101FDC(arg0, 1);
            func_800C8FE0(mem->unk0[0], 1);
            func_800C8FE0(mem->unk0[1], 1);
            ((f32*)arg0->actorData)[3] = 1.3f;
        } else {
            func_80101FDC(arg0, 2);
            func_800C8FE0(mem->unk0[0], 0);
            func_800C8FE0(mem->unk0[1], 0);
        }
    }
}
#endif
