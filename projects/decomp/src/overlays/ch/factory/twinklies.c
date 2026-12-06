#include "common.h"
#include "ba/playerstate.h"

/* prototypes */
void* actor_getAdditionalMem(Actor*, u32);
s32 timer_reachedZero(f32*);
f32 func_800F12D4(f32, f32, f32, f32, f32);
f32 rand_fBounded(f32, f32);
void func_808006C0_chfactorytwinklies(Actor*);
void func_800A16BC(s32);
s32 func_800CEAA8(s32);
void func_800CE88C(s32, s32);
s32 _susubgame_entrypoint_2(Actor*, void*);
void _susubgame_entrypoint_4(Actor*, void*);
u32 func_800FDC28(u32);
s32 _subaddiemulti_entrypoint_2(void);
void func_80101FDC(Actor*, u32);
void _gcfrontend_entrypoint_10();
s32 _chlightfader_entrypoint_1(s32, f32, s32);
void func_80801DD8_chfactorytwinklies(Actor*, s32);
void func_800CE8D8(s32, f32, s32);
s32 flag_getValue(s32);
void _subaddiemulti_entrypoint_4(s32);
s16 func_800D211C(s32);
s32 character_getActiveIndex(void);
Actor* func_80108528(s32, f32[3], s32, Actor**);
void func_800CD08C(s32, f32*);
s32 rand_iBounded(s32, s32);
void ml_vec3f_copy(f32*, f32*);
void func_80800A84_chfactorytwinklies(Actor*, s32);
s32 _gcstatusDll_entrypoint_11(void);
f32 ml_map_f(f32, f32, f32, f32, f32);
void func_800F849C(s32, f32);
void func_80800D00_chfactorytwinklies(Actor*);
void func_800946C4(PlayerState*, s32);
void func_800D2748(s32, s32);
PlayerState* character_getPlayerState(s32);
void _subaddiemulti_entrypoint_3(s32);
void func_80800DE0_chfactorytwinklies(Actor*);
void func_80801108_chfactorytwinklies(Actor*, s32, s32);
s32 func_80801174_chfactorytwinklies(Actor*, s32, s32);
void _subaddiemulti_entrypoint_1(s32, s32);
s32 func_8080105C_chfactorytwinklies(Actor*, s32, s32);
s32 func_800D24E8(s32, s32, s32);
s32 func_800D28A0(s32);
void func_808013BC_chfactorytwinklies(Actor*, s32);
void func_800F5A2C(s32, s32, f32[3]);
void func_80102FDC(Actor*, f32);
s32 map_getCurrent(void);
Actor* _subaddiefind_entrypoint_2(s32, s32);
void _susubgame_entrypoint_0(Actor*, void*, s32);
void _susubgame_entrypoint_11(s32);
s32 character_getTransform(s32);
Actor* func_80106790(Unk80132ED0*);
s32 func_800CEAD0(s32);
s32 character_isStable(s32);
s32 func_800F55FC(s32);
void _chscorepoints_entrypoint_2(s32, s32, f32*, s32);
void func_80108B04(Actor*, u32);
void func_8010A3E8(Actor*, f32);
s32 _subaddieDll_entrypoint_1(Actor*);
void _subaddierouteDll_entrypoint_3(Actor*, void*, f32*);
void _subaddierouteDll_entrypoint_1(Actor*);
s32 func_800C8A98(void);
void func_800C8E54(s32, f32, f32);
void func_800C8E84(s32, u32[3]);
void func_8010D930(s32, s32, f32*, s32*);
s32 actor_disableCollision(Actor*);
f32 func_80801ED0_chfactorytwinklies(Actor*);
f32 func_80801FAC_chfactorytwinklies(Actor*);
void func_800AA20C(s32, s32);
void func_800FC6B0(u32);
void func_808011B0_chfactorytwinklies(Actor*);
void func_800D2498(s32, s32, s32);
void func_800F7ECC(s32, s32, f32);
void func_800F8300(s32, s32, f32*);
s32 func_80800B80_chfactorytwinklies(Actor*, s32*);
s32 _susubgame_entrypoint_9(void);
s32 collectable_isCollected(s32, s32);
s32 collectable_isSpawned(s32, s32);
s32 func_800D2054(s32, s32, s32);
s32 func_800C954C(void);
void _chmrtannoy_entrypoint_0(void);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
s32 _subaddiefind_entrypoint_9(s32);
s32 func_800D9154(f32*, f32);
f32 rand_f(void);
void func_800F82D4(s32, s32);
s32 func_800D395C(void);
void _gcfrontend_entrypoint_11(void);
void _gcfrontend_entrypoint_9(s32);
u32 _gcgoto_entrypoint_1(u32, u32);
void _subaddiefade_entrypoint_3(Actor*);
void collectable_spawnItem(u32, s32, f32*, u32, void*);
void _susubgame_entrypoint_6(Actor*, void*, s32, s32, s32);
void func_80800748_chfactorytwinklies(Actor*, s32, s32);

extern ActorData D_80802218_chfactorytwinklies;
ActorData* chfactorytwinklies_entrypoint_0()
{
    return &D_80802218_chfactorytwinklies;
}
extern ActorData D_80802260_chfactorytwinklies;
ActorData* chfactorytwinklies_entrypoint_1()
{
    return &D_80802260_chfactorytwinklies;
}
extern ActorData D_808022A8_chfactorytwinklies;
ActorData* chfactorytwinklies_entrypoint_2()
{
    return &D_808022A8_chfactorytwinklies;
}
extern ActorData D_808022F0_chfactorytwinklies;
ActorData* chfactorytwinklies_entrypoint_3()
{
    return &D_808022F0_chfactorytwinklies;
}
extern ActorData D_80802338_chfactorytwinklies;
ActorData* chfactorytwinklies_entrypoint_4()
{
    return &D_80802338_chfactorytwinklies;
}
extern ActorData D_80802380_chfactorytwinklies;
ActorData* chfactorytwinklies_entrypoint_5()
{
    return &D_80802380_chfactorytwinklies;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/twinklies/func_80800048_chfactorytwinklies.s")
#else
// NONMATCHING: frame 48 vs 56 (the original spills the active index to two slots, 0x2C and 0x34),
// the loop's three 0x34/0x38/0x3C stores are scheduled before the counter/pointer increments here,
// and the i*12 shift uses t8 instead of t7
void func_80800048_chfactorytwinklies(Actor* arg0)
{
    void* mem;
    s32 idx;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    idx = character_getActiveIndex();
    i = 0;
    if (_gcstatusDll_entrypoint_11() > 0) {
        do {
            ((s32*)mem)[i] = 0;
            i++;
            ((s32*)mem)[i * 3 + 13] = 0;
            ((s32*)mem)[i * 3 + 14] = 0;
            ((s32*)mem)[i * 3 + 15] = 0;
        } while (i < _gcstatusDll_entrypoint_11());
    }
    func_800946C4(character_getPlayerState(idx), 1);
    _susubgame_entrypoint_0(arg0, (u8*)mem + 0xAC, 0);
    _susubgame_entrypoint_11(0);
    func_800A16BC(1);
    switch (character_getTransform(idx)) {
    case 0xA:
        func_800D2748(0xEF, 0x57);
        break;
    case 0xB:
        func_800D2748(0xEF, 0x58);
        break;
    case 0xD:
        func_800D2748(0xEF, 0x59);
        break;
    case 0x7:
        func_800D2748(0xEF, 0x5A);
        break;
    default:
        func_800D2748(0xEF, 0x5B);
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/twinklies/func_808001A0_chfactorytwinklies.s")
#else
// NONMATCHING: s0/s1 allocation in the 3-iteration loop and k selection, .rodata vs R_ float labels, dead li a0,59 in default
void func_808001A0_chfactorytwinklies(Actor* arg0)
{
    void* mem;
    s32 mode;
    s32 idx;
    s32 i;
    f32 v;

    mem = actor_getAdditionalMem(arg0, 0);
    mode = (u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10;
    switch (mode) {
    case 1:
        break;
    case 3:
        idx = character_getActiveIndex();
        func_800D2498(0xEF, ((s32*)mem)[idx], 0);
        i = 0;
        do {
            func_800D2498(i + 0xF0, *(s32*)((u8*)mem + idx * 12 + 0x40 + i * 4), 0);
            i++;
        } while (i != 3);
        func_80800D00_chfactorytwinklies(arg0);
        if (func_800CEAD0(0)) {
            *(s32*)((u8*)mem + 0xA4) = func_80800B80_chfactorytwinklies(arg0, (s32)((u8*)mem + 0xA8));
            func_800F7ECC(character_getActiveIndex(), 3, 0);
            func_800F8300(character_getActiveIndex(), 2, NULL);
            func_80101FDC(arg0, 4);
            return;
        }
        if (func_800D9154((f32*)((u8*)arg0 + 0x58), rand_fBounded(1.0f, 1.199996948f))) {
            v = rand_f();
            if (v < 0.1666000038f) {
                i = 0;
            } else if (v < 0.5f) {
                i = 1;
            } else {
                i = 2;
            }
            func_80108B04(arg0, i);
        }
        return;
    case 4:
        if (_susubgame_entrypoint_9()) {
            _susubgame_entrypoint_5(arg0, (s32)((u8*)mem + 0xAC), 5, 1, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, *(s32*)((u8*)mem + 0xA4), *(s32*)((u8*)mem + 0xA8), 0, 0xA3);
            func_80101FDC(arg0, 5);
        }
        return;
    case 7:
        if (collectable_isCollected(0x3B, 1)) {
            func_800F8300(character_getActiveIndex(), 2, NULL);
            *(s32*)((u8*)mem + 0xA4) = 0xCEB;
            *(s32*)((u8*)mem + 0xA8) = 0x46;
            func_80101FDC(arg0, 4);
        }
        return;
    }
}
#endif

s32 func_808009EC_chfactorytwinklies(Actor*, s32, s32);
void func_80800A84_chfactorytwinklies(Actor*, s32);
s32 _susubgame_entrypoint_3(Actor*, void*, s32, u32);
s32 _susubgame_entrypoint_10(Actor*, s32, s32, s32);
void _chintrotext_entrypoint_2(s32);
s32 character_getActiveIndex(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/twinklies/func_8080040C_chfactorytwinklies.s")
#else
// NONMATCHING: arg0 kept on stack not in s0 (frame 40 vs 48), arg2 masking via lhu, jump table label
s32 func_8080040C_chfactorytwinklies(Actor* arg0, s32 arg1, s32 arg2)
{
    void* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x2E:
        func_80800748_chfactorytwinklies(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0x30:
        return func_808009EC_chfactorytwinklies(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
    case 0x3D:
        func_80800A84_chfactorytwinklies(arg0, arg2);
        return 1;
    case 0xB:
        if (arg2 == 0x15) {
            func_800F82D4(character_getActiveIndex(), 0);
            func_80101FDC(arg0, 7);
            _susubgame_entrypoint_4(arg0, (u8*)mem + 0xAC);
            return 4;
        }
        return 3;
    case 0x49:
        if (_susubgame_entrypoint_10(arg0, 1, 0x320, 0x1C8) != 0) {
            _susubgame_entrypoint_6(arg0, (u8*)mem + 0xAC, 0, 0x20, 0);
            _chintrotext_entrypoint_2(1);
            return 1;
        }
        _chmrtannoy_entrypoint_0();
        _susubgame_entrypoint_5(arg0, (u8*)mem + 0xAC, 5, 1, 0);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEC, 7, arg0->position, 0xA3);
        func_800F82D4(character_getActiveIndex(), 2);
        return 1;
    case 0x57:
        return _susubgame_entrypoint_3(arg0, (u8*)mem + 0xAC, (u16)arg2, ((u32)arg2 & 0xFFFF0000) >> 16);
    case 0x32:
        _chmrtannoy_entrypoint_0();
        _subaddiedialog_entrypoint_11(arg0->unk0, func_800D395C() ? 0x1385 : 0x1344, 0x46, arg0->position, 0xA3);
        func_800F82D4(character_getActiveIndex(), 2);
        return 1;
    case 0x2F: case 0x31:
    case 0x33: case 0x34: case 0x35: case 0x36: case 0x37: case 0x38: case 0x39: case 0x3A:
    case 0x3B: case 0x3C:
    case 0x3E: case 0x3F: case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45:
    case 0x46: case 0x47:
    case 0x48: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: case 0x50:
    case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56:
    default:
        return 0;
    }
}
#endif

void func_8080064C_chfactorytwinklies(Actor* arg0)
{
    void* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_800A16BC(0);
    if (func_800CEAA8(0)) {
        func_800CE88C(0, 0);
    }
    if (_susubgame_entrypoint_2(arg0, (u8*)mem + 0xAC)) {
        _susubgame_entrypoint_4(arg0, (u8*)mem + 0xAC);
    }
    func_800FDC28(0);
}

void func_808006C0_chfactorytwinklies(Actor* arg0)
{
    f32 v;

    _subaddiemulti_entrypoint_2();
    func_80101FDC(arg0, 3);
    v = 60.0f;
    func_800CE8D8(0, v, v);
    func_800CE88C(0, 1);
    arg0->unk58 = 0.01f;
    if (flag_getValue(0x6A7)) {
        _subaddiemulti_entrypoint_4(0x17);
    }
    func_800FDC28(0xC);
}

void func_80800748_chfactorytwinklies(Actor* arg0, s32 arg1, s32 arg2)
{
    void* mem;
    Actor* a;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x1344:
    case 0x1385:
        if (arg2 > 0) {
            _susubgame_entrypoint_6(arg0, (u8*)mem + 0xAC, 6, 0x20, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1345, 0x44, 0, 0xA3);
            func_80108B04(arg0, 0);
        } else {
            _susubgame_entrypoint_5(arg0, (u8*)mem + 0xAC, 5, 1, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEC, 7, 0, 0xA3);
        }
        _gcfrontend_entrypoint_9(0x6D);
        break;
    case 0x1345:
        _susubgame_entrypoint_5(arg0, (u8*)mem + 0xAC, 5, 1, 0);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEC, 7, 0, 0xA3);
        break;
    case 0xCEB:
        func_800F82D4(character_getActiveIndex(), 0);
        func_80101FDC(arg0, 6);
        if (func_800D395C()) {
            if (arg2 > 0) {
                _gcfrontend_entrypoint_11();
            } else {
                _gcfrontend_entrypoint_10();
            }
        } else if (arg2 > 0) {
            _gcgoto_entrypoint_1(0x10A, 1);
        } else {
            a = _subaddiefind_entrypoint_2(0x21A, 0);
            if (a != NULL) {
                _subaddiefade_entrypoint_3(a);
                actor_disableCollision(a);
            }
            _susubgame_entrypoint_4(arg0, (u8*)mem + 0xAC);
        }
        break;
    case 0xCEC:
        _susubgame_entrypoint_4(arg0, (u8*)mem + 0xAC);
        func_808006C0_chfactorytwinklies(arg0);
        break;
    case 0x1346:
        _susubgame_entrypoint_6(arg0, (u8*)mem + 0xAC, 0x15, 0x10, 0);
        collectable_spawnItem(0x3B, 1, NULL, 1, NULL);
        break;
    case 0x1347:
    case 0x1374:
    case 0x1375:
    case 0x1376:
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEB, 0x46, 0, 0xA3);
        break;
    }
}

s32 func_808009EC_chfactorytwinklies(Actor* arg0, s32 arg1, s32 arg2)
{
    void* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x1347:
        return ((s32*)mem)[character_getActiveIndex()];
    case 0x1345:
        return 0x28;
    case 0x1375:
    case 0x1385:
        return func_800D211C(0x83);
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/twinklies/func_80800A84_chfactorytwinklies.s")
#else
// NONMATCHING: frame 56 vs 64, mem/actor spill slots, store order of unk3C vs actorData[5]
void func_80800A84_chfactorytwinklies(Actor* arg0, s32 arg1)
{
    f32 sp2C[3];
    Actor* actor;
    void* mem;

    switch (arg1) {
    case 0:
    case 1:
    case 2:
        mem = actor_getAdditionalMem(arg0, 0);
        if (_susubgame_entrypoint_2(arg0, (u8*)mem + 0xAC)) {
            ml_vec3f_copy(sp2C, arg0->position);
        } else {
            func_800CD08C(arg0->unk70_25 - 1, sp2C);
        }
        sp2C[1] = 0.0f;
        actor = func_80108528(arg1 + 0x443, sp2C, rand_iBounded(0, 0x167), &arg0);
        actor->actorData[5] = arg1;
        actor->unk3C = arg0->unk0;
        ((u8*)actor->unk0)[0x2A] = (((u8*)actor->unk0)[0x2A] & 0xDF) | ((_susubgame_entrypoint_2(arg0, (u8*)mem + 0xAC) << 5) & 0x20);
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/twinklies/func_80800B80_chfactorytwinklies.s")
#else
// NONMATCHING: frame 0x38 vs 0x40 and every spill slot shifted; c1/c2 land in 0x24(sp) here vs 0x30/0x28;
// `count >= 0x28` is xori+sltu in the original and xori alone here; `c1 || c2` is evaluated in the other
// order (bnez v1 then beqz a1, same result); the 0x16/0x17 value is built in a0 not a1+move
s32 func_80800B80_chfactorytwinklies(Actor* arg0, s32* arg1)
{
    void* mem;
    s32 idx;
    s32 count;
    s32 spawned;
    s32 r395c;
    s32 f2054;
    s32 c1;
    s32 c2;
    s32 a;

    mem = actor_getAdditionalMem(arg0, 0);
    idx = character_getActiveIndex();
    count = ((s32*)mem)[idx];
    spawned = collectable_isSpawned(0x3B, 1);
    r395c = func_800D395C();
    f2054 = func_800D2054(0, 0x83, count);
    c1 = (f2054 == 1) && (spawned || r395c);
    c2 = (count >= 0x28) && (spawned == 0) && (r395c == 0);
    func_800FDC28(0);
    if (c1 || c2) {
        a = 0x16;
    } else {
        a = 0x17;
    }
    func_800FC6B0(a);
    *arg1 = 6;
    if (c2) {
        return 0x1346;
    }
    if (c1) {
        return 0x1347;
    }
    if (func_800D395C()) {
        *arg1 = 0x46;
        return 0xCEB;
    }
    if (!spawned) {
        return 0x1374;
    }
    if (f2054) {
        return 0x1375;
    }
    return 0x1376;
}
#endif
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/twinklies/func_80800D00_chfactorytwinklies.s")
#else
// NONMATCHING: 0.6f in .rodata not R_80802184_chfactorytwinklies; field load order
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} TwinklieEntry;

void func_80800D00_chfactorytwinklies(Actor* arg0)
{
    void* mem;
    TwinklieEntry* e;
    s32 i;
    s32 sum;

    mem = actor_getAdditionalMem(arg0, 0);
    i = 0;
    if (_gcstatusDll_entrypoint_11() > 0) {
        do {
            e = &((TwinklieEntry*)((u8*)mem + 0x40))[i];
            sum = e->unk0 + e->unk4 + e->unk8;
            func_800F849C(i, ml_map_f(sum, 0.0f, 10.0f, 1.0f, 0.6f));
            i++;
        } while (i < _gcstatusDll_entrypoint_11());
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/twinklies/func_80800DE0_chfactorytwinklies.s")
#else
// NONMATCHING: the i*12 address uses t8 for the final shift where the original reuses t7
void func_80800DE0_chfactorytwinklies(Actor* arg0)
{
    void* mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    func_800A16BC(1);
    i = 0;
    if (_gcstatusDll_entrypoint_11() > 0) {
        do {
            ((s32*)mem)[i] = 0;
            ((s32*)mem)[i * 3 + 16] = 0;
            ((s32*)mem)[i * 3 + 17] = 0;
            ((s32*)mem)[i * 3 + 18] = 0;
            func_800946C4(character_getPlayerState(i), 1);
            func_800D2748(i + 0xC3, i + 0x5B);
            i++;
        } while (i < _gcstatusDll_entrypoint_11());
    }
    _subaddiemulti_entrypoint_3(0xA);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/twinklies/func_80800E9C_chfactorytwinklies.s")
#else
// NONMATCHING: lhu into v0 not v1, sum/store scheduling around the third call, .rodata vs R_ float labels
void func_80800E9C_chfactorytwinklies(Actor* arg0)
{
    s32 mode;
    s32 total;
    s32 n443;
    s32 n444;
    s32 n445;
    f32 v;
    s32 k;

    mode = (u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10;
    switch (mode) {
    case 1:
        if (func_800C954C()) {
            return;
        }
        if (flag_getValue(0x6AD)) {
            return;
        }
        _chmrtannoy_entrypoint_0();
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEC, 7, NULL, 0xA3);
        func_80101FDC(arg0, 2);
        return;
    case 3:
        func_808013BC_chfactorytwinklies(arg0, 0);
        func_80800D00_chfactorytwinklies(arg0);
        if (func_800CEAD0(0)) {
            func_808011B0_chfactorytwinklies(arg0);
            return;
        }
        n444 = (s32)_subaddiefind_entrypoint_9(0x444);
        n443 = (s32)_subaddiefind_entrypoint_9(0x443);
        n445 = (s32)_subaddiefind_entrypoint_9(0x445);
        total = n445 + n443 + n444;
        if (total >= 4) {
            return;
        }
        v = rand_fBounded(1.0f, 1.199996948f);
        if (func_800D9154((f32*)((u8*)arg0 + 0x58), v / (f32)_gcstatusDll_entrypoint_11())) {
            v = rand_f();
            if (v < 0.25f) {
                k = 0;
            } else if (v < 0.6f) {
                k = 1;
            } else {
                k = 2;
            }
            func_80108B04(arg0, k);
        }
        return;
    case 5:
    case 6:
        func_808013BC_chfactorytwinklies(arg0, 1);
        return;
    }
}
#endif

s32 func_8080105C_chfactorytwinklies(Actor* arg0, s32 arg1, s32 arg2)
{
    s16* p;

    p = (s16*)&arg2;
    switch (arg1) {
    case 0x2E:
        func_80801108_chfactorytwinklies(arg0, p[0], p[1]);
        break;
    case 0x30:
        return func_80801174_chfactorytwinklies(arg0, p[0], p[1]);
    case 0x3D:
        func_80800A84_chfactorytwinklies(arg0, arg2);
        break;
    case 0x95:
        _subaddiemulti_entrypoint_1(0, 0);
        _subaddiemulti_entrypoint_4(0);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80801108_chfactorytwinklies(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0xCEC:
        func_808006C0_chfactorytwinklies(arg0);
        break;
    case 0x1348:
    case 0x1349:
        _subaddiemulti_entrypoint_2();
        func_80101FDC(arg0, 6);
        _gcfrontend_entrypoint_10();
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/twinklies/func_80801174_chfactorytwinklies.s")
#else
// NONMATCHING: zero-return block placed differently (beq+b vs bne)
s32 func_80801174_chfactorytwinklies(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 != 0x1348) {
        return 0;
    }
    return *(s32*)((u8*)actor_getAdditionalMem(arg0, 0) + 0xA0) + 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/twinklies/func_808011B0_chfactorytwinklies.s")
#else
// NONMATCHING: register allocation (s1/s2, s3/s1), sortKeys spill at sp+0x60 vs sp+0x5C, swap store order
void func_808011B0_chfactorytwinklies(Actor* arg0)
{
    s32 sortKeys[8];
    void* mem;
    s32 maxVal;
    s32 i;
    s32 n;
    s32 tmp;
    s32 msg;

    mem = actor_getAdditionalMem(arg0, 0);
    maxVal = -1;
    i = 0;
    if (_gcstatusDll_entrypoint_11() > 0) {
        do {
            tmp = ((s32*)mem)[i];
            sortKeys[i] = tmp;
            if (maxVal < tmp) {
                maxVal = tmp;
            }
            func_800AA20C(i, tmp);
            i++;
        } while (i < _gcstatusDll_entrypoint_11());
    }
    i = 0;
    if (_gcstatusDll_entrypoint_11() > 0) {
        do {
            if (maxVal == sortKeys[i]) {
                ((s32*)mem)[i + 8] = 1;
            }
            i++;
        } while (i < _gcstatusDll_entrypoint_11());
    }
    for (i = 1; i < _gcstatusDll_entrypoint_11(); i++) {
        n = i;
        if (n > 0) {
            if (sortKeys[n - 1] < sortKeys[n]) {
                do {
                    tmp = sortKeys[n - 1];
                    sortKeys[n - 1] = sortKeys[n];
                    sortKeys[n] = tmp;
                    n--;
                } while (n >= 1 && sortKeys[n - 1] < sortKeys[n]);
            }
        }
    }
    func_800FC6B0(0x16);
    msg = 0x1349;
    tmp = sortKeys[0];
    if (tmp != sortKeys[1]) {
        msg = 0x1348;
        i = 0;
        while (((s32*)mem)[i] != tmp) {
            i++;
        }
        ((s32*)mem)[40] = i;
    }
    _subaddiemulti_entrypoint_1(0, 0);
    func_80101FDC(arg0, 5);
    _subaddiedialog_entrypoint_11(arg0->unk0, msg, 6, 0, 0xA3);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/twinklies/func_808013BC_chfactorytwinklies.s")
#else
// NONMATCHING: loop pointer setup folded away (move s1,s0 vs sll/addu), t6 vs t7
void func_808013BC_chfactorytwinklies(Actor* arg0, s32 arg1)
{
    void* mem;
    s32* p;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    i = 0;
    if (_gcstatusDll_entrypoint_11() > 0) {
        p = (s32*)((u8*)mem + i * 4);
        do {
            func_800D24E8(i + 0xC3, *p, 0);
            if (arg1 && p[8]) {
                func_800D28A0(i + 0xC3);
            }
            i++;
            p++;
        } while (i < _gcstatusDll_entrypoint_11());
    }
}
#endif

void func_8080145C_chfactorytwinklies(Actor* arg0)
{
    s32 v;

    v = (u32)(*(u16*)((u8*)arg0 + 0x76)) >> 7;
    v -= 0x32;
    *(s32*)((u8*)arg0 + 0x2C) = v;
    switch (v) {
    case 0:
        *(s32*)((u8*)arg0 + 0x28) = 0x20000000;
        break;
    case 1:
        *(s32*)((u8*)arg0 + 0x28) = 0x10000000;
        break;
    case 2:
        *(s32*)((u8*)arg0 + 0x28) = 0x08000000;
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/twinklies/func_808014B0_chfactorytwinklies.s")
#else
// NONMATCHING: register allocation and i*12 address instruction selection
void func_808014B0_chfactorytwinklies(Actor* arg0)
{
    void* mem;
    f32 sp44[3];
    s32 i;
    u32 amt;
    s32* base;
    s32* p;

    mem = actor_getAdditionalMem(func_80106790(arg0->unk3C), 0);
    if (!func_800CEAA8(0)) {
        return;
    }
    if (func_800CEAD0(0)) {
        return;
    }
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        if (character_isStable(i) && (*(s32*)((u8*)arg0 + 0x28) & func_800F55FC(i))) {
            base = (s32*)mem + 0x10 + i * 3;
            p = base + *(s32*)((u8*)arg0 + 0x2C);
            if (*p > 0) {
                amt = (u32)(3 - *(s32*)((u8*)arg0 + 0x2C)) * *p;
                ((s32*)mem)[i] += amt;
                *p = 0;
                func_800F5A2C(i, 5, sp44);
                _chscorepoints_entrypoint_2(amt, i, sp44, 1);
                func_80108B04(arg0, i);
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/twinklies/func_80801608_chfactorytwinklies.s")
#else
// NONMATCHING: registers/stack slots (a in s0 vs spilled, sp36 vs sp44) and tail block order
s32 func_80801608_chfactorytwinklies(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp24[3];
    void* mem;
    Actor* a;

    switch (arg1) {
    case 0x3D:
        func_800F5A2C(arg2, 5, sp24);
        a = func_80108528(*(s32*)((u8*)arg0 + 0x2C) + 0x443, sp24, rand_iBounded(0, 0x167), &arg0);
        mem = actor_getAdditionalMem(a, 0);
        ml_vec3f_copy((f32*)((u8*)mem + 0x1C), arg0->position);
        ml_vec3f_copy((f32*)((u8*)mem + 0x10), sp24);
        func_80101FDC(a, 5);
        func_80102FDC(a, 0.2f);
        return 1;
    case 0x95:
        if (map_getCurrent() == 0x17D) {
            a = _subaddiefind_entrypoint_2(0x44D, 0);
        } else {
            a = _subaddiefind_entrypoint_2(0x442, 0);
        }
        arg0->unk3C = a->unk0;
        return 1;
    }
    return 0;
}
#endif

extern u32 D_808023C8_chfactorytwinklies[];
extern u32 D_808023EC_chfactorytwinklies[];
extern u32 D_80802400_chfactorytwinklies[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/twinklies/func_8080171C_chfactorytwinklies.s")
#else
// NONMATCHING: frame 48 vs 40, register numbering, float literals in .rodata not R_ labels
void func_8080171C_chfactorytwinklies(Actor* arg0)
{
    void* mem;
    u32* p;

    mem = actor_getAdditionalMem(arg0, 0);
    func_8010A3E8(arg0, 0.3f);
    if ((u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10 == 1) {
        *(f32*)((u8*)arg0 + 8) -= 250.0f;
        *(f32*)((u8*)arg0 + 0x28) = 0.6f;
        *(f32*)((u8*)arg0 + 0x30) = func_80801ED0_chfactorytwinklies(arg0);
        *(f32*)((u8*)arg0 + 0x58) = func_80801FAC_chfactorytwinklies(arg0);
        _subaddieDll_entrypoint_1(arg0);
        _subaddierouteDll_entrypoint_3(arg0, mem, arg0->position);
        _subaddierouteDll_entrypoint_1(arg0);
        *(s32*)((u8*)mem + 0xC) = 0;
        *(s32*)((u8*)arg0 + 0x50) = func_800C8A98();
        func_800C8E54(*(s32*)((u8*)arg0 + 0x50), 500.0f, 800.0f);
        func_800C8E84(*(s32*)((u8*)arg0 + 0x50), &D_808023C8_chfactorytwinklies[*(s32*)((u8*)arg0 + 0x2C) * 3]);
        if (!arg0->unk0->unk28_13) {
            *(u8*)((u8*)arg0 + 0x64) &= ~1;
            *(f32*)((u8*)arg0 + 0x58) = 5.5f;
        }
        func_8010D930(4, *(s32*)((u8*)arg0 + 0x70) & 1, arg0->position, (s32*)D_808023EC_chfactorytwinklies);
    } else {
        func_8010D930(4, *(s32*)((u8*)arg0 + 0x70) & 1, arg0->position, (s32*)D_80802400_chfactorytwinklies);
        actor_disableCollision(arg0);
        *(u8*)((u8*)arg0 + 0x64) &= ~1;
        *(f32*)((u8*)arg0 + 0x58) = 1.2f;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/twinklies/func_808018A0_chfactorytwinklies.s")
#else
// NONMATCHING: spill slots sp44/timerDone 4 bytes off, operand order of commutative float adds/muls, jump table and float constants in .rodata not own labels
extern f32 func_800F15F8(f32, f32, f32);
extern f32 func_80801F5C_chfactorytwinklies(Actor*);
extern s32 func_80802020_chfactorytwinklies(Actor*);
extern s32 func_8080207C_chfactorytwinklies(Actor*);
extern f32 func_800F3780(f32, s32*, s32);
extern f32 func_80101F24(Actor*);
extern s32 func_80101E14(Actor*, f32);
extern void func_8010C3A8(Actor*, u32, f32);
extern void func_80102BF8(Actor*, f32, f32, f32);
extern f32 _subaddiejoy_entrypoint_9(Actor*, f32*, s32);
extern s32 _subaddierouteDll_entrypoint_4(Actor*);
extern void _subaddierouteDll_entrypoint_5(Actor*, void*, s32, f32, f32, f32);
extern void _subaddierouteDll_entrypoint_6(Actor*, void*, s32, s32, f32, s32, s32);
extern void _subaddierouteDll_entrypoint_7(Actor*, void*, f32, f32, f32, s32);
extern void func_800EFE50(f32*, f32*, f32*, f32);
extern f32 func_80013970(f32);
extern void func_800C8CB8(s32, f32*);
extern f32 time_getDelta(void);
extern void func_80101FDC(Actor*, u32);
extern void _subaddiefade_entrypoint_3(Actor*);
extern s32 actor_disableCollision(Actor*);
extern void actor_mark_delete(Actor*);
extern void func_80103DFC(Actor*, f32*);
extern s32 D_808021C0_chfactorytwinklies[];
extern s32 D_80802414_chfactorytwinklies[];
extern s32 D_80802428_chfactorytwinklies[];

#define TW_F(o) (*(f32*)((u8*)arg0 + (o)))
#define TW_I(o) (*(s32*)((u8*)arg0 + (o)))

void func_808018A0_chfactorytwinklies(Actor* arg0)
{
    u8* mem;
    f32 dt;
    f32 sp54;
    f32 sp50;
    s32 timerDone;
    f32 sp44;
    f32 d2;
    f32 sp38[3];

    mem = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    if (arg0->unk70_10 != 4 && func_800CEAD0(0) != 0 && !arg0->unk0->unk28_13) {
        if (TW_I(0x50) != 0) {
            TW_I(0x50) = _chlightfader_entrypoint_1(TW_I(0x50), 0.65f, 2);
        }
        actor_disableCollision(arg0);
        func_80101FDC(arg0, 4);
        _subaddiefade_entrypoint_3(arg0);
    }
    switch (arg0->unk70_10) {
    case 1:
        if (func_80802020_chfactorytwinklies(arg0) != 0) {
            func_80101FDC(arg0, 2);
        }
        break;
    case 2:
        sp54 = func_800F3780(func_80101F24(arg0), D_808021C0_chfactorytwinklies, 5);
        if (func_80101E14(arg0, 0.25f) != 0) {
            func_8010D930(2, arg0->unk70_0, arg0->position, D_80802414_chfactorytwinklies);
        }
        if (arg0->unk64_29) {
            sp50 = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
            TW_F(0x24) = func_80801F5C_chfactorytwinklies(arg0) * 1.4f;
            func_80102BF8(arg0, 0.2f, 8.0f, 600.0f);
            func_8010C3A8(arg0, 0x201025, sp50 * sp54);
        } else {
            if (_subaddierouteDll_entrypoint_4(arg0) != 0) {
                _subaddierouteDll_entrypoint_7(arg0, mem, TW_F(0x48), TW_F(0x54), 400.0f, 0x4802);
                *(u32*)(mem + 0xC) = *(u16*)(mem + 6);
            }
            _subaddierouteDll_entrypoint_6(arg0, mem, *(s32*)(mem + 0xC), 0x3F, 0.4f, 0x14, 0x28);
            _subaddierouteDll_entrypoint_5(arg0, mem, *(s32*)(mem + 0xC), 0.2f, 4.0f, 200.0f);
            TW_F(0x24) = func_800F15F8(TW_F(0x24), TW_F(0x30), dt * 800.0f);
            if (!arg0->unk0->unk28_13) {
                func_8010C3A8(arg0, 0x1325, sp54);
            }
        }
        if (timer_reachedZero(&arg0->unk58) != 0) {
            if (TW_I(0x50) != 0) {
                TW_I(0x50) = _chlightfader_entrypoint_1(TW_I(0x50), 1.0f, 2);
            }
            func_80101FDC(arg0, 3);
            arg0->unk64_24 = 0;
            TW_F(0x28) = 0.6f;
        }
        break;
    case 3:
        if (!arg0->unk64_19) {
            if (0.3f < ml_map_f(TW_F(0x28), 0.0f, 0.6f, 1.0f, 0.0f)) {
                arg0->unk74_20 = 0;
                func_8010D930(5, arg0->unk70_0, arg0->position, D_80802428_chfactorytwinklies);
                arg0->unk64_19 = 1;
            }
        }
        if (func_8080207C_chfactorytwinklies(arg0) != 0) {
            actor_mark_delete(arg0);
        }
        break;
    case 4:
        break;
    case 5:
        timerDone = timer_reachedZero(&arg0->unk58);
        sp44 = func_800F12D4(arg0->unk58, 0.0f, 1.2f, 1.0f, 0.0f);
        TW_F(0x44) = TW_F(0x44) + time_getDelta() * 100.0f;
        TW_F(0x48) = TW_F(0x48) + time_getDelta() * 60.0f;
        d2 = time_getDelta();
        TW_F(0x38) = func_800F15F8(TW_F(0x38), 1.0f, d2 + d2);
        func_800EFE50(arg0->position, (f32*)(mem + 0x10), (f32*)(mem + 0x1C), sp44);
        arg0->position[1] = arg0->position[1] + 80.0f * func_80013970(sp44 * 180.0f);
        if (timerDone != 0) {
            actor_mark_delete(arg0);
        }
        break;
    }
    if (TW_I(0x50) != 0) {
        func_80103DFC(arg0, sp38);
        sp38[1] = sp38[1] + 100.0f;
        func_800C8CB8(TW_I(0x50), sp38);
    }
}
#undef TW_F
#undef TW_I
#endif

void func_80801D58_chfactorytwinklies(Actor* arg0)
{
    s32 h;

    h = *(s32*)((u8*)arg0 + 0x50);
    if (h != 0) {
        *(s32*)((u8*)arg0 + 0x50) = _chlightfader_entrypoint_1(h, 1.0f, 2);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/twinklies/func_80801D94_chfactorytwinklies.s")
#else
// NONMATCHING: arg2 not spilled to 32(sp); ra saved after the bne; t6 vs t7
s32 func_80801D94_chfactorytwinklies(Actor* arg0, s32 arg1, Actor* arg2)
{
    if (arg1 == 0x3E) {
        func_80801DD8_chfactorytwinklies(arg0, (u32)(*(u16*)((u8*)arg2 + 0x1A)) >> 5);
        return 1;
    }
    return 0;
}
#endif

extern s32 D_8080243C_chfactorytwinklies[];
extern s16 D_80802478_chfactorytwinklies[];
extern s32 D_80802468_chfactorytwinklies[];
s32 func_800B53A4(s32);
void func_80103DFC(Actor*, f32*);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void func_800BA3FC(s32, s32);
void func_800BA22C(s32, s32);
void actor_mark_delete(Actor*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/twinklies/func_80801DD8_chfactorytwinklies.s")
#else
// NONMATCHING: every spill slot 4 bytes off (sp+0x28 array at sp+0x2C, handle and mem shifted too), same frame size
void func_80801DD8_chfactorytwinklies(Actor* arg0, s32 arg1)
{
    s32* mem;
    s32 handle;
    f32 sp28[3];

    mem = actor_getAdditionalMem(func_80106790(arg0->unk3C), 0);
    handle = func_800B53A4(0xC);
    func_80103DFC(arg0, sp28);
    func_800BABB8(handle, sp28, sp28, 1.0f, D_8080243C_chfactorytwinklies);
    func_800BA3FC(handle, D_80802478_chfactorytwinklies[arg0->actorData[5]]);
    func_800BA22C(handle, 0xC);
    ((s32*)((u8*)mem + arg1 * 12 + arg0->actorData[5] * 4))[0x10]++;
    func_8010D930(1, arg0->unk70_0, arg0->position, D_80802468_chfactorytwinklies);
    actor_mark_delete(arg0);
}
#endif

f32 func_80801ED0_chfactorytwinklies(Actor* arg0)
{
    switch (*(s32*)((u8*)arg0 + 0x2C)) {
    case 0:
        return rand_fBounded(800.0f, 900.0f);
    case 1:
        return rand_fBounded(600.0f, 700.0f);
    }
    return rand_fBounded(400.0f, 500.0f);
}

f32 func_80801F5C_chfactorytwinklies(Actor* arg0)
{
    switch (*(s32*)((u8*)arg0 + 0x2C)) {
    case 0:
        return 900.0f;
    case 1:
        return 700.0f;
    }
    return 500.0f;
}

f32 func_80801FAC_chfactorytwinklies(Actor* arg0)
{
    switch (*(s32*)((u8*)arg0 + 0x2C)) {
    case 0:
        return rand_fBounded(4.0f, 4.0f);
    case 1:
        return rand_fBounded(4.0f, 4.0f);
    }
    return rand_fBounded(4.0f, 4.0f);
}

s32 func_80802020_chfactorytwinklies(Actor* arg0)
{
    s32 ret;

    ret = timer_reachedZero((f32*)&arg0->actorData[4]);
    arg0->position[1] = func_800F12D4(*(f32*)&arg0->actorData[4], 0.0f, 0.6f, 0.0f, -250.0f);
    return ret;
}

s32 func_8080207C_chfactorytwinklies(Actor* arg0)
{
    s32 ret;

    ret = timer_reachedZero((f32*)&arg0->actorData[4]);
    arg0->position[1] = func_800F12D4(*(f32*)&arg0->actorData[4], 0.0f, 0.6f, -250.0f, 0.0f);
    return ret;
}
