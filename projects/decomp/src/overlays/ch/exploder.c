#include "common.h"
#include "core1/mlmtx.h"
#include "core1/1E29B60.h"
#include "core2/1EB2840.h"
#include "core2/1ED8C80.h"
#include "core2/1EC8070.h"
#include "core2/1EDCA30.h"

typedef struct {
    u8 pad0[0x34];
    u32 pad34 : 16;
    u32 flag8000 : 1;
    u32 flag4000 : 1;
    u32 flag2000 : 1;
    u32 pad34b : 13;
} ExploderPart;

void func_800ADFE0(s16);
void* func_800B26F0(void*);
void* func_800B27E0(void*);
void func_800ADD80(s16, void*);
void func_800ADEC4(s32, void*, s32, MtxF*);
void func_800DF744(s32, s32);
void func_800EFDE8(f32*, f32*, f32*);
void func_8008C238(s16, void*, s32);
void func_8008C200(s16, void*, s32);
s32 func_800AE124(s16);
void* _dbskeleton_entrypoint_4(s32, s32);
void* func_800ADE50(s32, void*, s32);
void func_800F2C1C(void*, f32*);
s32 func_800AE630(s32, void*, s32, void*);
void func_800EF5A0(f32*, f32*, f32, f32, f32);
void func_800F18FC(f32*, f32*, f32*);
void func_800EEBF0(f32*, f32*, f32);
Actor* func_801084B0(s32, Actor**);
Actor* func_80106790(Unk80132ED0*);
void func_80108944(Actor*, Actor*);
void func_80103140(Actor*, u32, u16);
void func_80101074(void*);
s32 func_800AE020(void);
void func_80800AC8_chexploder(Actor*, Actor*, f32*, u32);
void func_80800D7C_chexploder(Actor*, Actor*, f32*, u32);
void func_80800F74_chexploder(Actor*, s32);
void func_808010E0_chexploder(Actor*, Actor*, s32);
Actor* func_80108474(u32, f32*, s32);
void func_80801188_chexploder(Actor*, u8*, s32);
s32 _dbskeleton_entrypoint_0(void*);
s32 _dbskeleton_entrypoint_2(void*, s32, f32*);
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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/func_808000C0_chexploder.s")
#else
// NONMATCHING: original spills arg2 to its home slot (sw a2,0x20) and reloads it for the call; yours keeps it in a2
s32 func_808000C0_chexploder(arg0, arg1, arg2) Actor* arg0; s32 arg1; s32 arg2;
{
    u8* mem;

    switch (arg1) {
    case 0xAB:
        func_801018A4(arg0, func_80101080());
        break;
    case 0x1F:
        func_80800154_chexploder(arg0, arg2);
        break;
    case 0x95:
        mem = actor_getAdditionalMem(arg0, 0);
        func_80103140(arg0, *(u16*)(mem + 0x14), *(u16*)(mem + 0x16));
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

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
// NONMATCHING: stack slot layout (locals 4-12 bytes off), temp regs, .rodata vs R_ label; same operations
s32 func_808002FC_chexploder(Actor* arg0)
{
    u8* mem;
    u8* e;
    s32 i;
    s32 hit;
    f32 dt;
    f32 mag;
    s32 count;
    f32 spB4[3];
    s32 parity;
    f32 sp9C[3];
    f32 sp90[3];
    f32 sp84[3];
    f32 sp78[3];
    f32 sp6C[3];

    mem = actor_getAdditionalMem(arg0, 0);
    e = actor_getAdditionalMem(arg0, 1);
    count = 0;
    dt = time_getDelta();
    parity = func_8001210C(1);
    *(f32*)(mem + 0x5C) += dt;
    for (i = 0; i < *(s16*)(mem + 0xE); i++, e += 0x3C) {
        if (!((ExploderPart*)e)->flag4000) {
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
            ((ExploderPart*)e)->flag4000 = 0;
            continue;
        }
        if (*(s16*)(e + 0x36) >= 0) {
            if (parity == (i & 1)) {
                hit = func_800BF340(sp78, sp6C, spB4, arg0->unk14, (f32)*(s16*)(mem + 0xC));
            } else {
                hit = 0;
            }
            if (hit != 0) {
                if (((ExploderPart*)e)->flag2000) {
                    mag = ml_vec3f_magnitude((f32*)(e + 0x18));
                    func_800EFDE8((f32*)(e + 0x18), (f32*)(e + 0x18), spB4);
                    ml_vec3f_set_length((f32*)(e + 0x18), mag * 0.35f);
                    *(s16*)(e + 0x30) = (s16)((f32)*(s16*)(e + 0x30) * 0.35f);
                    *(s16*)(e + 0x32) = (s16)((f32)*(s16*)(e + 0x32) * 0.35f);
                    *(u8*)(e + 0x38) += 1;
                    if (*(s16*)(mem + 0x10) < *(u8*)(e + 0x38) || (dt * mag) + (dt * mag) < 10.0f) {
                        ((ExploderPart*)e)->flag4000 = 0;
                        continue;
                    }
                    func_8080067C_chexploder(arg0, e, sp6C);
                }
            } else {
                if (!(((ExploderPart*)e)->flag2000)) {
                    ((ExploderPart*)e)->flag2000 = 1;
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

extern s16 D_80801B28_chexploder[][5];
extern s32 D_80801BA0_chexploder[];
void func_8010D930(s32, s32, f32*, s32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/func_8080067C_chexploder.s")
#else
// NONMATCHING: frame 64 vs 56, registers, spill slots, .rodata vs R_ label; same operations
void func_8080067C_chexploder(Actor* arg0, u8* arg1, f32* arg2)
{
    u8* mem;
    s16* e;
    f32 r;
    f32 step;
    s32 a;
    s32 b;

    mem = actor_getAdditionalMem(arg0, 0);
    if (*(f32*)(mem + 0x5C) < 0.1f) {
        return;
    }
    if (mem[0x12] != 0 && mem[0x56] == 0) {
        a = mem[0x12] - 1;
        e = D_80801B28_chexploder[a];
        a = e[0];
        b = e[1];
        r = rand_fBounded((f32)e[2] * 0.00390625f, (f32)e[3] * 0.00390625f);
        step = (f32)e[4] * 0.00390625f;
        func_800C4B7C(a);
        func_800C4B64(r - ((f32)arg1[0x38] - 1.0f) * step);
        func_800C4B70(b - arg1[0x38] * 4000 + 4000);
        func_8010D930(7, *(u32*)((u8*)arg0 + 0x70) & 1, arg2, D_80801BA0_chexploder);
        if (*(s16*)(mem + 0x54) & 0x100) {
            mem[0x56] = 1;
        }
    }
    *(f32*)(mem + 0x5C) = 0.0f;
}
#endif

extern s32 D_80801BB0_chexploder[];
extern s32 D_80801BD8_chexploder[];
extern s32 D_80801BE4_chexploder[];
extern s32 D_80801BF0_chexploder[];
extern s32 D_80801C00_chexploder[];
s32 func_800B5BE4(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
f32 ml_vec3f_magnitude_sq(f32[3]);

void func_80800834_chexploder(Actor* arg0, u8* arg1, f32* arg2)
{
    u8* mem;
    s32 o1;
    s32 o2;
    s32 o3;
    s32 o4;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg1[0x38] >= 3) {
        return;
    }
    if (ml_vec3f_magnitude_sq((f32*)(arg1 + 0x18)) < 90000.0f) {
        return;
    }
    switch (mem[0x13]) {
    case 1:
        o1 = func_800B5BE4(0x18);
        func_800BABB8(o1, arg2, NULL, *(f32*)(mem + 0x58), D_80801BB0_chexploder);
        func_800BABB8(o1, arg2, NULL, *(f32*)(mem + 0x58), D_80801BD8_chexploder);
        break;
    case 2:
        o2 = func_800B5BE4(0x18);
        func_800BABB8(o2, arg2, NULL, *(f32*)(mem + 0x58), D_80801BB0_chexploder);
        func_800BABB8(o2, arg2, NULL, *(f32*)(mem + 0x58), D_80801BE4_chexploder);
        break;
    case 3:
        o3 = func_800B5BE4(0x18);
        func_800BABB8(o3, arg2, NULL, *(f32*)(mem + 0x58), D_80801BB0_chexploder);
        func_800BABB8(o3, arg2, NULL, *(f32*)(mem + 0x58), D_80801BF0_chexploder);
        break;
    case 4:
        o4 = func_800B5BE4(0x18);
        func_800BABB8(o4, arg2, NULL, *(f32*)(mem + 0x58), D_80801BB0_chexploder);
        func_800BABB8(o4, arg2, NULL, *(f32*)(mem + 0x58), D_80801C00_chexploder);
        break;
    }
}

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/func_80800AC8_chexploder.s")
#else
// NONMATCHING: register choice (s7/s8 swapped), arg3 reload in v0, frame size 0x90 vs 0x88, .rodata vs R_
void func_80800AC8_chexploder(Actor* arg0, Actor* arg1, f32* arg2, u32 arg3)
{
    u8* mem;
    u8* p;
    void* model;
    void* anim;
    s32 obj;
    s32 i;
    f32 sp6C[3];
    f32 sp60[3];

    mem = actor_getAdditionalMem(arg0, 0);
    model = func_800B27E0((void*)func_801039E4(arg0->unk0));
    anim = func_80104248(arg1);
    func_8008C238(arg0->unk0->unk10, model, func_8008AEDC(anim));
    *(s16*)(mem + 0xE) = func_800AE124(arg0->unk0->unk10);
    p = (u8*)func_80100074(arg0, 1, *(s16*)(mem + 0xE) * 60);
    obj = func_800AE080(arg0->unk0->unk10);
    for (i = 0; i < *(s16*)(mem + 0xE); i++) {
        p[0x39] = (u8)(s32)_dbskeleton_entrypoint_4((s32)model, i);
        func_800F2C1C(func_800ADE50(obj, model, p[0x39]), (f32*)(p + 0x24));
        p += 0x3C;
    }
    p = actor_getAdditionalMem(arg0, 1);
    func_8008C200(arg0->unk0->unk10, model, func_8008AEDC(anim));
    obj = func_800AE080(arg0->unk0->unk10);
    for (i = 0; i < *(s16*)(mem + 0xE); i++) {
        func_800AE630(obj, model, p[0x39], p + 0xC);
        func_800EF5A0(sp60, arg0->rotation, *(f32*)(p + 0xC), *(f32*)(p + 0x10), *(f32*)(p + 0x14));
        ml_vec3f_apply_scale(sp60, arg0->scale);
        ml_vec3f_add(sp60, arg0->position);
        func_800F18FC(arg2, sp60, sp6C);
        ml_vec3f_clear((f32*)p);
        func_800EEBF0((f32*)(p + 0x18), sp6C, 1000.0f);
        if (arg3 & 0x10) {
            ((ExploderPart*)p)->flag8000 = 1;
        }
        if (p[0x39] == 3) {
            if (arg3 & 0x20) {
                ((ExploderPart*)p)->flag4000 = 1;
            } else {
                ((ExploderPart*)p)->flag4000 = 0;
            }
        } else {
            ((ExploderPart*)p)->flag4000 = 1;
        }
        p += 0x3C;
    }
    *(f32*)(mem + 0x5C) = 1e10f;
    ml_vec3f_clear(arg0->rotation);
    actor_getAdditionalMem(arg0, 1);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/func_80800D7C_chexploder.s")
#else
// NONMATCHING: temp register (arg3 reload in v0 vs t4), .rodata vs R_ label
void func_80800D7C_chexploder(Actor* arg0, Actor* arg1, f32* arg2, u32 arg3)
{
    u8* mem;
    u8* p;
    void* model;
    s32 i;
    f32 sp6C[3];
    f32 sp60[3];

    mem = actor_getAdditionalMem(arg0, 0);
    model = func_800B27E0((void*)func_801039E4(arg0->unk0));
    *(s16*)(mem + 0xE) = _dbskeleton_entrypoint_0(model);
    p = (u8*)func_80100074(arg0, 1, *(s16*)(mem + 0xE) * 60);
    for (i = 0; i < *(s16*)(mem + 0xE); i++) {
        p[0x39] = (u8)(s32)_dbskeleton_entrypoint_4((s32)model, i);
        _dbskeleton_entrypoint_2(model, p[0x39], (f32*)(p + 0xC));
        ml_vec3f_clear((f32*)p);
        ml_vec3f_sum(sp60, (f32*)(p + 0xC), arg0->position);
        func_800F18FC(arg2, sp60, sp6C);
        func_800EEBF0((f32*)(p + 0x18), sp6C, 1000.0f);
        *(f32*)(p + 0x24) = 0.0f;
        *(f32*)(p + 0x28) = arg0->rotation[1];
        *(f32*)(p + 0x2C) = 0.0f;
        if (arg3 & 0x10) {
            ((ExploderPart*)p)->flag8000 = 1;
        }
        if (p[0x39] == 3) {
            if (arg3 & 0x20) {
                ((ExploderPart*)p)->flag4000 = 1;
            } else {
                ((ExploderPart*)p)->flag4000 = 0;
            }
        } else {
            ((ExploderPart*)p)->flag4000 = 1;
        }
        p += 0x3C;
    }
    *(f32*)(mem + 0x5C) = 1e10f;
    ml_vec3f_clear(arg0->rotation);
}
#endif

void func_80800F74_chexploder(Actor* arg0, s32 arg1)
{
    u8* mem;
    u8* p;
    s32 i;
    f32 f20;
    f32 f22;
    f32 f24;
    f32 f26;

    mem = actor_getAdditionalMem(arg0, 0);
    p = actor_getAdditionalMem(arg0, 1);
    for (i = 0; i < *(s16*)(mem + 0xE); i++, p += 0x3C) {
        if (!((ExploderPart*)p)->flag4000) {
            continue;
        }
        f20 = rand_fBounded((f32)*(s16*)(mem + 0), (f32)*(s16*)(mem + 2));
        f22 = rand_fBounded((f32)*(s16*)(mem + 8), (f32)*(s16*)(mem + 0xA));
        f24 = rand_fBounded((f32)*(s16*)(mem + 4), (f32)*(s16*)(mem + 6));
        f26 = rand_fBounded((f32)*(s16*)(mem + 4), (f32)*(s16*)(mem + 6));
        ml_vec3f_set_length((f32*)(p + 0x18), f20);
        ml_vec3f_set_length((f32*)(p + 0x18), f20);
        *(s16*)(p + 0x34) = (s16)f22;
        *(s16*)(p + 0x30) = (s16)f24;
        *(s16*)(p + 0x32) = (s16)f26;
    }
}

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/chexploder_entrypoint_1.s")
#else
// NONMATCHING: original also spills a0 (frame 56 vs 48, all stack offsets shift by 4 or 8); same operations
void chexploder_entrypoint_1(Unk80132ED0* arg0, f32 arg1, f32 arg2, f32 arg3, u32 arg4)
{
    Actor* sp30;
    Actor* spawn;
    u8* mem;

    sp30 = func_80106790(arg0);
    spawn = func_801084B0(0x1FF, &sp30);
    mem = actor_getAdditionalMem(spawn, 0);
    *(f32*)&spawn->actorData[0] = arg1;
    *(f32*)&spawn->actorData[1] = arg2;
    *(f32*)&spawn->actorData[2] = arg3;
    ml_vec3f_copy(spawn->rotation, sp30->rotation);
    spawn->scale = sp30->scale;
    if (spawn->unk0->unk10 == 0) {
        spawn->unk0->unk10 = func_800AE020();
    }
    *(u16*)(mem + 0x14) = sp30->unk0->unk14;
    *(u16*)(mem + 0x16) = sp30->unk0->unk16;
    *(s16*)(mem + 0x54) = arg4;
    sp30->unk64_16 = 0;
    func_80108944(spawn, sp30);
    func_80801188_chexploder(spawn, (u8*)func_801039E4(sp30->unk0), (s32)sp30);
    spawn->unk74_25 = 0;
    func_80103140(spawn, *(u16*)(mem + 0x14), *(u16*)(mem + 0x16));
    func_80800A18_chexploder(spawn);
    if (func_80104248(sp30) != 0) {
        func_80800AC8_chexploder(spawn, sp30, (f32*)spawn->actorData, arg4);
    } else {
        func_80800D7C_chexploder(spawn, sp30, (f32*)spawn->actorData, arg4);
    }
    func_80101074(spawn->unk0);
    event_sendToActor(sp30, 0x90, *(u16*)(mem + 0x14));
    func_80800F74_chexploder(spawn, (s32)sp30);
    func_808010E0_chexploder(spawn, sp30, arg4);
}
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    f32 unk8;
} ExploderArgs;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/chexploder_entrypoint_2.s")
#else
// NONMATCHING: stack spill slots of locals (model/scale/mem), frame layout and scheduling; same operations
void chexploder_entrypoint_2(Unk80132ED0* arg0, ExploderArgs arg1, f32 arg4, u32 arg5)
{
    s32 model;
    f32 scale;
    f32 vec[3];
    Actor* spawn;
    Actor* parent;
    u8* mem;
    f32* sp20;

    model = arg1.unk0;
    scale = arg4;
    vec[0] = arg1.unk2;
    vec[1] = arg1.unk4;
    vec[2] = arg1.unk6;
    spawn = func_80108474(0x1FF, vec, (s32)arg1.unk8);
    mem = actor_getAdditionalMem(spawn, 0);
    if (arg0 != NULL) {
        parent = func_80106790(arg0);
    } else {
        parent = NULL;
    }
    spawn->scale = scale;
    sp20 = (f32*)spawn->actorData;
    ml_vec3f_copy(sp20, spawn->position);
    if (parent != NULL) {
        func_80101074(spawn->unk0);
        if (event_sendToActor(parent, 0x8D, model) > 0) {
            func_80101038(sp20);
        }
    }
    *(u16*)(mem + 0x16) = 0;
    *(u16*)(mem + 0x14) = model;
    *(s16*)(mem + 0x54) = arg5;
    if (parent != NULL) {
        func_80108944(spawn, parent);
        spawn->unk74_25 = 0;
    }
    func_80103140(spawn, *(u16*)(mem + 0x14), *(u16*)(mem + 0x16));
    func_80801188_chexploder(spawn, (u8*)func_801039E4(spawn->unk0), (s32)parent);
    func_80800A18_chexploder(spawn);
    if (parent != NULL && (arg5 & 0x80) && func_80104248(parent) != 0) {
        func_80800AC8_chexploder(spawn, parent, sp20, arg5);
    } else {
        func_80800D7C_chexploder(spawn, NULL, sp20, arg5);
    }
    if (parent != NULL) {
        func_80101074(spawn->unk0);
        event_sendToActor(parent, 0x90, *(u16*)(mem + 0x14));
    }
    func_80800F74_chexploder(spawn, (s32)parent);
    func_808010E0_chexploder(spawn, parent, arg5);
}
#endif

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/exploder/chexploder_entrypoint_5.s")
#else
// NONMATCHING: the two packed words are read via a base register (addiu v0,sp,0x2C; lw 4(v0)/8(v0)) instead of lw straight from sp+0x34/0x30; same effective offsets
typedef struct {
    Unk80132ED0* p;
    union {
        s16 h[4];
        s32 w[2];
    } u;
} ExploderLocal;

void chexploder_entrypoint_5(Actor* arg0, s32 arg1, f32* arg2, s32 arg3, s32 arg4, s32 arg5)
{
    ExploderLocal q;

    if (arg0 != NULL) {
        q.p = arg0->unk0;
    } else {
        q.p = NULL;
    }
    q.u.h[2] = arg1;
    q.u.h[3] = arg2[0];
    q.u.h[0] = arg2[1];
    q.u.h[1] = arg2[2];
    if (arg5 & 4) {
        actor_disableCollision(arg0);
    }
    _chbaddiesetup_entrypoint_6((s32*)_chexploder_entrypoint_2, (s32)q.p, q.u.w[1], q.u.w[0], arg3, arg4, (Unk80132ED0*)arg5);
}
#endif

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
