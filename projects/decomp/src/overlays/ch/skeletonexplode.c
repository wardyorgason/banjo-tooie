#include "common.h"
#include "core1/mlmtx.h"
#include "core2/1ED8C80.h"

void func_80103140(Actor*, u32, u16);
void func_800ADD80(s16, void*);
void func_800ADEC4(void*, void*, s32, MtxF*);
void func_800DF758(void*);
void* _dbskeleton_entrypoint_4(s32, s32);
f32 _dbskeleton_entrypoint_1(void*);
s32 func_800AE020();
Actor* func_801084B0(s32, Actor**);
f32 rand_fBounded(f32, f32);
void func_8080007C_chskeletonexplode(Actor*, f32*);
void func_808005CC_chskeletonexplode(Actor*, Actor*, f32*);
void func_80800894_chskeletonexplode(Actor*, Actor*, f32*);

void func_80800000_chskeletonexplode(Actor* arg0)
{
    void* mem = actor_getAdditionalMem(arg0, 1);

    arg0->unk58 = 0.0f;
    *(f32*)mem = 0.0f;
}

void func_800ADFE0(s16);

void func_80800034_chskeletonexplode(Actor* arg0)
{
    if (arg0->unk0->unk10) {
        func_800ADFE0(arg0->unk0->unk10);
        arg0->unk0->unk10 = 0;
    }
}

typedef struct {
    f32 timer;
    u8 padFirst[0xF0];
    u8 state;
} SkelExplodeMem;

f32 time_getDelta(void);
void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
extern s32 D_80801090_chskeletonexplode[];
extern s32 D_808010A8_chskeletonexplode[];
extern s32 D_808010C0_chskeletonexplode[];
extern s32 D_808010D8_chskeletonexplode[];
extern s32 D_808010F0_chskeletonexplode[];
extern s32 D_80801108_chskeletonexplode[];
extern s32 D_80801120_chskeletonexplode[];

void func_8080007C_chskeletonexplode(Actor* arg0, f32* arg1)
{
    SkelExplodeMem* mem = actor_getAdditionalMem(arg0, 1);

    if (mem->timer > 0.0f)
    {
        mem->timer -= time_getDelta();
        return;
    }
    switch (mem->state)
    {
    case 1:
        _subaddieaudioquick_entrypoint_2(arg0, arg1, D_80801090_chskeletonexplode);
        break;
    case 2:
        _subaddieaudioquick_entrypoint_2(arg0, arg1, D_808010A8_chskeletonexplode);
        break;
    case 3:
        _subaddieaudioquick_entrypoint_2(arg0, arg1, D_808010C0_chskeletonexplode);
        break;
    case 4:
        _subaddieaudioquick_entrypoint_2(arg0, arg1, D_808010D8_chskeletonexplode);
        break;
    case 5:
        _subaddieaudioquick_entrypoint_2(arg0, arg1, D_808010F0_chskeletonexplode);
        break;
    case 6:
        _subaddieaudioquick_entrypoint_2(arg0, arg1, D_80801108_chskeletonexplode);
        break;
    case 7:
        _subaddieaudioquick_entrypoint_2(arg0, arg1, D_80801120_chskeletonexplode);
        break;
    case 0:
    default:
        break;
    }
    mem->timer = 0.25f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/skeletonexplode/func_808001BC_chskeletonexplode.s")
#else
// NONMATCHING: register allocation, stack layout and 2.0f multiply (add.s) differ
typedef struct {
    f32 pos[3];
    f32 unkC[3];
    f32 unk18[3];
    f32 vel[3];
    f32 unk30[3];
    u8 state;
    u8 pad3D[3];
} SkelPart;

void func_800EFDE8(f32*, f32*, f32*);

void func_808001BC_chskeletonexplode(Actor* arg0)
{
    SkelPart* part;
    f32 delta;
    f32 mag;
    f32 lim;
    f32 dist;
    f32 spB8[3];
    f32 spAC[3];
    f32 spA0[3];
    f32 sp90[3];
    f32 sp84[3];
    u32 i;
    s32 fade;
    f32* vel;

    part = actor_getAdditionalMem(arg0, 0);
    fade = 1;
    delta = time_getDelta();
    if (arg0->unk58 < 5.0f) {
        arg0->unk58 += delta;
    } else {
        _subaddiefade_entrypoint_3(arg0);
    }
    for (i = 0; i < arg0->unk6C_0; i++, part++) {
        if (part->state == 1) {
            vel = part->vel;
            ml_getScaledVec3f(spAC, vel, delta);
            fade = 0;
            ml_vec3f_sum(spB8, part->unkC, part->pos);
            ml_vec3f_add(spB8, arg0->position);
            ml_vec3f_copy(sp90, spB8);
            ml_vec3f_copy(sp84, sp90);
            ml_vec3f_add(sp84, spAC);
            ml_vec3f_add(sp84, spAC);
            if (arg0->position[1] - sp84[1] > 2000.0f) {
                part->state = 2;
            } else if (func_800BEF00(sp90, sp84, spA0, 0x20020)) {
                mag = ml_vec3f_magnitude(vel);
                lim = ml_vec3f_magnitude(spAC) * 2.0f;
                dist = ml_vec3f_distance(sp90, sp84);
                if (dist < lim) {
                    ml_vec3f_apply_scale(spAC, dist / lim * 0.9f);
                }
                func_800EFDE8(vel, vel, spA0);
                ml_vec3f_set_length(vel, mag * 0.35f);
                ml_vec3f_apply_scale(part->unk30, 0.35f);
                if (mag < 250.0f) {
                    part->state = 2;
                }
                func_8080007C_chskeletonexplode(arg0, sp84);
            } else {
                vel[0] *= 0.95f;
                vel[2] *= 0.95f;
                vel[1] += *(f32*)&arg0->actorData[7] * time_getDelta();
                ml_vec3f_add(part->unk18, part->unk30);
                ml_vec3f_apply_scale(part->unk30, 0.99f);
            }
            ml_vec3f_add(part->pos, spAC);
        }
    }
    if (fade) {
        _subaddiefade_entrypoint_3(arg0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/skeletonexplode/func_808004DC_chskeletonexplode.s")
#else
// NONMATCHING: same ops; only register numbers and hoisting of the 0x7A byte differ
typedef struct {
    u8 pad[0x74];
    u32 pad74 : 28;
    u32 s74_0 : 4;
    u32 pad78 : 18;
    u32 s78_12 : 2;
    u32 s78_9 : 3;
    u32 pad78b : 9;
} SkelSrc;

typedef struct {
    u8 pad[0x77];
    u8 b77_4 : 4;
    u8 b77_0 : 4;
    u8 pad78[2];
    u8 b7A_6 : 2;
    u8 b7A_4 : 2;
    u8 b7A_1 : 3;
    u8 b7A_0 : 1;
} SkelDst;

void func_808004DC_chskeletonexplode(Actor* arg0, Actor* arg1, u16 arg2, s32 arg3)
{
    arg0->rotation[0] = arg1->rotation[0];
    arg0->rotation[2] = arg1->rotation[2];
    arg0->rotation[1] = arg1->rotation[1];
    arg0->scale = arg1->scale;
    func_80103140(arg0, arg2, arg3);
    ((SkelDst*)arg0)->b77_0 = ((SkelSrc*)arg1)->s74_0;
    ((SkelDst*)arg0)->b7A_1 = ((SkelSrc*)arg1)->s78_9;
    ((SkelDst*)arg0)->b7A_4 = ((SkelSrc*)arg1)->s78_12;
}
#endif

void func_80800594_chskeletonexplode(Actor* arg0)
{
    *(f32*)&arg0->actorData[6] = 15.0f;
    *(f32*)&arg0->actorData[0] = 15.0f;
    *(f32*)&arg0->actorData[4] = 800.0f;
    *(f32*)&arg0->actorData[5] = 1000.0f;
    *(f32*)&arg0->actorData[7] = -2000.0f;
}

typedef struct {
    u8 pad0[0x6E];
    u16 pad6E : 7;
    u16 count : 9;
} SkelCount;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/skeletonexplode/func_808005CC_chskeletonexplode.s")
#else
// NONMATCHING: frame 168 vs 176 and stack slots of sp80/spA0, register numbers (t/s), count copy scheduling and delay-slot/branch-likely filling in the loop tails
void func_8008C200(s16, s32, void *);
void *func_8008C27C(void *);
s32 func_800AE124(s16);
void *func_800ADE50(void *, void *, s32);
s32 func_800AE630(void *, void *, s32, s32);
void func_800F2C1C(MtxF *, f32 *);
void _dbskeleton_entrypoint_2(void *, s32, f32 *);
void func_800DFC20(void *, s32, f32 *);

void func_808005CC_chskeletonexplode(Actor* arg0, Actor* arg1, f32* arg2)
{
    AnimCtrl* anim;
    void* model;
    void* skelObj;
    void* spA0;
    void* p;
    f32 sp80[3];
    f32 f20;
    f32 f22;
    s32 count;
    s32 i;
    s32 skel;

    model = func_800B27E0((void*)func_801039E4(arg0->unk0));
    anim = func_80104248(arg1);
    func_8008C200(arg0->unk0->unk10, (s32)model, (void*)func_8008AEDC(anim));
    spA0 = func_8008C27C((void*)func_8008AEDC(anim));
    ((SkelCount*)arg0)->count = func_800AE124(arg0->unk0->unk10);
    skelObj = (void*)func_800AE080(arg0->unk0->unk10);
    func_80100074(arg0, 0, (arg0->unk6C_0 & 0x1FF) * 0x40);
    p = actor_getAdditionalMem(arg0, 0);
    count = arg0->unk6C_0 & 0x1FF;
    i = 0;
    if (count != 0) {
        do {
            skel = (s32)_dbskeleton_entrypoint_4((s32)model, i);
            func_800F2C1C((MtxF *)func_800ADE50(skelObj, model, skel), (f32*)((u8*)p + 0x18));
            func_800AE630(skelObj, model, skel, (s32)p);
            ml_vec3f_sum(sp80, arg0->position, (f32*)p);
            f20 = func_800F1DF4(sp80, arg2) - arg0->rotation[1];
            _dbskeleton_entrypoint_2(model, skel, (f32*)((u8*)p + 0xC));
            ml_vec3f_subtract((f32*)p, (f32*)((u8*)p + 0xC));
            f22 = rand_fBounded(-20.0f, 20.0f);
            func_800EEC30((f32*)((u8*)p + 0x24), f22 + 130.0f,
                          rand_fBounded(-65.0f, 65.0f) + f20, 1000.0f);
            *(u8*)((u8*)p + 0x3C) = 1;
            i++;
            p = (u8*)p + 0x40;
        } while ((u32)i < (u32)(count = arg0->unk6C_0 & 0x1FF));
        i = 0;
    }
    if (count != 0) {
        do {
            p = (u8*)actor_getAdditionalMem(arg0, 0) + i * 0x40;
            if (*(u8*)((u8*)p + 0x3C) == 4) {
                skel = (s32)_dbskeleton_entrypoint_4((s32)model, i);
                func_800DFC20(spA0, skel, (f32*)p);
                ml_vec3f_apply_scale((f32*)p, _dbskeleton_entrypoint_1(model));
            }
            i++;
        } while ((u32)i < (u32)(arg0->unk6C_0 & 0x1FF));
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/skeletonexplode/func_80800894_chskeletonexplode.s")
#else
// NONMATCHING: register numbers (t vs a2 for the masked count), sp84 stack slot 124 vs 132
s32 _dbskeleton_entrypoint_0(void *);
void _dbskeleton_entrypoint_2(void *, s32, f32 *);

void func_80800894_chskeletonexplode(Actor* arg0, Actor* arg1, f32* arg2)
{
    f32 f;
    f32 r1;
    f32 r2;
    void* model;
    u8* p;
    u8* s1;
    s32 i;
    s32 skel;
    f32 sp84[3];

    model = func_800B27E0((void*)func_801039E4(arg0->unk0));
    ((SkelCount*)arg0)->count = _dbskeleton_entrypoint_0(model);
    func_80100074(arg0, 0, (arg0->unk6C_0 & 0x1FF) << 6);
    p = actor_getAdditionalMem(arg0, 0);
    i = 0;
    if ((arg0->unk6C_0 & 0x1FF) != 0) {
        do {
            skel = (s32)_dbskeleton_entrypoint_4((s32)model, i);
            s1 = p + 0xC;
            _dbskeleton_entrypoint_2(model, skel, (f32*)s1);
            ml_vec3f_clear((f32*)p);
            ml_vec3f_sum(sp84, (f32*)s1, arg0->position);
            f = func_800F1DF4(sp84, arg2);
            *(f32*)(p + 0x18) = 0.0f;
            *(f32*)(p + 0x1C) = arg0->rotation[1];
            *(f32*)(p + 0x20) = 0.0f;
            r1 = rand_fBounded(-20.0f, 20.0f);
            r2 = rand_fBounded(-65.0f, 65.0f);
            func_800EEC30((f32*)(p + 0x24), r1 + 130.0f, r2 + f, 1000.0f);
            *(u8*)(p + 0x3C) = 1;
            i++;
            p += 0x40;
        } while ((u32)i < (u32)(arg0->unk6C_0 & 0x1FF));
    }
    arg0->rotation[1] = 0.0f;
    arg0->rotation[0] = 0.0f;
    arg0->rotation[2] = 0.0f;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/skeletonexplode/chskeletonexplode_entrypoint_0.s")
#else
// NONMATCHING: frame 0x50 vs 0x58 (arg home slot), s0/s1 swapped
void chskeletonexplode_entrypoint_0(Unk80132ED0* arg0, s32 arg1, s32 arg2, s32 arg3, Actor* arg4, s32 arg5)
{
    Actor* s1;
    f32 sp38[3];
    Actor* sp50;
    void* s0;
    s32 i;

    sp38[0] = arg1;
    sp38[1] = arg2;
    sp38[2] = arg3;
    sp50 = func_80106790(arg0);
    s1 = func_801084B0(0x304, &sp50);
    sp50 = func_80106790(arg0);
    s0 = actor_getAdditionalMem(s1, 1);
    func_808004DC_chskeletonexplode(s1, sp50, arg4, arg5);
    if (s1->unk0->unk10 == 0) {
        s1->unk0->unk10 = func_800AE020();
    }
    *(u8*)((u8*)sp50 + 0x65) &= ~1;
    func_80800594_chskeletonexplode(s1);
    if (func_80104248(sp50) != 0) {
        func_808005CC_chskeletonexplode(s1, sp50, sp38);
    } else {
        func_80800894_chskeletonexplode(s1, sp50, sp38);
    }
    *(s32*)((u8*)s0 + 4) = 0;
    *(u8*)((u8*)s0 + 0xF4) = 0;
    *(u8*)((u8*)s0 + 0xF5) = 0;
    if (arg0->unk18_0) {
        func_80101074(s1->unk0);
        func_8010114C(arg0, 0xF, 0);
    }
    s0 = actor_getAdditionalMem(s1, 0);
    i = 0;
    if ((s1->unk6C_0 & 0x1FF) != 0) {
        do {
            ml_vec3f_apply_scale((f32*)((u8*)s0 + 0x24),
                                 rand_fBounded(*(f32*)((u8*)s1 + 0x28), *(f32*)((u8*)s1 + 0x2C)) / 1000.0f);
            *(f32*)((u8*)s0 + 0x30) = rand_fBounded(*(f32*)((u8*)s1 + 0x30), *(f32*)((u8*)s1 + 0x18));
            *(f32*)((u8*)s0 + 0x34) = rand_fBounded(*(f32*)((u8*)s1 + 0x30), *(f32*)((u8*)s1 + 0x18));
            *(f32*)((u8*)s0 + 0x38) = rand_fBounded(*(f32*)((u8*)s1 + 0x30), *(f32*)((u8*)s1 + 0x18));
            i++;
            s0 = (u8*)s0 + 0x40;
        } while ((u32)i < (u32)(s1->unk6C_0 & 0x1FF));
    }
}
#endif

void chskeletonexplode_entrypoint_1(Actor* arg0, f32 arg1, f32 arg2)
{
    *(f32*)&arg0->actorData[4] = arg1;
    *(f32*)&arg0->actorData[5] = arg2;
}

void chskeletonexplode_entrypoint_2(Actor* arg0, f32 arg1, f32 arg2)
{
    *(f32*)&arg0->actorData[6] = arg1;
    *(f32*)&arg0->actorData[0] = arg2;
}

void chskeletonexplode_entrypoint_3(Actor* arg0, s32 arg1, s32 arg2)
{
    s32* mem = actor_getAdditionalMem(arg0, 1);

    mem[arg1 + 1] = arg2;
    if (mem[1] < arg1) {
        mem[1] = arg1;
    }
}

void chskeletonexplode_entrypoint_4(Actor* arg0, s32 arg1)
{
    *(u8*)((u8*)actor_getAdditionalMem(arg0, 1) + 0xF4) = arg1;
}

void chskeletonexplode_entrypoint_5(Actor* arg0, s32 arg1)
{
    *(u8*)((u8*)actor_getAdditionalMem(arg0, 1) + 0xF5) = arg1;
}

void ml_vec3f_to_vec3i(s32 dst[3], f32 src[3]);
void _chbaddiesetup_entrypoint_6(s32*, s32, s32, s32, s32, u32, Unk80132ED0*);
void _chskeletonexplode_entrypoint_0();

void chskeletonexplode_entrypoint_6(Actor* arg0, f32* arg1, s32 arg2, s32 arg3)
{
    s32 sp2C[3];

    ml_vec3f_to_vec3i(sp2C, arg1);
    _chbaddiesetup_entrypoint_6((s32*)_chskeletonexplode_entrypoint_0, (s32)arg0->unk0,
                                sp2C[0], sp2C[1], sp2C[2], arg2, (Unk80132ED0*)arg3);
}

void chskeletonexplode_entrypoint_7(Actor* arg0, f32* arg1)
{
    s32 sp[5];

    sp[1] = arg0->unk0->unk14;
    sp[0] = arg0->unk0->unk16;
    ml_vec3f_to_vec3i(&sp[2], arg1);
    _chbaddiesetup_entrypoint_6((s32*)_chskeletonexplode_entrypoint_0, (s32)arg0->unk0,
                                sp[2], sp[3], sp[4], sp[1], (Unk80132ED0*)sp[0]);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/skeletonexplode/chskeletonexplode_entrypoint_8.s")
#else
// NONMATCHING: frame 8 bytes small; unk14/unk16 stay in registers, original spills them
void chskeletonexplode_entrypoint_8(Actor* arg0, s16* arg1)
{
    s32 sp34[3];
    s32 a;
    s32 b;

    a = arg0->unk0->unk14;
    b = arg0->unk0->unk16;
    sp34[0] = arg1[0];
    sp34[1] = arg1[1];
    sp34[2] = arg1[2];
    _chbaddiesetup_entrypoint_6((s32*)_chskeletonexplode_entrypoint_0, (s32)arg0->unk0,
                                sp34[0], sp34[1], sp34[2], a, (Unk80132ED0*)b);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/skeletonexplode/func_80800E88_chskeletonexplode.s")
#else
// NONMATCHING: mem spill slot 0x54 vs 0x94, $t numbers, tail beqzl vs beqz
void func_80800E88_chskeletonexplode(Actor* arg0)
{
    MtxF sp4C;
    void* mem = actor_getAdditionalMem(arg0, 1);
    s32 model = func_800B27E0((void*)func_801039E4(arg0->unk0));
    void* p = actor_getAdditionalMem(arg0, 0);
    s32 obj = func_801015D0(arg0);
    s32 i;

    func_800ADD80(arg0->unk0->unk10, model);
    obj = func_800AE080(arg0->unk0->unk10);
    i = 0;
    if ((arg0->unk6C_0 & 0x1FF) != 0) {
        do {
            s32 skel = _dbskeleton_entrypoint_4(model, i);
            func_80019CD4();
            mlMtxTranslate(((f32*)p)[3], ((f32*)p)[4], ((f32*)p)[5]);
            mlMtxTranslate(((f32*)p)[0], ((f32*)p)[1], ((f32*)p)[2]);
            mlMtxRotatePYR(((f32*)p)[6], ((f32*)p)[7], ((f32*)p)[8]);
            mlMtxTranslate(-((f32*)p)[3], -((f32*)p)[4], -((f32*)p)[5]);
            mlMtxGet(&sp4C);
            func_800ADEC4((void*)obj, model, skel, &sp4C);
            i++;
            p = (u8*)p + 0x40;
        } while ((u32)i < (u32)(arg0->unk6C_0 & 0x1FF));
    }
    func_800DF72C(obj);
    func_800DF758((u8*)mem + 4);
    if (*(u8*)((u8*)mem + 0xF5) != 0) {
        func_800DF6BC(*(u8*)((u8*)mem + 0xF5), *(u8*)((u8*)arg0 + 0x9B));
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/skeletonexplode/func_8080100C_chskeletonexplode.s")
#else
// NONMATCHING: one extra unconditional branch after `li v0,1` in the true arm
void func_80800E88_chskeletonexplode(Actor* arg0);

s32 func_8080100C_chskeletonexplode(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x1F:
        func_80800E88_chskeletonexplode(arg0);
        return 1;
    default:
        return 0;
    }
}
#endif

extern ActorData D_80801138_chskeletonexplode;
ActorData* chskeletonexplode_entrypoint_9()
{
    return &D_80801138_chskeletonexplode;
}
