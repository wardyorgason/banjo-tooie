#include "common.h"

/* prototypes for this unit */
typedef struct {
    u8 pad0[0x28];
    s32 unk28;
} ChKlungoDoorsLocal;

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ f32 unk4;
    /* 0x8 */ u32 unk8;
    /* 0xC */ u16 unkC;
    /* 0xE */ u8 unkE;
    /* 0xF */ u8 unkF;
} ChKlungoDoorEntry;

void _chdoor_entrypoint_0(Actor*);
s32 _chdoor_entrypoint_1(Actor*, s32, s32);
s32 _subaddiefade_entrypoint_0(Actor*);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
void _subaddieaudioloop_entrypoint_0(Actor*, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
s32 timer_reachedZero(f32*);
s32 actor_enableCollision(Actor*);
s32 actor_disableCollision(Actor*);
void actor_setCollision(Actor*, s32);
void func_80103110(Actor*, u32);
void func_80103140(Actor*, u32, u16);
s32 _chdoormake_entrypoint_3(Actor*, f32, f32, f32, s32, s32);
s32 _chdoormake_entrypoint_4(Actor*, s32, s32);
void _chdoormake_entrypoint_5(Actor*, f32);
void _chdoormake_entrypoint_6(Actor*, f32);
void _chdoormake_entrypoint_8(Actor*, u32);
f32 func_800EC75C(s32, f32*);
void _chelectricfence_entrypoint_1(Actor*, f32*);
void func_80102FDC(Actor*, f32);
void func_8010A800(Actor*, s32);
s32 map_getCurrent(void);

extern ActorData D_808004C0_chklungodoors;
extern ActorData D_80800508_chklungodoors;
extern ChKlungoDoorEntry D_80800490_chklungodoors[];
extern u8 D_8080049E_chklungodoors[];
extern u8 D_80800498_chklungodoors[];
extern u8 D_8080049A_chklungodoors[];
extern u32 D_80800550_chklungodoors[];

ActorData* chklungodoors_entrypoint_0()
{
    return &D_808004C0_chklungodoors;
}

ActorData* chklungodoors_entrypoint_1()
{
    return &D_80800508_chklungodoors;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/doors/func_80800018_chklungodoors.s")
#else
// NONMATCHING: only which register holds the table pointer vs the loop index ($s1/$s0 swapped)
void func_80800018_chklungodoors(Actor* arg0)
{
    ChKlungoDoorEntry* entry;
    s32 i;
    ChKlungoDoorEntry* p;
    s32 ret;

    entry = NULL;
    p = D_80800490_chklungodoors;
    for (i = 0; i != 3; i++, p++) {
        if (map_getCurrent() == p->unk0) {
            entry = p;
            ((ChKlungoDoorsLocal*)arg0)->unk28 = i;
            break;
        }
    }
    func_80102FDC(arg0, entry->unk4);
    func_8010A800(arg0, 0);
    if (arg0->unk6C_9 == 0x420) {
        if (entry->unkE != 0) {
            func_80103110(arg0, 1);
            ret = _chdoormake_entrypoint_4(arg0, 0xA82A, entry->unkC);
        } else {
            ret = _chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, (f32)entry->unk2, 0x122, entry->unkC);
        }
        if (ret != 0) {
            _chdoormake_entrypoint_5(arg0, 0.7f);
            _chdoormake_entrypoint_6(arg0, 2.0f);
            _chdoormake_entrypoint_8(arg0, entry->unkF);
        }
    } else {
        if (entry->unkE != 0) {
            func_80103110(arg0, 1);
            ret = _chdoormake_entrypoint_4(arg0, 0xA82A, -1);
        } else {
            ret = _chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, (f32)entry->unk2, 0x122, -1);
        }
        if (ret != 0) {
            _chdoormake_entrypoint_5(arg0, 0.7f);
            _chdoormake_entrypoint_6(arg0, 0.25f);
            _chdoormake_entrypoint_8(arg0, entry->unkF);
        }
    }
    if (entry->unkE != 0) {
        *(u16*)((u8*)arg0->unk0 + 0x24) = (*(u16*)((u8*)arg0->unk0 + 0x24) & 0x3F) | 0xCC40;
        func_80103110(arg0, 1);
        actor_setCollision(arg0, ret == 1);
    }
}
#endif

void func_80800234_chklungodoors(Actor* arg0)
{
    s32 fade;

    _chdoor_entrypoint_0(arg0);
    if (D_8080049E_chklungodoors[((ChKlungoDoorsLocal*)arg0)->unk28 * 16] != 0) {
        fade = _subaddiefade_entrypoint_0(arg0);
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, fade > 0, &D_80800550_chklungodoors);
        _subaddieaudioloop_entrypoint_0(arg0, ml_map_f((f32)fade, 0.0f, 255.0f, 0.7f, 1.4f));
        if ((((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) == 1 && timer_reachedZero((f32*)((u8*)arg0 + 0x2C)) != 0) {
            actor_enableCollision(arg0);
        }
    }
}


#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/doors/func_80800300_chklungodoors.s")
#else
// NONMATCHING: frame 48 vs 56 (original keeps a dead copy of arg2 at sp+40), .rodata vs R_80800484 label, delay-slot fill
s32 func_80800300_chklungodoors(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 tmp;
    f32 sp2C;

    switch (arg1) {
    case 0x95:
        switch (arg0->unk6C_9) {
        case 0x41F:
            func_80103140(arg0, *(u16*)(D_80800498_chklungodoors + ((ChKlungoDoorsLocal*)arg0)->unk28 * 16), arg0->unk0->unk16);
            break;
        case 0x420:
            func_80103140(arg0, *(u16*)(D_8080049A_chklungodoors + ((ChKlungoDoorsLocal*)arg0)->unk28 * 16), arg0->unk0->unk16);
            break;
        }
        break;
    case 7:
        if (D_8080049E_chklungodoors[((ChKlungoDoorsLocal*)arg0)->unk28 * 16] != 0) {
            actor_disableCollision(arg0);
        }
        break;
    case 8:
        if (D_8080049E_chklungodoors[((ChKlungoDoorsLocal*)arg0)->unk28 * 16] != 0) {
            actor_disableCollision(arg0);
        }
        break;
    case 0x3F:
        tmp = arg2;
        func_800EC75C(tmp, &sp2C);
        _chelectricfence_entrypoint_1(arg0, &sp2C);
        *(f32*)((u8*)arg0 + 0x2C) = 0.2f;
        actor_disableCollision(arg0);
        return 1;
    }
    return _chdoor_entrypoint_1(arg0, arg1, arg2);
}
#endif
