#include "common.h"

extern ActorData D_80800B20_chflamer;

/* ---- prototypes needed by this unit ---- */
void* actor_getAdditionalMem(Actor*, u32);
s32 func_800BF8E4();
void _subaddielink_entrypoint_3(s32*);
s32 _subaddielink_entrypoint_4(s32*);
void _subaddielink_entrypoint_0(s32*);
void _subaddielink_entrypoint_1(s32*, s32);
s32 func_800C8A98(void);
void func_800C8CB8(s32, f32*);
void func_800C8E84(s32, u32*);
void func_800C8E54(s32, f32, f32);
s32 event_sendToActor(Actor*, s32, s32);
s32 rand_iBounded(s32, s32);
f32 rand_fBounded(f32, f32);
int rand_percentChance(f32);
void ml_vec3f_copy(f32*, f32*);
void ml_vec3f_add(f32*, f32*);
void ml_vec3f_subtract(f32*, f32*);
void ml_vec3s_to_vec3f(f32*, s16*);
void ml_vec3f_to_vec3s(s16*, f32*);
void ml_vec3f_assign_value(f32*, f32, f32, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
s32 ml_min_i(s32, s32);
s32 _subaddievolume_entrypoint_0(Actor*, f32*, s32, s32, s32*);
void _subaddieaudioloop_entrypoint_5(Actor*, s32, s32, s32, s32*);
f32 func_80103F38(Actor*, f32*);
s32 func_800E3E8C(s32, f32);
void func_800F2F60(s32*, s32*, f32);
void* asset_load(s32);
void func_800E2588(u32);
void func_800E2594(u32, void*);
void func_800E2720(s32, s32, s32, s16*, f32*, s32);
void func_800E2A14(s32);
Actor* func_80106790(Unk80132ED0*);
Actor* func_801084B0(s32, Actor**);
void _chbaddiesetup_entrypoint_2(s32*, Unk80132ED0*, s32);
s32 func_8010114C(Unk80132ED0*, s32, s32);
extern s32 D_80800B68_chflamer;
extern s32 D_80800B7C_chflamer[];
void func_808008C0_chflamer(Actor*, f32*);

/* ---- flamer additional memory ---- */
typedef struct {
    /* 0x00 */ s32 unk0;   /* light handle */
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 pos[3];
    /* 0x0E */ u8 padE[6];
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 pad15;
    /* 0x16 */ s16 count;
    /* 0x18 */ s16 limit;
    /* 0x1A */ u8 pad1A[2];
    /* 0x1C */ u8 pad1C[0x1AC - 0x1C];
    /* 0x1AC */ s32 unk1AC;
    /* 0x1B0 */ f32 unk1B0;
    /* 0x1B4 */ s32 unk1B4[8];
} ChFlamerMem;

ActorData* chflamer_entrypoint_0()
{
    return &D_80800B20_chflamer;
}
void func_8080000C_chflamer(Actor* arg0)
{
    ChFlamerMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->count = 0;
    mem->limit = 0;
    mem->unk1AC = 0;
    if (func_800BF8E4() > 0) {
        mem->unk4 = 0x190;
    }
}

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 pos[3];
    /* 0x0E */ u8 padE[2];
    /* 0x10 */ f32 unk10;
} ChFlamerParticle;

f32 time_getDelta(void);
s32 timer_reachedZero(f32*);
s32 func_801072A8(Actor*);
s32 _chlightfader_entrypoint_1(s32, f32, s32);
void func_800FFA88(Unk80132ED0*);
f32 func_800EFC7C(f32*, f32*);
void ml_vec3f_set_length(f32*, f32);
void ml_getdiff_vec3f(f32*, f32*, f32*);
void rare_memcpy(void*, void*, int);
void func_80800738_chflamer(Actor*);
s32 func_808007A8_chflamer(Actor*, Actor*);
void func_8080098C_chflamer(Actor*);
void func_808009C0_chflamer(Actor*, Actor*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flamer/func_80800050_chflamer.s")
#else
// NONMATCHING: sp44/sp50 vectors 4 bytes higher on the stack, loop-tail scheduling
void func_80800050_chflamer(Actor* arg0)
{
    ChFlamerMem* mem;
    Actor* link;
    ChFlamerParticle* p;
    f32 delta;
    f32 spd;
    f32 vel;
    f32 sp50[3];
    f32 sp44[3];
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    link = (Actor*)_subaddielink_entrypoint_4((s32*)((u8*)mem + 0x1B4));
    if (link != NULL && func_801072A8(link) == 0) {
        mem->unk1B0 = func_80103F38(link, NULL);
        ml_vec3f_copy(arg0->position, link->position);
        ml_vec3f_copy(arg0->rotation, link->rotation);
        arg0->scale = link->scale;
    }
    func_8080098C_chflamer(arg0);
    switch (arg0->unk70_10) {
    case 1:
        if (link == NULL || !(*(u8*)((u8*)link + 0x74) & 1)) {
            func_80800738_chflamer(arg0);
            link = NULL;
        }
        mem->limit += 2;
        if (mem->limit >= 0x14) {
            mem->limit = 0x14;
            *(u8*)((u8*)arg0 + 0x72) = (*(u8*)((u8*)arg0 + 0x72) & 0xFF03) | 8;
        }
        break;
    case 2:
        if (timer_reachedZero(&arg0->unk58) || link == NULL || !(*(u8*)((u8*)link + 0x74) & 1)) {
            func_80800738_chflamer(arg0);
            link = NULL;
        }
        break;
    case 3:
        mem->limit--;
        if (mem->limit <= 0) {
            mem->limit = 0;
            if (mem->count == 0) {
                if (func_800BF8E4() > 0) {
                    mem->unk0 = _chlightfader_entrypoint_1(mem->unk0, 1.0f, 2);
                }
                func_800FFA88(arg0->unk0);
                return;
            }
        }
        break;
    }
    if (func_808007A8_chflamer(arg0, link) != 0) {
        delta = time_getDelta();
        spd = delta * 50.0f;
        vel = delta * 300.0f;
        p = (ChFlamerParticle*)((u8*)mem + 0x1C);
        i = 0;
        while (i < mem->count) {
            p->unk0 += delta * 15.0f;
            if ((s32)p->unk0 >= 9) {
                mem->count--;
                if (mem->count > 0) {
                    rare_memcpy(p, (u8*)mem + mem->count * 0x14 + 0x1C, 0x14);
                }
                continue;
            }
            p->unk4 = p->unk4 + vel;
            p->pos[1] = p->pos[1] + delta * p->unk4;
            ml_vec3s_to_vec3f(sp50, p->pos);
            ml_vec3f_add(sp50, arg0->position);
            if (func_800EFC7C(sp50, arg0->position) > 1600.0f) {
                ml_getdiff_vec3f(sp44, arg0->position, sp50);
                sp44[1] = 0.0f;
                ml_vec3f_set_length(sp44, spd);
                p->pos[0] = p->pos[0] + sp44[0];
                p->pos[2] = p->pos[2] + sp44[2];
            }
            p++;
            i++;
        }
    }
    if (func_800BF8E4() > 0) {
        func_808009C0_chflamer(arg0, link);
    }
}
#endif

void func_80800434_chflamer(Actor* arg0, s32 arg1)
{
    ChFlamerMem* mem;
    ChFlamerParticle* p;
    void* asset;
    f32 scale;
    f32 s;
    f32 sp68[3];
    f32 sp5C[3];
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    asset = asset_load(0x9CE);
    func_800E2588(1);
    func_800E2594(arg1, asset);
    s = ml_map_f(mem->unk1B0, 50.0f, 200.0f, 0.6f, 1.6f) * 0.5f;
    p = (ChFlamerParticle*)((u8*)mem + 0x1C);
    for (i = 0; i < mem->count; i++) {
        scale = p->unk10 * s;
        ml_vec3s_to_vec3f(sp68, p->pos);
        ml_vec3f_add(sp68, arg0->position);
        ml_vec3f_assign_value(sp5C, scale, scale, scale);
        func_800E2720(arg1, (s32)p->unk0, p->unk6, (s16*)sp68, sp5C, 0xC0);
        p++;
    }
    func_800E2A14(arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flamer/func_80800594_chflamer.s")
#else
// NONMATCHING: result in v1 not v0, plain branch instead of branch-likely
s32 func_80800594_chflamer(Actor* arg0, s32 arg1, s32 arg2)
{
    ChFlamerMem* mem;
    s32 ret;

    if (arg1 == 0x95) {
        mem = actor_getAdditionalMem(arg0, 0);
        _subaddielink_entrypoint_3((s32*)((u8*)mem + 0x1B4));
        if (func_800BF8E4() > 0) {
            mem->unk0 = func_800C8A98();
            mem->unk14 = 0;
        }
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flamer/chflamer_entrypoint_1.s")
#else
// NONMATCHING: flag byte kept in v1 instead of v0
void _chflamer_entrypoint_2(s32);

void chflamer_entrypoint_1(Actor* arg0, Actor* arg1)
{
    u8 flag;

    if (arg0->unk64_17) {
        return;
    }
    flag = *(u8*)((u8*)arg0 + 0x74);
    if (flag & 1) {
        return;
    }
    if (arg1 != NULL && (*(u16*)((u8*)arg1 + 0x18) & 1)) {
        func_8010114C((Unk80132ED0*)arg1, 0x92, 0);
        flag = *(u8*)((u8*)arg0 + 0x74);
    }
    *(u8*)((u8*)arg0 + 0x74) = flag | 1;
    event_sendToActor(arg0, 0x2B, 1);
    _chbaddiesetup_entrypoint_2(&_chflamer_entrypoint_2, arg0->unk0, 0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flamer/chflamer_entrypoint_2.s")
#else
// NONMATCHING: stack slots/register choice/scheduling in the spawn block
void chflamer_entrypoint_2(Unk80132ED0* arg0, s32 arg1)
{
    Actor* actor;
    Actor* spawn;
    void* mem;

    actor = func_80106790(arg0);
    if (actor->unk64_17) {
        return;
    }
    spawn = func_801084B0(0x3A2, &actor);
    if (spawn != NULL) {
        mem = actor_getAdditionalMem(spawn, 0);
        _subaddielink_entrypoint_1((s32*)((u8*)mem + 0x1B4), (s32)arg0);
        *(f32*)((u8*)spawn + 0x58) = rand_fBounded(4.0f, 6.0f);
        *(u8*)((u8*)spawn + 0x72) = (*(u8*)((u8*)spawn + 0x72) & 0xFF03) | 4;
    }
}
#endif

void func_80800738_chflamer(Actor* arg0)
{
    ChFlamerMem* mem;
    Actor* link;

    mem = actor_getAdditionalMem(arg0, 0);
    link = (Actor*)_subaddielink_entrypoint_4((s32*)((u8*)mem + 0x1B4));
    if (link != NULL) {
        *(u8*)((u8*)link + 0x74) &= 0xFFFE;
        event_sendToActor(link, 0x2B, 0);
    }
    _subaddielink_entrypoint_0((s32*)((u8*)mem + 0x1B4));
    *(u8*)((u8*)arg0 + 0x72) = (*(u8*)((u8*)arg0 + 0x72) & 0xFF03) | 0xC;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flamer/func_808007A8_chflamer.s")
#else
// NONMATCHING: local buffer sits at sp+0x64, original has it at sp+0x68 (one more 4-byte local below it)
s32 func_808007A8_chflamer(Actor* arg0, Actor* arg1)
{
    ChFlamerMem* mem;
    f32 sp68[0x14][3];
    s32 count;
    s32 i;
    s32 n;

    mem = actor_getAdditionalMem(arg0, 0);
    count = 0;
    if (mem->count >= mem->limit) {
        return 1;
    }
    while (mem->count < mem->limit) {
        n = _subaddievolume_entrypoint_0(arg1, sp68[0], 2, ml_min_i(0x14, mem->limit - mem->count), &mem->unk1AC);
        if (n >= 0) {
            count++;
        }
        if (n <= 0) {
            break;
        }
        for (i = 0; i < n; i++) {
            func_808008C0_chflamer(arg0, sp68[i]);
        }
    }
    return count;
}
#endif

void func_808008C0_chflamer(Actor* arg0, f32* arg1)
{
    ChFlamerMem* mem;
    ChFlamerParticle* p;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->count < mem->limit) {
        p = (ChFlamerParticle*)((u8*)mem + 0x1C) + mem->count;
        p->unk0 = 0.0f;
        p->unk4 = rand_iBounded(0x1E, 0x28);
        p->unk10 = rand_fBounded(0.8f, 1.2f);
        p->unk6 = rand_percentChance(0.5f);
        ml_vec3f_subtract(arg1, arg0->position);
        ml_vec3f_to_vec3s(p->pos, arg1);
        mem->count++;
    }
}

void func_8080098C_chflamer(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_5(arg0, (s32)(arg0->position), 1, -1, &D_80800B68_chflamer);
}

void func_808009C0_chflamer(Actor* arg0, Actor* arg1)
{
    ChFlamerMem* mem;
    f32 sp40[3];
    f32 dist;
    s32 pad38;
    f32 sp2C[3];

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg1 != NULL) {
        dist = func_80103F38(arg1, sp40) * 0.75f;
        mem->unk4 = dist;
    } else {
        dist = mem->unk4;
        ml_vec3f_copy(sp40, (f32*)((u8*)mem + 8));
    }
    if (!mem->unk14 || func_800E3E8C((s32)((u8*)arg0 + 4), 3.0f * dist) ||
        func_800E3E8C((s32)((u8*)mem + 8), 3.0f * dist)) {
        func_800F2F60((s32*)sp2C, D_80800B7C_chflamer, rand_fBounded(0.8f, 1.0f));
        ml_vec3f_copy((f32*)((u8*)mem + 8), sp40);
        func_800C8CB8(mem->unk0, sp40);
        func_800C8E84(mem->unk0, (u32*)sp2C);
        func_800C8E54(mem->unk0, dist, 3.0f * dist);
    }
    mem->unk14 = 1;
}
