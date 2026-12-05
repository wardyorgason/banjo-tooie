#include "common.h"
#include "core1/mlmtx.h"

extern void func_800ADFE0(s16);
extern void* actor_getAdditionalMem(Actor*, u32);
extern s32 _subaddielink_entrypoint_4(s32*);
extern u32 func_8010A828(Actor*, u32);
extern f32 ml_vec3f_distance(f32*, f32*);
extern void func_80800068_chnewfreezy(Actor*);
extern void func_808000D4_chnewfreezy(Actor*);
extern void func_808000AC_chnewfreezy(s32);
extern void _sufreezy_entrypoint_5(Unk80132ED0*, s32);
extern void _sufreezy_entrypoint_6(Unk80132ED0*, s32);
extern void _sufreezy_entrypoint_7(Unk80132ED0*, s32);
extern s32 _subaddielink_entrypoint_3(void*);
extern void actor_mark_delete(Actor*);
extern s32 func_800DF324(void);
extern void func_800AE1E8(s16, s32, s32);
extern s32 func_800AE080(s16);
extern void* _dbskeleton_entrypoint_4(s32, s32);
extern s32 func_800AE630(s32, s32, s32, void*);
extern void ml_vec3f_apply_scale(f32*, f32);
extern void ml_vec3f_add(f32*, f32*);
extern void ml_vec3f_copy(f32*, f32*);
extern void func_800EF5A0(f32*, f32*, f32, f32, f32);
extern void func_800AE290(s16, s32, s32);
extern MtxF* func_800ADE50(void*, s32, s32);
extern void mlMtxSet(MtxF*);
extern void mlMtxRotatePYR(f32, f32, f32);
extern void mlMtxGet(MtxF*);
extern void func_800F2C1C(MtxF*, f32*);
extern s32 func_800E3E8C(s32, f32);
extern void* asset_load(s32);
extern void* func_800DE448(f32*, f32*, s32, f32*, s32);
extern void func_800DF410(s32);
extern void func_800DF830(s32);
extern s32 _subaddiefade_entrypoint_0(Actor*);
extern void func_80800824_chnewfreezy(Actor*, u8*, s32, s32);
extern void func_800D93A0(f32[4], f32[3]);
extern void func_800D9470(f32[4], f32[4], f32[4]);
extern void func_800DFB40(s32, s32, f32[4]);
extern void func_800DFF2C(s32, s32, f32[4]);
extern void func_800AE40C(s16, s32, s32);
extern void func_800F23D0(MtxF*, s32, s32);
extern f32 sqrtf(f32);
extern s32 D_80801950_chnewfreezy[3];
extern void func_8010D254(f32*);
extern f32 func_800F1DF4(f32*, f32*);
extern f32 rand_fBounded(f32, f32);
extern void func_800EEC30(f32[3], f32, f32, f32);
extern void _sufreezy_entrypoint_4(Unk80132ED0*, s32);

void func_80800000_chnewfreezy()
{
    _sufreezy_entrypoint_1();
}

void func_80800020_chnewfreezy(Actor* arg0)
{
    Actor* a;
    s16 v;

    a = arg0;
    v = a->unk0->unk10;
    if (v != 0)
    {
        func_800ADFE0(v);
        a->unk0->unk10 = 0;
    }
}

void func_80800068_chnewfreezy(Actor* arg0)
{
    Actor* p;

    p = actor_getAdditionalMem(arg0, 1);
    p = (Actor*)_subaddielink_entrypoint_4((s32*)p);
    func_8010A828(p, ((u32)*(u8*)((u8*)arg0 + 0x79)) >> 4);
}

void func_808000AC_chnewfreezy(s32 arg0)
{
    _sufreezy_entrypoint_2();
    actor_disableCollision(arg0);
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_808000D4_chnewfreezy.s")
#else
// NONMATCHING: frame 136 vs 160, -20/-65 built as constants instead of neg.s of the hoisted 20/65, skip-path scheduling (beql vs bne+b), p++ after the last store, .rodata vs R_ label
typedef struct {
    u8 pad0[0x18];
    f32 position[3];
    u8 pad24[0xC];
    f32 unk30;
    f32 unk34;
    f32 unk38;
    u8 pad3C[0x10];
    f32 unk4C;
    u8 pad50[0xC];
    s8 unk5C;
    u8 pad5D[3];
} NfEntryD;

void func_808000D4_chnewfreezy(Actor* arg0)
{
    NfEntryD* p;
    f32 sp8C[3];
    f32 a;
    f32 b;
    f32 c;
    s32 i;

    p = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk64_20)
    {
        return;
    }
    arg0->unk64_20 = 1;
    arg0->unk54 = 0.0f;
    func_8010D254(sp8C);
    for (i = 0; i < (arg0->unk6C_0 & 0x1FF); i++, p++)
    {
        if (p->unk5C != 3)
        {
            a = func_800F1DF4((f32*)p, sp8C);
            b = rand_fBounded(-20.0f, 20.0f);
            c = rand_fBounded(-65.0f, 65.0f);
            func_800EEC30(p->position, b + 130.0f, c + a, rand_fBounded(800.0f, 1000.0f));
            p->unk30 = rand_fBounded(-25.0f, 25.0f);
            p->unk34 = rand_fBounded(-25.0f, 25.0f);
            p->unk38 = rand_fBounded(-25.0f, 25.0f);
            p->unk5C = 4;
            p->unk4C = p->unk4C * 0.6f;
        }
    }
    _sufreezy_entrypoint_4(arg0->unk0, 8);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_808002C0_chnewfreezy.s")
#else
// NONMATCHING: registers (s7/s8 swapped, extra hoisted float regs), frame 272 vs 256, x*2.0f emitted as add, jtbl/.rodata labels, a3=0 materialised from a float reg
typedef struct {
    f32 pos[3];
    f32 unkC[3];
    f32 vel[3];
    f32 unk24[3];
    f32 unk30[3];
    f32 unk3C[3];
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 unk58;
    s8 state;
    u8 pad5D[3];
} NfFreezy;

typedef struct {
    u8 pad0[0x78];
    u32 unk78_3 : 29;
    u32 unk78_2 : 1;
    u32 unk78_0 : 2;
} NfLinkFlags;

extern void _subaddiefade_entrypoint_3(Actor*);
extern void _sudeflect_entrypoint_0(f32*, f32, f32, s32);
extern void func_800E3980(f32*);
extern void func_800F18FC(f32*, f32*, f32*);
extern void func_800EEBF0(f32*, f32*, f32);
extern void _fxtwinkle_entrypoint_1(f32*, s32);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern void ml_getdiff_vec3f(f32*, f32*, f32*);
extern void ml_vec3f_sum(f32*, f32*, f32*);
extern void ml_getScaledVec3f(f32*, f32*, f32);
extern s32 func_800BEF00(f32*, f32*, f32*, s32);
extern f32 ml_vec3f_magnitude(f32*);
extern void func_800EFDE8(f32*, f32*, f32*);
extern void ml_vec3f_set_length(f32*, f32);
extern s32 rand_iBounded(s32, s32);
extern s32 timer_reachedZero(f32*);
extern f32 time_getDelta(void);

void func_808002C0_chnewfreezy(Actor* arg0)
{
    NfFreezy* mem;
    NfLinkFlags* link;
    s32 remaining;
    s32 rnd;
    s32 i;
    s32 j;
    f32 spE0[3];
    f32 spD4[3];
    f32 spCC[3];
    f32 spBC[3];
    f32 spB0[3];
    f32 spA4[3];
    f32 sp98[3];
    f32 sp8C[3];
    f32 mag;
    f32 lim;
    f32 d;

    mem = actor_getAdditionalMem(arg0, 0);
    remaining = arg0->unk6C_0;
    if (arg0->unk64_20)
    {
        if (arg0->unk54 < 5.0f)
        {
            arg0->unk54 = arg0->unk54 + time_getDelta();
        }
        else
        {
            _subaddiefade_entrypoint_3(arg0);
        }
    }
    link = (NfLinkFlags*)_subaddielink_entrypoint_4(actor_getAdditionalMem(arg0, 1));
    if (link != 0)
    {
        if (!link->unk78_2)
        {
            func_80800068_chnewfreezy(arg0);
            func_808000AC_chnewfreezy((s32)arg0);
        }
        else
        {
            _sudeflect_entrypoint_0(arg0->position, 0.0f,
                                    (f32)((u32) * (u16*)((u8*)arg0 + 0x76) >> 7) * 0.75f, 2);
            if (timer_reachedZero(&arg0->unk58))
            {
                func_80800068_chnewfreezy(arg0);
                func_808000D4_chnewfreezy(arg0);
                func_808000AC_chnewfreezy((s32)arg0);
            }
        }
    }
    rnd = rand_iBounded(0, arg0->unk6C_0 * 5);
    for (i = 0; i < arg0->unk6C_0; i++, mem++)
    {
        switch (mem->state)
        {
        case 2:
            if (i == rnd)
            {
                func_800E3980(spD4);
                func_800F18FC(mem->pos, spD4, spCC);
                for (j = 0; j < 2; j++)
                {
                    spCC[1] += rand_fBounded(0.0f, 160.0f) - 80.0f;
                }
                func_800EEBF0(spE0, spCC, mem->unk4C * 25.0f);
                ml_vec3f_add(spE0, mem->pos);
                _fxtwinkle_entrypoint_1(spE0, 0x9E5);
            }
            break;
        case 1:
            mem->unk50 = ml_map_f(*(f32*)((u8*)arg0 + 0x24), mem->unk54, mem->unk58, 0.0f, 1.0f);
            if (mem->unk50 >= 1.0f)
            {
                mem->state = 2;
            }
            mem->unk4C = mem->unk48 * mem->unk50;
            ml_getdiff_vec3f(spBC, mem->pos, mem->unk24);
            ml_vec3f_apply_scale(spBC, mem->unk50);
            ml_vec3f_sum(mem->unk3C, mem->unk24, spBC);
            break;
        case 4:
            ml_getScaledVec3f(spB0, mem->vel, time_getDelta());
            ml_vec3f_copy(spA4, mem->unk3C);
            ml_vec3f_sum(sp98, spA4, spB0);
            ml_vec3f_add(sp98, spB0);
            if (func_800BEF00(spA4, sp98, sp8C, 0x20020))
            {
                mag = ml_vec3f_magnitude(mem->vel);
                lim = ml_vec3f_magnitude(spB0) * 2.0f;
                d = ml_vec3f_distance(spA4, sp98);
                if (d < lim)
                {
                    ml_vec3f_apply_scale(spB0, d / lim * 0.9f);
                }
                func_800EFDE8(mem->vel, mem->vel, sp8C);
                ml_vec3f_set_length(mem->vel, mag * 0.35f);
                ml_vec3f_apply_scale(mem->unk30, 0.35f);
                if (mag < 250.0f)
                {
                    mem->state = 5;
                }
            }
            else
            {
                mem->vel[0] = mem->vel[0] * 0.95f;
                mem->vel[2] = mem->vel[2] * 0.95f;
                mem->vel[1] = mem->vel[1] - 50.0f;
                ml_vec3f_add(mem->unkC, mem->unk30);
                ml_vec3f_apply_scale(mem->unk30, 0.99f);
            }
            ml_vec3f_add(mem->unk3C, spB0);
            break;
        case 3:
            remaining--;
            break;
        case 5:
            remaining--;
            break;
        }
    }
    if (remaining == 0)
    {
        _subaddiefade_entrypoint_3(arg0);
    }
    else
    {
        *(f32*)((u8*)arg0 + 0x24) =
            *(f32*)((u8*)arg0 + 0x24) + time_getDelta() * 450.0f * *(f32*)((u8*)arg0 + 0x34);
    }
    arg0->unk50 = arg0->unk50 + time_getDelta();
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_80800824_chnewfreezy.s")
#else
// NONMATCHING: frame 112 vs 104, arg homes swapped, temp regs, tbl[i] address recomputed instead of reusing v0
typedef struct {
    u8 pad0[0x54];
    f32 unk54;
    f32 unk58;
    u8 pad5C[4];
} NewfreezyEntryC;

typedef struct {
    u8 pad0[6];
    s16 unk6;
    u8 pad8[8];
} NewfreezyLink;

void func_80800824_chnewfreezy(Actor* arg0, u8* arg1, s32 arg2, s32 arg3)
{
    NewfreezyEntryC* mem;
    NewfreezyEntryC* p;
    NewfreezyEntryC* q;
    NewfreezyLink* tbl;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    tbl = (NewfreezyLink*)(arg1 + 8);
    for (i = 0; i < arg2; i++)
    {
        if (&tbl[arg3] == &tbl[i])
        {
            continue;
        }
        p = &mem[i];
        if (p->unk58 != -1.0f)
        {
            continue;
        }
        if (arg3 != tbl[i].unk6 && i != tbl[arg3].unk6)
        {
            continue;
        }
        q = &mem[arg3];
        p->unk54 = q->unk58;
        p->unk58 = ml_vec3f_distance((f32*)p, (f32*)q) + q->unk58;
        ml_vec3f_copy((f32*)((u8*)p + 0x24), (f32*)q);
        func_80800824_chnewfreezy(arg0, arg1, arg2, i);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_80800974_chnewfreezy.s")
#else
// NONMATCHING: frame 152 vs 168, mtx temp slot, $f20/$f22 pairing, temp regs
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    u8 pad18[0x48];
} NfVec;

void func_80800974_chnewfreezy(Actor* arg0, s32 arg1)
{
    MtxF mtx;
    NfVec* p;
    s32 model;
    s32 i;

    p = actor_getAdditionalMem(arg0, 0);
    func_800AE290(arg0->unk0->unk10, arg1, func_800DF324());
    model = func_800AE080(arg0->unk0->unk10);
    i = 0;
    if ((arg0->unk6C_0 & 0x1FF) != 0)
    {
        do
        {
            mlMtxSet(func_800ADE50((void*)model, arg1, (s32)_dbskeleton_entrypoint_4(arg1, i)));
            mlMtxRotatePYR(arg0->rotation[0], arg0->rotation[1], arg0->rotation[2]);
            mlMtxGet(&mtx);
            func_800F2C1C(&mtx, &p->unkC);
            p->unk14 = -p->unkC;
            p->unkC = 0.0f;
            p->unk10 -= 90.0f;
            i++;
            p++;
        } while ((u32)i < (u32)(arg0->unk6C_0 & 0x1FF));
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_80800AA4_chnewfreezy.s")
#else
// NONMATCHING: frame 184 vs 176, local slots (rot 0x5C vs 0x54, pos 0x74 vs 0x60, mtx 0x68 vs 0x48), temp regs
typedef struct {
    u8 pad0[0x48];
    f32 unk48;
    u8 pad4C[0x14];
} NfEntry;

void func_80800AA4_chnewfreezy(Actor* arg0, s32 arg1)
{
    NfEntry* p;
    MtxF mtx;
    f32 pos[3];
    s32 rot[3];
    s32 skel;
    s32 model;
    s32 i;

    p = actor_getAdditionalMem(arg0, 0);
    func_800AE40C(arg0->unk0->unk10, arg1, func_800DF324());
    model = func_800AE080(arg0->unk0->unk10);
    i = 0;
    if ((arg0->unk6C_0 & 0x1FF) != 0)
    {
        do
        {
            skel = _dbskeleton_entrypoint_4(arg1, i);
            rot[0] = D_80801950_chnewfreezy[0];
            rot[1] = D_80801950_chnewfreezy[1];
            rot[2] = D_80801950_chnewfreezy[2];
            mlMtxSet(func_800ADE50((void*)model, arg1, skel));
            mlMtxGet(&mtx);
            func_800F23D0(&mtx, (s32)pos, (s32)rot);
            p->unk48 = sqrtf(pos[0] * pos[0] + pos[1] * pos[1] + pos[2] * pos[2]);
            i++;
            p++;
        } while ((u32)i < (u32)(arg0->unk6C_0 & 0x1FF));
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_80800BFC_chnewfreezy.s")
#else
// NONMATCHING: only $t-register numbers differ (t8/t9/t0/t1 vs t9/t0/t2/t3)
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    u8 padC[0x3C];
    f32 unk48;
    f32 unk4C;
    u8 pad50[0xC];
    s8 unk5C;
    u8 pad5D[3];
} NewfreezyEntryA;

void func_80800BFC_chnewfreezy(Actor* arg0, s32 arg1)
{
    NewfreezyEntryA* p;
    s32 model;
    s32 i;

    p = actor_getAdditionalMem(arg0, 0);
    func_800AE1E8(arg0->unk0->unk10, arg1, func_800DF324());
    model = func_800AE080(arg0->unk0->unk10);
    i = 0;
    if ((arg0->unk6C_0 & 0x1FF) != 0)
    {
        do
        {
            func_800AE630(model, arg1, (s32)_dbskeleton_entrypoint_4(arg1, i), p);
            ml_vec3f_apply_scale((f32*)p, *(f32*)((u8*)arg0 + 0x34));
            func_800EF5A0((f32*)p, arg0->rotation, p->unk0, p->unk4, p->unk8);
            ml_vec3f_add((f32*)p, arg0->position);
            p->unk4C = 0.0f;
            ml_vec3f_copy((f32*)((u8*)p + 0x24), (f32*)p);
            i++;
            p++;
        } while ((u32)i < (u32)(arg0->unk6C_0 & 0x1FF));
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_80800D28_chnewfreezy.s")
#else
// NONMATCHING: temp regs; loop-bound reload sits in the bc1fl delay slot instead of after; a2/a3 set order
typedef struct {
    u8 pad0[0x54];
    f32 unk54;
    f32 unk58;
    u8 pad5C[4];
} NewfreezyEntryB;

void func_80800D28_chnewfreezy(Actor* arg0, s32 arg1)
{
    NewfreezyEntryB* p;
    f32 min;
    f32 max;
    f32 d;
    s32 idx;
    u32 i;

    p = actor_getAdditionalMem(arg0, 0);
    min = 0.0f;
    max = 0.0f;
    idx = -1;
    for (i = 0; i < (arg0->unk6C_0 & 0x1FF); i++, p++)
    {
        d = ml_vec3f_distance((f32*)arg0->actorData, (f32*)p);
        if (i == 0 || min < d)
        {
            min = d;
        }
        if (i == 0 || d < max)
        {
            max = d;
            idx = i;
            p->unk58 = -1.0f;
        }
    }
    if (idx != -1)
    {
        p = actor_getAdditionalMem(arg0, 0);
        p[idx].unk58 = 100.0f;
        p[idx].unk54 = 0.0f;
        func_80800824_chnewfreezy(arg0, (u8*)arg1, arg0->unk6C_0 & 0x1FF, idx);
    }
}
#endif

typedef struct {
    u8 padA[0xC];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    u8 padB[0x30];
    f32 unk48;
    u8 padC[0xC];
    f32 unk58;
    s8 unk5C;
    s8 unk5D;
    s8 unk5E;
    u8 padD;
} NfEntryF;

typedef struct {
    s32 unk0;
    f32 unk4;
    s8 unk8;
    s8 unk9;
    u8 pad[2];
} NfLink;

extern void func_800F18FC(f32*, f32*, f32*);
extern void ml_translateAngleDist_3D(f32*, f32, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_80800E74_chnewfreezy.s")
#else
// NONMATCHING: instruction scheduling only (s6 load hoisted, load order of the final multiply)
void func_80800E74_chnewfreezy(Actor* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    NfEntryF* p;
    NfLink* q;
    s32 i;
    s32 j;
    s32 k;
    s32 id;

    p = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk6C_0 != 0)
    {
        i = 0;
        do
        {
            id = (s32)_dbskeleton_entrypoint_4(arg1, i);
            q = (NfLink*)arg2;
            p->unk5C = 3;
            if (p->unk58 == -1.0f)
            {
                p->unk58 = 100.0f;
            }
            for (j = 0; j < arg3; j++, q++)
            {
                if (id == q->unk0)
                {
                    p->unk5C = 1;
                    p->unk48 = p->unk48 * q->unk4;
                    p->unk5D = q->unk8;
                    p->unk5E = q->unk9;
                    if (p->unk5E >= 0)
                    {
                        for (k = 0; k < arg0->unk6C_0; k++)
                        {
                            if ((s32)_dbskeleton_entrypoint_4(arg1, k) == p->unk5E)
                            {
                                func_800F18FC((f32*)p, (f32*)((u8*)actor_getAdditionalMem(arg0, 0) + k * 0x60), &p->unkC);
                                p->unk14 = p->unkC;
                                p->unkC = 0.0f;
                                p->unk10 -= 90.0f;
                            }
                        }
                    }
                    else
                    {
                        switch (p->unk5E)
                        {
                            case -4:
                                ml_translateAngleDist_3D((f32*)p, p->unkC + 45.0f, arg0->rotation[1], p->unk48 * 25.0f);
                                break;
                            case -5:
                                ml_translateAngleDist_3D((f32*)p, p->unkC + 45.0f, p->unk10 + 90.0f, p->unk48 * 25.0f);
                                break;
                            case -3:
                                ml_translateAngleDist_3D((f32*)p, p->unkC + 90.0f, p->unk10 + 90.0f, p->unk48 * 25.0f);
                                break;
                            case -2:
                                ml_translateAngleDist_3D((f32*)p, p->unkC - 90.0f, p->unk10 + 90.0f, p->unk48 * 25.0f);
                                break;
                        }
                    }
                }
            }
            p->unk48 = p->unk48 * *(f32*)&arg0->actorData[7];
            i++;
            p++;
        } while (i < arg0->unk6C_0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_808011A8_chnewfreezy.s")
#else
// NONMATCHING: .rodata vs R_ label for 0.9f/0.1f; lwc1/swc1 copies vs original lw/sw; temp regs, order
extern f32 D_8080195C_chnewfreezy[4];
extern f32 D_8080196C_chnewfreezy[3];

void func_808011A8_chnewfreezy(f32 arg0, f32 arg1)
{
    f32 v[4];
    f32 vec[3];
    f32 r[4];
    f32 r2[4];
    s32 anim;
    f32 neg;

    v[0] = D_8080195C_chnewfreezy[0];
    v[1] = D_8080195C_chnewfreezy[1];
    v[2] = D_8080195C_chnewfreezy[2];
    v[3] = D_8080195C_chnewfreezy[3];
    vec[0] = D_8080196C_chnewfreezy[0];
    vec[1] = D_8080196C_chnewfreezy[1];
    vec[2] = D_8080196C_chnewfreezy[2];
    anim = func_800DF324();
    func_800DFB40(anim, 0x12, r);
    neg = -arg1;
    vec[1] = arg0 * 0.75f;
    vec[0] = neg * 0.9f;
    func_800D93A0(v, vec);
    func_800D9470(v, v, r);
    func_800DFF2C(anim, 0x12, v);
    func_800DFB40(anim, 1, r2);
    vec[1] = arg0 * 0.25f;
    vec[0] = neg * 0.1f;
    func_800D93A0(v, vec);
    func_800D9470(v, v, r2);
    func_800DFF2C(anim, 1, v);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_808012F8_chnewfreezy.s")
#else
// NONMATCHING: only temp register numbers differ ($t6/$t7/$t9 vs $t7/$t8/$t1)
typedef struct {
    u8 pad0[0x48];
    f32 unk48;
    u8 pad4C[0x10];
    s8 unk5C;
    u8 pad5D[3];
} NewfreezyEntryD;

f32 func_808012F8_chnewfreezy(Actor* arg0)
{
    NewfreezyEntryD* e;
    f32 ret;
    f32 d;
    u32 i;

    e = actor_getAdditionalMem(arg0, 0);
    ret = 0.0f;
    i = 0;
    if ((arg0->unk6C_0 & 0x1FF) != 0)
    {
        do
        {
            if (e->unk5C != 3)
            {
                d = ml_vec3f_distance((f32*)((u8*)arg0 + 0x28), (f32*)e) + (25.0f * e->unk48);
                if (ret < d)
                {
                    ret = d;
                }
            }
            i++;
            e++;
        } while (i < (u32)(arg0->unk6C_0 & 0x1FF));
    }
    return ret;
}
#endif

extern Actor* func_80106790(Unk80132ED0*);
extern s32 event_sendToActor(Actor*, s32, s32);
extern void* func_80101080(void);
extern Actor* func_801084B0(s32, Actor**);
extern void func_80103DFC(Actor*, f32*);
extern s32 func_801039E4(Unk80132ED0*);
extern void* func_800B27E0(s32);
extern s32 _dbskeleton_entrypoint_0(void*);
extern void* func_80100074(Actor*, u32, u32);
extern s32 func_800AE020(void);
extern void* func_80104248(Actor*);
extern void* func_8008B4D4(void*);
extern void func_800DF41C(void*);
extern void func_80101038(f32*);
extern f32 func_800EC708(Unk80132ED0*);
extern void _sufreezy_entrypoint_3(Actor*);
extern void func_808011A8_chnewfreezy(f32, f32);
extern f32 func_808012F8_chnewfreezy(Actor*);
extern void func_80800E74_chnewfreezy(Actor*, s32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/chnewfreezy_entrypoint_0.s")
#else
// NONMATCHING: scheduling of the 0.0f store and temp register numbers only
Actor* chnewfreezy_entrypoint_0(Unk80132ED0* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Actor* sp54;
    s32 pad50;
    void* sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp2C[3];
    Actor* s0;

    sp40 = 0;
    sp54 = func_80106790(arg0);
    sp44 = event_sendToActor(sp54, 0x38, 0);
    if (sp44 <= 0)
    {
        return 0;
    }
    sp48 = (s32)func_80101080();
    s0 = func_801084B0(0x2FF, &sp54);
    *(f32*)&s0->actorData[0] = (f32)arg1;
    *(f32*)&s0->actorData[1] = (f32)arg2;
    *(f32*)&s0->actorData[2] = (f32)arg3;
    s0->rotation[0] = sp54->rotation[0];
    s0->rotation[1] = sp54->rotation[1];
    s0->rotation[2] = sp54->rotation[2];
    s0->unk50 = 0.0f;
    *(f32*)&s0->actorData[7] = sp54->scale;
    func_80103DFC(sp54, (f32*)((u8*)s0 + 0x28));
    sp4C = func_800B27E0(func_801039E4(sp54->unk0));
    s0->unk6C_0 = _dbskeleton_entrypoint_0(sp4C);
    func_80100074(s0, 0, (s0->unk6C_0 * 3) << 5);
    if (s0->unk0->unk10 == 0)
    {
        s0->unk0->unk10 = func_800AE020();
    }
    func_800DF41C(func_8008B4D4(func_80104248(sp54)));
    if (event_sendToActor(sp54, 0x94, 0) > 0)
    {
        func_80101038(sp2C);
        sp40 = 1;
        sp3C = sp2C[0];
        sp38 = sp2C[1];
    }
    if (sp40 != 0)
    {
        func_808011A8_chnewfreezy(sp38, sp3C);
    }
    func_80800974_chnewfreezy(s0, (s32)sp4C);
    func_80800AA4_chnewfreezy(s0, (s32)sp4C);
    func_80800BFC_chnewfreezy(s0, (s32)sp4C);
    func_80800D28_chnewfreezy(s0, (s32)sp4C);
    func_80800E74_chnewfreezy(s0, (s32)sp4C, sp48, sp44);
    s0->unk74_7 = (u32)func_808012F8_chnewfreezy(s0);
    s0->scale = (f32)s0->unk74_7 / func_800EC708(s0->unk0);
    _sufreezy_entrypoint_3(s0);
    return s0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_808016B4_chnewfreezy.s")
#else
// NONMATCHING: no home-slot store of unused arg1; lw vs lwc1 for the 3rd arg; temp regs
typedef struct {
    u8 pad0[0xC];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    u8 pad18[0x34];
    s32 unk4C;
    u8 pad50[0xC];
    s8 unk5C;
    s8 unk5D;
    u8 pad5E[2];
} NewfreezyEntryE;

void func_808016B4_chnewfreezy(Actor* arg0, s32 arg1)
{
    NewfreezyEntryE* p;
    void* assets[3];
    s32 i;
    u32 count;

    if (!func_800E3E8C((s32)((u8*)arg0 + 0x28), (f32)(((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7)))
    {
        return;
    }
    p = actor_getAdditionalMem(arg0, 0);
    assets[0] = asset_load(0x74C);
    assets[1] = asset_load(0x74D);
    assets[2] = asset_load(0x74E);
    i = 0;
    count = arg0->unk6C_0 & 0x1FF;
    if (count != 0)
    {
        do
        {
            if (p->unk5C != 3)
            {
                if (_subaddiefade_entrypoint_0(arg0) < 0xFF)
                {
                    func_800DF410(_subaddiefade_entrypoint_0(arg0));
                }
                func_800DF830(2);
                func_800DE448((f32*)((u8*)p + 0x3C), (f32*)&p->unkC, p->unk4C, NULL, (s32)assets[p->unk5D]);
                count = arg0->unk6C_0 & 0x1FF;
            }
            i++;
            p++;
        } while ((u32)i < count);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_808017FC_chnewfreezy.s")
#else
// NONMATCHING: extra move a0,s0 before c.lt.s; arg2 spilled late instead of at entry
s32 func_808017FC_chnewfreezy(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 v = arg2;

    switch (arg1)
    {
    case 0x3E:
        if (0.75f < arg0->unk50)
        {
            func_80800068_chnewfreezy(arg0);
            _sufreezy_entrypoint_5(arg0->unk0, v);
            func_808000D4_chnewfreezy(arg0);
            func_808000AC_chnewfreezy((s32)arg0);
        }
        break;
    case 0x3F:
        _sufreezy_entrypoint_6(arg0->unk0, v);
        break;
    case 0x40:
        func_80800068_chnewfreezy(arg0);
        _sufreezy_entrypoint_7(arg0->unk0, v);
        func_808000D4_chnewfreezy(arg0);
        func_808000AC_chnewfreezy((s32)arg0);
        break;
    case 0x95:
        if (_subaddielink_entrypoint_3(actor_getAdditionalMem(arg0, 1)) == 0)
        {
            actor_mark_delete(arg0);
        }
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

extern ActorData D_80801978_chnewfreezy;
ActorData* chnewfreezy_entrypoint_1()
{
    return &D_80801978_chnewfreezy;
}
