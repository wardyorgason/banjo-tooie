#include "common.h"

typedef struct {
    /* 0x00 */ void* unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
} ClinkerMem;

typedef struct {
    /* 0x00 */ void* unk0;
    /* 0x04 */ f32 unk4;
} ClinkerMemF;

typedef struct {
    /* 0x00 */ void* unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ void* unk8[2];
    /* 0x10 */ f32 unk10[2];
    /* 0x18 */ s32 unk18;
} ClinkerMem2;

typedef struct {
    /* 0x00 */ s16 position[3];
    /* 0x06 */ u16 unk6_7 : 9;
    /* 0x06 */ u16 unk6_1 : 6;
    /* 0x06 */ u16 unk6_0 : 1;
    /* 0x08 */ u16 PropID;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u32 flags;
} PropC;

void* actor_getAdditionalMem(Actor*, u32);
void func_800DF744(s32, s32);
void func_80101870(Actor*, void*);
s32 event_sendToActorsOfType(s32, s32, s32);
void func_80800304_chclinker(Actor*, s32);
s32 actor_disableCollision(Actor*);
void _subaddieDll_entrypoint_4(Actor*, u32);
void func_80101FDC(Actor*, u32);
void _susubgame_entrypoint_11(s32);
void func_808005BC_chclinker(Unk80132ED0*, Actor*);
void func_808000F4_chclinker(Actor*);
void ml_vec3f_copy(f32*, f32*);
void ml_translateAngleDist(f32*, f32, f32);
s32 func_800BEF00(f32*, f32*, f32*, s32);
void func_80103014(Actor*);
void _subaddiezone_entrypoint_0(Actor*);
s32 timer_reachedZero(f32*);
void collectable_spawnItem(s32, s32, f32*, s32, void*);
u32 character_getActiveIndex(void);
void func_800F7F98(u32, s32);
void _chmrtannoy_entrypoint_0(void);
void _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, s32, f32*, u32);
s32 func_800D211C(s32);
s32 func_800D395C();
u32 collectable_isSpawned(s32, s32);
void func_80103110(Actor*, u32);

/* prototypes for ds2 unit */
typedef struct {
    s32 unk0;
    f32 unk4;
} ClinkerMemF2;
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
s32 func_800CEAA8(s32);
s32 func_800D284C(s32);
void func_80108B04(Actor*, u32);
s32 func_800F7B9C(s32, u32);
s32 func_800F7C58(s32, s32, s32);
void _gcfrontend_entrypoint_9(s32);
s32 func_8010114C(Unk80132ED0*, s32, s32);
s32 func_800D2054(s32, s32, s32);
void func_800FC63C(u32, u32);
typedef struct {
    s16 a;
    s16 b;
} ClinkerPair;
s32 func_8080045C_chclinker(Actor**);
void func_800C4AF0(f32*, void*);
Actor* func_80106790(Unk80132ED0*);
s32 func_8010C710(Actor*);
s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);
s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
void func_800BA994(void*, s16, s16, s16, s16, s16, s16);
void func_800BA22C(s32, s32);
s32 func_800D24E8(s32, s32, s32);
void func_800D2498(s32, s32, s32);
s32 func_800CEAD0(s32);
f32 time_getDelta(void);
f32 ml_min_f(f32, f32);
void func_808008E0_chclinker(Actor*, s32);
void func_808006A4_chclinker(Actor*);
s32 _gccubesearch_entrypoint_9(s32, Prop**, s32);
Actor* func_801085CC(s32, s16*, u32);
s32 func_80101E14(Actor*, f32);
void func_8010D930(s32, s32, f32*, s32*);
extern s32 D_8080151C_chclinker;
extern s32 D_80801534_chclinker;
extern s32 D_8080154C_chclinker;
extern s32 D_80801408_chclinker;
extern s32 D_80801418_chclinker;
extern s32 D_80801444_chclinker;
extern s32 D_8080148C_chclinker;
s32 _glcutDll_entrypoint_19(u32);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
s32 func_800EA090(void);
s32 ability_getValue(s32);
s32 character_getTransform(s32);
s32 func_800DA9E4(s32, s32);
void func_800F49D4(s32, void*, s32);
extern void _bsfirstp_entrypoint_18();
void func_8080100C_chclinker(Actor*, s32);
void _capod_entrypoint_14(void);
s32 func_80800BDC_chclinker(Actor*, s32);
s32 func_808011A8_chclinker(Actor*, s32, s32);

void func_808003A8_chclinker(Actor* arg0);

void func_80800000_chclinker(Actor* arg0)
{
    ClinkerMem* mem;
    s32 spawned;
    s32 notSpawned;

    mem = actor_getAdditionalMem(arg0, 0);
    func_808003A8_chclinker(arg0);
    spawned = func_800D395C();
    notSpawned = collectable_isSpawned(0x35, 1) == 0;
    if (spawned || notSpawned) {
        mem->unk4 = 1;
    } else {
        mem->unk4 = 0;
        actor_disableCollision(arg0);
        func_80103110(arg0, 0);
    }
}

void func_80800088_chclinker(Actor* arg0)
{
    ClinkerMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch ((u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10) {
        case 1:
            func_808005BC_chclinker((void*)mem->unk0, arg0);
            break;
        case 2:
            func_808000F4_chclinker(arg0);
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/clinker/func_808000F4_chclinker.s")
#else
// NONMATCHING: frame 72 vs 64 and every spill slot +4/+8; instructions identical
void func_808000F4_chclinker(Actor* arg0)
{
    ClinkerMem* mem;
    s32 obj;
    f32 rot;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (mem->unk8) {
        case 0:
            func_800C4AF0(arg0->position, &D_80801408_chclinker);
            obj = func_800BBCB8(arg0->position, NULL, 1.0f, 1, &D_80801418_chclinker);
            obj = func_800BABB8(0, arg0->position, NULL, 1.0f, &D_80801444_chclinker);
            rot = arg0->rotation[1];
            func_800BA994(obj, -0x1E, (s16)(rot - 45.0f), 0x1C2, 0x1E, (s16)(rot + 45.0f), 0x258);
            func_800BA22C(obj, 8);
            obj = func_800BABB8(0, arg0->position, NULL, 1.0f, &D_8080148C_chclinker);
            rot = arg0->rotation[1];
            func_800BA994(obj, -0x1E, (s16)(rot - 45.0f), 0x64, 0x1E, (s16)(rot + 45.0f), 0xC8);
            func_800BA22C(obj, 4);
            arg0->unk58 = 0.1f;
            mem->unk8 = 1;
            break;
        case 1:
            if (timer_reachedZero(&arg0->unk58)) {
                mem->unk4 = 0;
                func_80103110(arg0, 0);
            }
            break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/clinker/func_808002B0_chclinker.s")
#else
// NONMATCHING: result kept in v1 then moved to v0 (original uses v0 plus an extra b)
s32 func_808002B0_chclinker(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 ret;

    if (arg1 != 0x40) {
        ret = 0;
    } else {
        event_sendToActorsOfType(0x2BF, 0x4F, 0);
        func_80800304_chclinker(arg0, 2);
        ret = 1;
    }
    return ret;
}
#endif

void func_80800304_chclinker(Actor* arg0, s32 arg1)
{
    ClinkerMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg1 == 2) {
        actor_disableCollision(arg0);
        _subaddieDll_entrypoint_4(arg0, 1);
        mem->unk8 = 0;
    }
    func_80101FDC(arg0, arg1);
}

void func_80800368_chclinker(Actor* arg0, void* arg1)
{
    ClinkerMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_800DF744(3, mem->unk4);
    func_80101870(arg0, arg1);
}

void func_808003A8_chclinker(Actor* arg0)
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
        ml_translateAngleDist(arg0->position, arg0->rotation[1], 5.0f);
        func_80103014(arg0);
        _subaddiezone_entrypoint_0(arg0);
    }
}

extern ActorData D_808014D4_chclinker;
ActorData* chclinker_entrypoint_0()
{
    return &D_808014D4_chclinker;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/clinker/func_8080045C_chclinker.s")
#else
// NONMATCHING: 0x7FFFFF mask hoisted into an extra saved reg (s2/s4) instead of rematerialised via $at; regs shifted, dead branch dropped
s32 func_8080045C_chclinker(Actor** arg0)
{
    Unk80132ED0* unk;
    ClinkerMem* mem;
    Prop* props[0x28];
    Actor* a;
    s32 count;
    s32 i;
    s32 ret;

    unk = (*arg0)->unk0;
    count = _gccubesearch_entrypoint_9(0x2BA, props, 0x28);
    if (count > 0) {
        i = 0;
        do {
            a = func_801085CC(0x2C1, (s16*)props[i], ((PropC*)props[i])->flags >> 23);
            a->scale = (f32)(((PropC*)props[i])->flags & 0x7FFFFF) * 0.01f;
            mem = actor_getAdditionalMem(a, 0);
            mem->unk0 = unk;
            i++;
        } while (i < count);
    }
    a = func_80106790(unk);
    mem = actor_getAdditionalMem(a, 0);
    mem->unk0 = (void*)count;
    *arg0 = a;
    ret = 0;
    if (count != 0) {
        ret = 1;
    }
    return ret;
}
#endif

void func_80800574_chclinker(s32 arg0)
{
    arg0 = 0;
    _susubgame_entrypoint_11(arg0);
}

void func_80800598_chclinker(Actor* arg0)
{
    ClinkerMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk18 = 0;
}

void func_808005BC_chclinker(Unk80132ED0* arg0, Actor* arg1)
{
    Actor* actor;
    ClinkerMem2* mem;
    s32 i;
    s32 idx;
    s32 val;

    actor = func_80106790(arg0);
    mem = actor_getAdditionalMem(actor, 0);
    val = func_8010C710(arg1);
    idx = 0;
    for (i = 0; i < mem->unk18; i++) {
        if (mem->unk10[i] < (f32)val) {
            idx = i + 1;
        }
    }
    switch (idx) {
        case 0:
            mem->unk8[1] = mem->unk8[0];
            mem->unk10[1] = mem->unk10[0];
            /* fallthrough */
        case 1:
            mem->unk8[idx] = arg1->unk0;
            mem->unk10[idx] = (f32)val;
            if (++mem->unk18 >= 3) {
                mem->unk18 = 2;
            }
            break;
    }
}

void func_808006A4_chclinker(Actor* arg0)
{
    ClinkerMem2* mem;
    s32 i;
    Actor* actor;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < mem->unk18; i++) {
        actor = func_80106790(mem->unk8[i]);
        if (func_80101E14(actor, 0.25f)) {
            func_8010D930(((u8*)&D_8080154C_chclinker)[i], 0, actor->position, (s32*)&D_8080151C_chclinker);
        }
        if (func_80101E14(actor, 0.8f)) {
            func_8010D930(((u8*)&D_8080154C_chclinker)[i], 0, actor->position, (s32*)&D_80801534_chclinker);
        }
    }
    mem->unk18 = 0;
}

void func_808007BC_chclinker(Actor* arg0)
{
    ClinkerMemF* mem;
    s32 state;

    mem = actor_getAdditionalMem(arg0, 0);
    func_808006A4_chclinker(arg0);
    state = (u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10;
    switch (state) {
        case 2:
            func_800D24E8(0x103, (s32)mem->unk0, 0);
            if (func_800CEAD0(0)) {
                func_808008E0_chclinker(arg0, 3);
            }
            break;
        case 3:
            func_800D24E8(0x103, (s32)mem->unk0, 0);
            break;
        case 6:
            mem->unk4 = ml_min_f(time_getDelta() + mem->unk4, 999.0f);
            func_800D24E8(0x103, (s32)mem->unk0, 0);
            func_800D2498(0xCC, (s32)mem->unk4, 0);
            break;
        case 7:
            break;
    }
}

void func_808008C0_chclinker(s32 arg0)
{
    func_808008E0_chclinker(arg0,0x5);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/clinker/func_808008E0_chclinker.s")
#else
// NONMATCHING: frame 8 bytes larger in original, spill slots, n in a2 vs v1, rodata jtbl label
void func_808008E0_chclinker(Actor* arg0, s32 arg1)
{
    ClinkerMemF2* mem;
    s32 idx;
    s32 sp1C;
    u32 n;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg1 == arg0->unk70_10) {
        return;
    }
    switch (arg1) {
    case 2:
        _gcfrontend_entrypoint_9(0x6C);
        func_800D2498(0x103, mem->unk0, 0);
        n = arg0->unk74_7;
        func_800CE8D8(0, (f32)n, n);
        func_800CE88C(0, 1);
        break;
    case 4:
        func_800FC63C(0x10, -1);
        func_80800BDC_chclinker(arg0, 0x1372);
        if (func_800CEAA8(0)) {
            func_800CE88C(0, 0);
        }
        if (arg0->unk3C != 0) {
            func_8010114C(arg0->unk3C, 0x4F, 0);
            arg0->unk3C = 0;
        }
        break;
    case 5:
        func_800D284C(0x103);
        if (func_800D395C()) {
            func_800D284C(0xCC);
        } else {
            if (func_800CEAA8(0)) {
                func_800CE88C(0, 0);
            }
            func_800D284C(0xCC);
        }
        break;
    case 3:
        func_80108B04(arg0, 0);
        func_80800BDC_chclinker(arg0, 0x1371);
        break;
    case 9:
        idx = character_getActiveIndex();
        func_800F49D4(idx, 0, 0);
        func_800F7B9C(idx, 0x8F);
        func_800F7B9C(idx, 0x62);
        func_800F7C58(idx, 0x61, 0);
        func_80800BDC_chclinker(arg0, func_800D211C(0x94) ? 0x137C : 0xCEC);
        func_800F7F98(character_getActiveIndex(), 1);
        break;
    case 6:
        mem->unk4 = 0.0f;
        func_800D2498(0x103, mem->unk0, 0);
        func_800D2498(0xCC, (s32)mem->unk4, 0);
        break;
    case 7:
        switch (func_800D2054(1, 0x94, (s32)mem->unk4)) {
        case -1:
            sp1C = 0x137F;
            break;
        case 0:
            sp1C = 0x137E;
            break;
        case 1:
            sp1C = 0x137D;
            break;
        }
        func_800FC63C(0x10, -1);
        func_80800BDC_chclinker(arg0, sp1C);
        break;
    case 8:
        func_80800BDC_chclinker(arg0, 0xCEB);
        break;
    }
    func_80101FDC(arg0, arg1);
}
#endif

s32 func_80800BDC_chclinker(Actor* arg0, s32 arg1)
{
    s32 a2;

    switch (arg1) {
    case 0x1372:
    default:
        a2 = 0x22;
        func_800F7F98(character_getActiveIndex(), 1);
        break;
    case 0x1371:
        a2 = 0x23;
        break;
    case 0x1373:
        a2 = 7;
        break;
    case 0xCEC:
    case 0x137C:
        a2 = 0x23;
        break;
    case 0xCEB:
        a2 = 0x144;
        break;
    }
    _chmrtannoy_entrypoint_0();
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, a2, arg0->position, 0xA3);
    return 1;
}

s32 func_80800C9C_chclinker(Actor* arg0, s32 arg1, s32 arg2)
{
    ClinkerMemF* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x137C:
            return func_800D211C(0x94);
        case 0x137D:
        case 0x137E:
        case 0x137F:
            return (s32)mem->unk4;
    }
    return 0;
}

void func_80800D24_chclinker(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (func_800C064C()) {
    case 0x1372:
        _glcutDll_entrypoint_6(0x187, 0x87);
        break;
    case 0x137C:
        func_80800BDC_chclinker(arg0, 0xCEC);
        break;
    case 0xCEC:
        func_800F7F98(character_getActiveIndex(), 0);
        func_808008E0_chclinker(arg0, 6);
        break;
    case 0x137D:
    case 0x137E:
    case 0x137F:
        func_808008E0_chclinker(arg0, 8);
        break;
    case 0xCEB:
        if (arg2 > 0) {
            _gcfrontend_entrypoint_11();
        } else {
            _gcfrontend_entrypoint_10();
        }
        break;
    case 0x1371:
    case 0x1373:
    case 0x1374:
    case 0x1375:
    case 0x1376:
    case 0x1377:
    case 0x1378:
    case 0x1379:
    case 0x137A:
    case 0x137B:
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/clinker/func_80800E1C_chclinker.s")
#else
// NONMATCHING: scheduling of addiu t6 and rodata jtbl label
s32 func_80800E1C_chclinker(Actor* arg0, s32 arg1, ClinkerPair arg2)
{
    ClinkerMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x49:
        if (func_8080045C_chclinker(&arg0)) {
            actor_getAdditionalMem(arg0, 0);
            func_80800598_chclinker(arg0);
            if (func_800D395C()) {
                func_808008E0_chclinker(arg0, 9);
                return 1;
            }
            if (collectable_isSpawned(0x35, 1) == 0) {
                func_808008E0_chclinker(arg0, 2);
            }
        }
        break;
    case 0x4F:
        mem->unk0 = (void*)((s32)mem->unk0 - 1);
        if (mem->unk0 != 0) {
            func_800FC63C(0xE, -1);
            return 1;
        }
        func_808008E0_chclinker(arg0, func_800D395C() ? 7 : 4);
        return 1;
    case 0x3D:
        arg0->unk3C = *(Unk80132ED0**)func_801084B0(0x178, &arg0);
        break;
    case 0x30:
        return func_80800C9C_chclinker(arg0, arg2.a, arg2.b);
    case 0x2E:
        func_80800D24_chclinker(arg0, arg2.a, arg2.b);
        return 1;
    case 0x9F:
        func_808008E0_chclinker(arg0, 5);
        return 1;
    case 0x96:
        if (!func_800D395C()) {
            return 0;
        }
        func_808008E0_chclinker(arg0, 8);
        return 1;
    case 0x2F:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    default:
        return 0;
    }
    return 1;
}
#endif

extern ActorData D_80801550_chclinker;
ActorData* chclinker_entrypoint_1()
{
    return &D_80801550_chclinker;
}
void func_80800FFC_chclinker(s32 arg0) 
{
}
void func_80801004_chclinker(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/clinker/func_8080100C_chclinker.s")
#else
// NONMATCHING: arg0 kept in s0 instead of a stack slot; frame 32 vs 24; 0.15f at .rodata+244
void func_8080100C_chclinker(Actor* arg0, s32 arg1)
{
    s32 state;

    if (_glcutDll_entrypoint_19(0x87)) {
        _capod_entrypoint_13(arg0->unk0, NULL, 1, 0x900);
        func_80101FDC(arg0, 3);
        arg0->unk58 = 0.15f;
        return;
    }
    state = func_800EA090();
    switch (state) {
        case 1:
            if (!ability_getValue(0x15)) {
                return;
            }
            if (character_getTransform(0) == 1) {
                if (func_800DA9E4(0x6BA, 1) == 0) {
                    func_80101FDC(arg0, 2);
                    _capod_entrypoint_13(arg0->unk0, NULL, 5, 0x2020);
                    func_800F49D4(character_getActiveIndex(), _bsfirstp_entrypoint_18, 0);
                }
            }
            break;
        case 2:
            func_80101FDC(arg0, 4);
            _capod_entrypoint_13(arg0->unk0, NULL, 3, 0x2000);
            break;
    }
}
#endif

void func_8080112C_chclinker(Actor* arg0)
{
    switch ((u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10) {
        case 3:
            if (timer_reachedZero((f32*)((u8*)arg0 + 0x58))) {
                collectable_spawnItem(0x35, 1, 0, 1, 0);
                func_80101FDC(arg0, 1);
            }
            break;
        case 2:
        case 4:
            break;
    }
}

s32 func_808011A8_chclinker(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0x49:
            func_8080100C_chclinker(arg0, arg2);
            return 1;
        case 0xB:
            if (((u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10) == 4) {
                func_800F7F98(character_getActiveIndex(), 0);
                func_800F7B9C(character_getActiveIndex(), 0x73);
                func_80101FDC(arg0, 1);
                if (!collectable_isSpawned(0x35, 1)) {
                    func_80800BDC_chclinker(arg0, 0x1373);
                }
            }
            return 3;
        case 0x2E:
            func_800F7F98(character_getActiveIndex(), 0);
            return 1;
        case 0x77:
            if (((u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10) == 2) {
                func_800F7B9C(arg2, 0x73);
                func_80101FDC(arg0, 1);
                _capod_entrypoint_14();
                func_800F7B9C(character_getActiveIndex(), 0x99);
                return 1;
            }
            break;
    }
    return 0;
}

extern ActorData D_80801598_chclinker;
ActorData* chclinker_entrypoint_2()
{
    return &D_80801598_chclinker;
}
