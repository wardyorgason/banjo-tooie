#include "common.h"
#include "core1/mlmtx.h"
#include "core1/1E29B60.h"
#include "core2/1EB2840.h"
#include "core2/1ED8C80.h"
#include "core2/1EC8070.h"
#include "core2/1EDCA30.h"

void func_800ADFE0(s16);
void* func_800B26F0(void*);
void* func_800B27E0(void*);
void func_800ADD80(s16, void*);
void func_800ADEC4(s32, void*, s32, MtxF*);
void func_800DF744(s32, s32);
void func_800EFDE8(f32*, f32*, f32*);
s32 func_800BF340(f32*, f32*, f32*, s32, f32);
void func_80800834_chexploder(Actor*, u8*, f32*);
void func_8080067C_chexploder(Actor*, u8*, f32*);

s32 func_808002FC_chexploder(Actor*);
void func_80800154_chexploder(Actor*, s32);
s32 func_808000C0_chexploder(Actor*, s32, s32);
void chexploder_entrypoint_9(Actor*, s32, s32);
void func_80800A18_chexploder(Actor*);
void func_808010E0_chexploder(Actor*, Actor*, s32);
void _chexploder_entrypoint_1();
void _chexploder_entrypoint_2();
void func_80101FDC(Actor*, u32);
void func_801018A4();
s32 func_800E1610(s32, f32, f32, f32*);
s32 actor_disableCollision(Actor*);
void _chbaddiesetup_entrypoint_5(s32, s32, s32, s32, s32, s32);
void _chbaddiesetup_entrypoint_6(s32*, s32, s32, s32, s32, u32, Unk80132ED0*);

extern ActorData D_80801AE0_chexploder;
ActorData* chexploder_entrypoint_0()
{
    return &D_80801AE0_chexploder;
}
void func_8080000C_chexploder(s32 arg0) 
{
}
void func_80800014_chexploder(Actor* arg0)
{
    if (arg0->unk70_10 == 1) {
        if (func_808002FC_chexploder(arg0) == 0) {
            func_80101FDC(arg0, 2);
            _subaddiefade_entrypoint_3(arg0);
            func_8010A800(arg0, 2);
        }
    }
}

void func_80800078_chexploder(Actor* arg0)
{
    if (arg0->unk0->unk10) {
        func_800ADFE0(arg0->unk0->unk10);
        arg0->unk0->unk10 = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/func_808000C0_chexploder.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/func_80800154_chexploder.s")
#else
// NONMATCHING: stack slot of MtxF (sp+0x54 vs sp+0x58)
void func_80800154_chexploder(Actor* arg0, s32 arg1)
{
    MtxF mtx;
    void* model;
    f32* p;
    u8* mem;
    s32 obj;
    f32 inv;
    s32 i;

    model = func_800B27E0((void*)arg1);
    p = actor_getAdditionalMem(arg0, 1);
    mem = actor_getAdditionalMem(arg0, 0);
    func_801015D0(arg0);
    func_800ADD80(arg0->unk0->unk10, model);
    obj = func_800AE080(arg0->unk0->unk10);
    inv = 1.0f / arg0->scale;
    for (i = 0; i < *(s16*)(mem + 0xE); i++) {
        func_80019CD4();
        mlMtxTranslate(p[3], p[4], p[5]);
        mlMtxTranslate(p[0] * inv, p[1] * inv, p[2] * inv);
        mlMtxRotatePYR(p[9], p[10], p[11]);
        mlMtxTranslate(-p[3], -p[4], -p[5]);
        mlMtxGet(&mtx);
        func_800ADEC4(obj, model, *((u8*)p + 0x39), &mtx);
        p = (f32*)((u8*)p + 0x3C);
    }
    func_800DF72C(obj);
    for (i = 1; i <= mem[0x18]; i++) {
        func_800DF744(i, mem[0x18 + i]);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/func_808002FC_chexploder.s")
#else
// NONMATCHING: stack slot layout, flag tests as andi vs sll/bgez bitfield, byte vs halfword andi mask; same operations
s32 func_808002FC_chexploder(Actor* arg0)
{
    u8* mem;
    u8* e;
    s32 count;
    s32 i;
    s32 parity;
    s32 hit;
    f32 dt;
    f32 mag;
    f32 sp9C[3];
    f32 sp90[3];
    f32 sp84[3];
    f32 sp78[3];
    f32 sp6C[3];
    f32 spB4[3];

    mem = actor_getAdditionalMem(arg0, 0);
    e = actor_getAdditionalMem(arg0, 1);
    count = 0;
    dt = time_getDelta();
    parity = func_8001210C(1);
    *(f32*)(mem + 0x5C) += dt;
    for (i = 0; i < *(s16*)(mem + 0xE); i++, e += 0x3C) {
        if (!(*(u32*)(e + 0x34) & 0x4000)) {
            continue;
        }
        *(f32*)(e + 0x24) += (f32)*(s16*)(e + 0x30) * dt;
        *(f32*)(e + 0x2C) += (f32)*(s16*)(e + 0x32) * dt;
        *(f32*)(e + 0x1C) += dt * (f32)*(s16*)(e + 0x34);
        ml_getScaledVec3f(sp90, (f32*)(e + 0x18), dt + dt);
        ml_getScaledVec3f(sp84, (f32*)(e + 0x18), dt);
        ml_getScaledVec3f(sp9C, (f32*)(e + 0xC), arg0->scale);
        ml_vec3f_add(sp9C, (f32*)e);
        ml_vec3f_add(sp9C, arg0->position);
        ml_vec3f_copy(sp78, sp9C);
        ml_vec3f_copy(sp6C, sp9C);
        ml_vec3f_add(sp6C, sp90);
        if (12250000.0f < ml_vec3f_distance_sq(sp6C, arg0->position)) {
            *(u8*)(e + 0x36) &= 0xBF;
            continue;
        }
        if (*(s16*)(e + 0x36) >= 0) {
            if (parity == (i & 1)) {
                hit = func_800BF340(sp78, sp6C, spB4, arg0->unk14, (f32)*(s16*)(mem + 0xC));
            } else {
                hit = 0;
            }
            if (hit != 0) {
                if (*(u32*)(e + 0x34) & 0x2000) {
                    mag = ml_vec3f_magnitude((f32*)(e + 0x18));
                    func_800EFDE8((f32*)(e + 0x18), (f32*)(e + 0x18), spB4);
                    ml_vec3f_set_length((f32*)(e + 0x18), mag * 0.35f);
                    *(s16*)(e + 0x30) = (s16)((f32)*(s16*)(e + 0x30) * 0.35f);
                    *(s16*)(e + 0x32) = (s16)((f32)*(s16*)(e + 0x32) * 0.35f);
                    *(u8*)(e + 0x38) += 1;
                    if (*(s16*)(mem + 0x10) < *(u8*)(e + 0x38) || (dt * mag) + (dt * mag) < 10.0f) {
                        *(u8*)(e + 0x36) &= 0xBF;
                        continue;
                    }
                    func_8080067C_chexploder(arg0, e, sp6C);
                }
            } else {
                if (!(*(u32*)(e + 0x34) & 0x2000)) {
                    *(u8*)(e + 0x36) |= 0x20;
                }
            }
        }
        ml_vec3f_add((f32*)e, sp84);
        func_80800834_chexploder(arg0, e, sp6C);
        count++;
    }
    return count;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/func_8080067C_chexploder.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/func_80800834_chexploder.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/func_80800A18_chexploder.s")
#else
// NONMATCHING: instruction order only (sb/li t4 stores vs float setup); same instructions
void func_80800A18_chexploder(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    *(s16*)(mem + 0x0) = 0x320;
    *(s16*)(mem + 0x2) = 0x3E8;
    *(s16*)(mem + 0x4) = 0xC8;
    *(s16*)(mem + 0x6) = 0x12C;
    *(s16*)(mem + 0x8) = -0x41A;
    *(s16*)(mem + 0xA) = -0x3B6;
    *(s16*)(mem + 0x10) = 4;
    *(u8*)(mem + 0x18) = 0;
    *(u8*)(mem + 0x12) = 0;
    *(u8*)(mem + 0x13) = 0;
    *(s16*)(mem + 0xC) = arg0->scale * 30.0f;
    *(f32*)(mem + 0x58) = 1.0f;
    chexploder_entrypoint_9(arg0, 1, 0);
    chexploder_entrypoint_9(arg0, 2, 1);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/func_80800AC8_chexploder.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/func_80800D7C_chexploder.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/func_80800F74_chexploder.s")

void func_808010E0_chexploder(Actor* arg0, Actor* arg1, s32 arg2)
{
    if (arg2 & 2) {
        func_800E1610(0, 30.0f, 0.9f, arg0->position);
    }
    if (arg2 & 1) {
        func_80018820(0, 3.0f, 0.25f);
    }
    if (arg1 != NULL && (arg2 & 8)) {
        actor_mark_delete(arg1);
    }
    if (arg2 & 0x40) {
        *(u8*)((u8*)arg0 + 0x65) &= ~1;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/func_80801188_chexploder.s")
#else
// NONMATCHING: register numbers only (t6/t7/t8/t9 vs t7/t8/t9/t0)
void func_80801188_chexploder(Actor* arg0, u8* arg1, s32 arg2)
{
    if (func_800B26F0(arg1) != 0) {
        *(u8*)((u8*)arg0 + 0x70) |= 1;
        *(u8*)((u8*)arg0 + 0x71) &= ~0x20;
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/chexploder_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/chexploder_entrypoint_2.s")

void chexploder_entrypoint_3(Actor* arg0, f32* arg1, u32 arg2)
{
    f32 sp24[3];

    if (arg1 != NULL) {
        ml_vec3f_copy(sp24, arg1);
    } else {
        func_80103DFC(arg0, sp24);
    }
    if (arg2 & 4) {
        actor_disableCollision(arg0);
    }
    _chbaddiesetup_entrypoint_5((s32)_chexploder_entrypoint_1, (s32)arg0->unk0,
                                *(s32*)&sp24[0], *(s32*)&sp24[1],
                                *(s32*)&sp24[2], arg2);
}

void chexploder_entrypoint_3(Actor*, f32*, u32);

void chexploder_entrypoint_4(Actor* arg0, s16* arg1, s32 arg2)
{
    f32 sp1C[3];

    ml_vec3s_to_vec3f(sp1C, arg1);
    chexploder_entrypoint_3(arg0, sp1C, arg2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/chexploder_entrypoint_5.s")

void chexploder_entrypoint_6(Actor* arg0, f32 arg1, f32 arg2)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    *(s16*)(mem + 0x0) = arg1;
    *(s16*)(mem + 0x2) = arg2;
}

void chexploder_entrypoint_7(Actor* arg0, f32 arg1, f32 arg2)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    *(s16*)(mem + 0x8) = arg1;
    *(s16*)(mem + 0xA) = arg2;
}

void chexploder_entrypoint_8(Actor* arg0, f32 arg1, f32 arg2)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    *(s16*)(mem + 0x4) = arg1;
    *(s16*)(mem + 0x6) = arg2;
}

void chexploder_entrypoint_9(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    *(u8*)(mem + arg1 + 0x18) = arg2;
    if (*(u8*)(mem + 0x18) < arg1) {
        *(u8*)(mem + 0x18) = arg1;
    }
}

typedef struct {
    /* 0x00 */ u8 pad00[0x36];
    /* 0x36 */ u8 unk36;
    /* 0x37 */ u8 pad37[2];
    /* 0x39 */ u8 unk39;
    /* 0x3A */ u8 pad3A[2];
} ExploderEntry; /* size 0x3C */

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/chexploder_entrypoint_10.s")
#else
// NONMATCHING: register names and one base register only (s0 vs v0 at `lh v1,0(s0)`)
void chexploder_entrypoint_10(Actor* arg0, s16* arg1)
{
    u8* mem0 = actor_getAdditionalMem(arg0, 0);
    ExploderEntry* entry = actor_getAdditionalMem(arg0, 1);
    s16* p;
    s32 i;
    s32 found;

    for (i = 0; i < *(s16*)(mem0 + 0xE); i++) {
        found = 0;
        p = arg1;
        for (; *p != -1; p++) {
            if (entry->unk39 == *p) {
                found = 1;
                break;
            }
        }
        entry->unk36 = ((found << 6) & 0x40) | (entry->unk36 & 0xFFBF);
        entry++;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/chexploder_entrypoint_11.s")
#else
// NONMATCHING: one base register only (`lh v1,0(s0)` vs `lh v1,0(v0)`)
void chexploder_entrypoint_11(Actor* arg0, s16* arg1)
{
    u8* mem0 = actor_getAdditionalMem(arg0, 0);
    ExploderEntry* entry = actor_getAdditionalMem(arg0, 1);
    s16* p;
    s32 i;

    for (i = 0; i < *(s16*)(mem0 + 0xE); i++) {
        for (p = arg1; *p != -1; p++) {
            if (entry->unk39 == *p) {
                entry->unk36 &= 0xFFBF;
                break;
            }
        }
        entry++;
    }
}
#endif

void chexploder_entrypoint_12(Actor* arg0, s32 arg1)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    *(s16*)(mem + 0xC) = arg0->scale * (f32)arg1;
}

void chexploder_entrypoint_13(Actor* arg0, s32 arg1)
{
    *(u8*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x12) = arg1;
}

void chexploder_entrypoint_14(Actor* arg0, s32 arg1)
{
    *(s16*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x10) = arg1;
}

void chexploder_entrypoint_15(Actor* arg0, s32 arg1, f32 arg2)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    mem[0x13] = arg1;
    *(f32*)(mem + 0x58) = arg2;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/chexploder_entrypoint_16.s")
#else
// NONMATCHING: same instructions, register choice only (t6 vs v1)
void chexploder_entrypoint_16(Actor* arg0, s32 arg1)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    u16 temp = *(u16*)(mem + 0x16);

    *(s16*)(mem + 0x14) = arg1;
    func_80103140(arg0, arg1 & 0xFFFF, temp);
}
#endif
