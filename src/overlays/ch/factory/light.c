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

extern void func_80800778_chfactorylight(Actor*, f32*);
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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/light/func_80800038_chfactorylight.s")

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
        func_800DF5D8((s32)(mem->unk10 * arg0->unk54), (s32)(mem->unk14 * arg0->unk54), (s32)(mem->unk18 * arg0->unk54), 0xFF);
    }
    func_80101970(arg0);
    func_80101808(arg0, func_801015D0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/light/func_80800778_chfactorylight.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/light/func_808008E4_chfactorylight.s")
