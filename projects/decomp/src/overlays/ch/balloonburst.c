#include "common.h"
#include "core2/1ED8C80.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1EE7080.h"
#include "core2/1EB3750.h"
#include "core2/1EDB4D0.h"
#include "su/subgame.h"
#include "core2/1EA78C0.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk8080110C;

void _capod_entrypoint_19(f32*);
void func_808003C4_chballoonburst(Actor*, s32, s32);
void _sumultiscore_entrypoint_12(void*, s32, s32);
void _sumultiscore_entrypoint_3(void*);
void _sumultiscore_entrypoint_4(void*, s32, s32, s32);
void _subaddiemulti_entrypoint_3(s32);
void _susubgame_entrypoint_11(s32);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
extern s32 D_80801D28_chballoonburst;
extern s32 D_80801D5C_chballoonburst;
extern s32 D_80801D98_chballoonburst;
extern s32 D_80801DBC_chballoonburst;
extern s32 D_80801DF0_chballoonburst;
extern s32 D_80801DFC_chballoonburst;
extern s32 D_80801D18_chballoonburst;
void func_8010A800(Actor*, s32);
s16 func_800D211C(s32);
s32 func_800D2054(s32, s32, s32);
void func_800BF544(s32, s32, s32);
void _chintrotext_entrypoint_2(s32);
s32 _susubgame_entrypoint_10(Actor*, s32, s32, s32);
s32 _subaddiemulti_entrypoint_2();
void _subaddiemulti_entrypoint_1(s32, s32);
s32 func_8080066C_chballoonburst(Actor*, s32, s32);
void func_80800704_chballoonburst(Actor*, s32, s32);
void func_80800790_chballoonburst(Actor*);
void func_80800970_chballoonburst(Actor*, s32);
s32 func_80800A7C_chballoonburst(Actor*, s32*);
void func_80800BE8_chballoonburst(Actor*, s32);
s32 func_8080110C_chballoonburst(Actor*, s32, Unk8080110C);
void func_808011A8_chballoonburst(Actor*, s32, s32);
s32 func_80801254_chballoonburst(Actor*, s32, s32);
void func_80801290_chballoonburst(Actor*);
void func_8080154C_chballoonburst(Actor*);
void func_80801948_chballoonburst(Actor*);
void func_80801A10_chballoonburst(Actor*);
void func_80801A50_chballoonburst(Actor*, s32, s32);
void func_80801ABC_chballoonburst(Actor*);
void func_80801AFC_chballoonburst(Actor*);
void func_80801338_chballoonburst(Actor*);
void _sumultiscore_entrypoint_6(void*);
s32 _subaddiefind_entrypoint_9(s32);
s32 _susubgame_entrypoint_9(void);
f32 time_getDelta(void);
f32 ml_normalizeAngle_f(f32);
void func_80102FDC(Actor*, f32);
s32 _subaddiefade_entrypoint_0(Actor*);
f32 ml_map_f(f32, f32, f32, f32, f32);
s32 timer_reachedZero_dupe(f32*);
void func_80801B6C_chballoonburst(Actor*);
s32 _sumultiscore_entrypoint_8(void*, s32, s32);
void _sumultiscore_entrypoint_11(void*, s32, s32, f32);
void func_800AA20C(s32, s32);
void _plcamera_entrypoint_8(s32);
void _gcfrontend_entrypoint_9(s32);
void _gcfrontend_entrypoint_10();
void _gcfrontend_entrypoint_11();
u32 _gcgoto_entrypoint_1(u32, u32);
void func_800F4CC0(s32);
void _susubgame_entrypoint_4(Actor*, void*);
s32 func_800D395C();
void _glcutDll_entrypoint_6(u32, u32);
void ml_vec3f_copy(f32*, f32*);
void ml_vec3f_assign_value(f32*, f32, f32, f32);
Actor* func_80108528(s32, f32*, s32, Actor**);
f32 rand_f(void);
void func_80102424(Actor*, s32);
void func_801032B0(Actor*, s32, s32);
s32 _subaddiemulti_entrypoint_5(Actor*);
void _sumultiscore_entrypoint_7(void*, s32, s32, s32);
void _chscorepoints_entrypoint_2(s32, s32, f32*, s32);

extern ActorData D_80801C40_chballoonburst;
ActorData* chballoonburst_entrypoint_0()
{
    return &D_80801C40_chballoonburst;
}
extern ActorData D_80801C88_chballoonburst;
ActorData* chballoonburst_entrypoint_1()
{
    return &D_80801C88_chballoonburst;
}
extern ActorData D_80801CD0_chballoonburst;
ActorData* chballoonburst_entrypoint_2()
{
    return &D_80801CD0_chballoonburst;
}
void func_80800024_chballoonburst(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    flag_setValueFalse(0);
    flag_setValueFalse(3);
    flag_setValueFalse(2);
    flag_setValueFalse(1);
    *(u16*)((u8*)arg0 + 0x6E) &= 0xFE00;
    *(s32*)(mem + 0xC) = 0;
    _susubgame_entrypoint_0(arg0, mem + 0x18, 0);
    _susubgame_entrypoint_11(0);
}

void func_80800098_chballoonburst(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    switch (arg0->unk70_10) {
    case 1:
    case 2:
    case 5:
    case 6:
        break;
    case 3:
        func_800D24E8(0xC1, *(s32*)(mem + 4), 0);
        if (func_800D9154(&arg0->unk58, rand_fBounded(0.5f, 1.0f))) {
            func_80108B04(arg0, -1);
        }
        if (func_800CEAD0(arg0->unk6C_0)) {
            *(s32*)(mem + 0x10) = func_80800A7C_chballoonburst(arg0, (s32*)(mem + 0x14));
            func_800F8300(character_getActiveIndex(), 2, NULL);
            func_800F7C0C(character_getActiveIndex(), 0x5F, 0.0f);
            func_80101FDC(arg0, 4);
        }
        break;
    case 4:
        if (_susubgame_entrypoint_9()) {
            _susubgame_entrypoint_5(arg0, (s32)(mem + 0x18), 5, 1, 0);
            func_80101FDC(arg0, 5);
            _subaddiedialog_entrypoint_11(arg0->unk0, *(s32*)(mem + 0x10), *(s32*)(mem + 0x14), NULL, 0x22);
        }
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/balloonburst/func_808001FC_chballoonburst.s")
#else
// NONMATCHING: addiu t6,a2,-0x2E (jump table index) scheduled one slot later
s32 func_808001FC_chballoonburst(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    switch (arg1) {
    default:
        return 0;
    case 0x2E:
        func_808003C4_chballoonburst(arg0, ((Unk8080110C*)&arg2)->unk0, ((Unk8080110C*)&arg2)->unk2);
        return 1;
    case 0x2F:
        func_80800704_chballoonburst(arg0, ((Unk8080110C*)&arg2)->unk0, ((Unk8080110C*)&arg2)->unk2);
        return 1;
    case 0x30:
        return func_8080066C_chballoonburst(arg0, ((Unk8080110C*)&arg2)->unk0, ((Unk8080110C*)&arg2)->unk2);
    case 0x3D:
        func_80800BE8_chballoonburst(arg0, arg2);
        return 1;
    case 0xE:
        if (arg2 == 4 && arg0->unk3C != NULL) {
            _capod_entrypoint_19(func_80106790(arg0->unk3C)->position);
        }
        return 3;
    case 0x32:
        _subaddiedialog_entrypoint_11(arg0->unk0, func_800D395C() ? 0x1118 : 0x10BE, 0x46, NULL, 0x22);
        func_800F82D4(character_getActiveIndex(), 2);
        return 1;
    case 0x57:
        return _susubgame_entrypoint_3(arg0, (s32)(mem + 0x18), arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);
    case 0x95:
        func_80800790_chballoonburst(arg0);
        return 1;
    }
}
#endif

void func_808003C4_chballoonburst(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem;
    s32 idx;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x10BE:
    case 0x1118:
        if (arg2 > 0) {
            flag_setValueTrue(0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x10BF, 0x44, NULL, 0x22);
            func_80108B04(arg0, 0);
        } else {
            _plcamera_entrypoint_8(character_getActiveIndex());
            _susubgame_entrypoint_5(arg0, (s32)(mem + 0x18), 5, 1, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEC, 7, NULL, 0x22);
        }
        _gcfrontend_entrypoint_9(0x68);
        break;
    case 0x10BF:
        _susubgame_entrypoint_5(arg0, (s32)(mem + 0x18), 5, 1, 0);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEC, 7, NULL, 0x22);
        break;
    case 0x10C0:
    case 0x10F8:
    case 0x10F9:
    case 0x10FA:
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEB, 0x46, NULL, 0x22);
        break;
    case 0xCEB:
        idx = character_getActiveIndex();
        func_800F82D4(idx, 0);
        func_80101FDC(arg0, 6);
        if (func_800D395C()) {
            if (arg2 > 0) {
                _gcfrontend_entrypoint_11();
            } else {
                _gcfrontend_entrypoint_10();
            }
        } else {
            if (arg2 > 0) {
                _gcgoto_entrypoint_1(0xE4, 1);
            } else {
                func_800F4CC0(idx);
                _susubgame_entrypoint_4(arg0, mem + 0x18);
            }
            func_800F7C58(idx, 0x5D, 0);
        }
        break;
    case 0xCEC:
        _susubgame_entrypoint_4(arg0, mem + 0x18);
        func_80800970_chballoonburst(arg0, 0);
        break;
    case 0x10D2:
        _susubgame_entrypoint_4(arg0, mem + 0x18);
        func_800F82D4(character_getActiveIndex(), 0);
        _glcutDll_entrypoint_6(0xE1, 0x22);
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/balloonburst/func_8080066C_chballoonburst.s")
#else
// NONMATCHING: result kept in v0 instead of v1, delay-slot/scheduling differences
s32 func_8080066C_chballoonburst(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 ret;

    switch (arg1) {
    case 0x10BE:
        ret = 0x32;
        if (arg2 == 0) {
            return (u32)*(u16*)((u8*)arg0 + 0x76) >> 7;
        }
        return ret;
    case 0x10C0:
    case 0x10F9:
        return func_800D211C(0x80);
    case 0x1118:
        if (arg2 == 0) {
            return (u32)*(u16*)((u8*)arg0 + 0x76) >> 7;
        }
        ret = func_800D211C(0x80);
        return ret;
    }
    return 0;
}
#endif

void func_80800704_chballoonburst(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg2) {
    case 1:
        func_80108B04(arg0, 1);
        flag_setValueTrue(3);
        break;
    case 2:
        func_80108B04(arg0, 2);
        flag_setValueTrue(2);
        break;
    case 3:
        flag_setValueTrue(1);
        arg0->unk3C = NULL;
        break;
    }
}

void func_80800790_chballoonburst(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    s32 idx = character_getActiveIndex();

    func_800BF744(1, 1);
    func_800BF744(2, 0);
    func_800F4CEC(idx, 0x77);
    if (arg0->unk70_10 == 1) {
        if (_susubgame_entrypoint_10(arg0, 2, 0x320, 0x1AE)) {
            _chintrotext_entrypoint_2(1);
            _susubgame_entrypoint_6(arg0, mem + 0x18, 0, 0x20, 0);
        } else {
            _susubgame_entrypoint_5(arg0, mem + 0x18, 5, 1, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEC, 5, NULL, 0x22);
            func_800F82D4(idx, 2);
        }
        func_800F7C58(idx, 0x5D, 1);
        func_80101FDC(arg0, 2);
    } else {
        func_800F8300(idx, 2, NULL);
        _susubgame_entrypoint_5(arg0, mem + 0x18, 5, 1, 0);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEB, 0x46, NULL, 0x22);
    }
}

void func_808008F0_chballoonburst(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    if (func_800CEAA8(arg0->unk6C_0)) {
        func_800CE88C(arg0->unk6C_0, 0);
    }
    if (_susubgame_entrypoint_2(arg0, mem + 0x18)) {
        _susubgame_entrypoint_4(arg0, mem + 0x18);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/balloonburst/func_80800970_chballoonburst.s")
#else
// NONMATCHING: register allocation only (original keeps the shifted value in $v0 and moves it to $a2)
void func_80800970_chballoonburst(Actor* arg0, s32 arg1)
{
    s32 i;
    u32 val;

    _subaddiemulti_entrypoint_2();
    func_80101FDC(arg0, 3);
    func_800D2770(0xC1, 0);
    val = arg0->unk74_7;
    func_800CE8D8(arg0->unk6C_0, val, val);
    func_800CE88C(arg0->unk6C_0, 1);
    flag_setValueFalse(0);
    flag_setValueFalse(3);
    flag_setValueFalse(2);
    flag_setValueFalse(1);
    func_800FDC28(0xC);
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        func_800F7B9C(i, 0x69);
        func_800F7C0C(i, 0x5F, -1.0f);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/balloonburst/func_80800A7C_chballoonburst.s")
#else
// NONMATCHING: frame size, spill slots and instruction order only (same calls, constants and logic)
s32 func_80800A7C_chballoonburst(Actor* arg0, s32* arg1)
{
    s32 sp38;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 b1;
    s32 b2;
    s32 unk28;
    s32 unk18;
    s32 u;
    s32 ret;

    sp38 = *(s32*)((u8*)actor_getAdditionalMem(arg0, 0) + 4);
    sp24 = collectable_isSpawned(0x19, 1);
    sp20 = func_800D395C();
    sp1C = func_800D2054(0, 0x80, sp38);
    b1 = (sp1C == 1);
    if (b1 != 0) {
        b1 = (sp24 != 0);
        if (b1 == 0) {
            b1 = (sp20 != 0);
        }
    }
    b2 = (sp38 >= 0x32);
    if (b2 != 0) {
        b2 = (sp24 == 0);
        if (b2 != 0) {
            b2 = (sp20 == 0);
        }
    }
    unk28 = b2;
    func_800FDC28(0);
    unk18 = b2;
    u = 0x17;
    if ((unk18 != 0) || (b1 != 0)) {
        u = 0x16;
    }
    func_800FC6B0(u);
    *arg1 = 6;
    if (unk28 != 0) {
        ret = 0x10D2;
    } else if (b1 != 0) {
        ret = 0x10C0;
    } else if (func_800D395C() != 0) {
        *arg1 = 0x46;
        ret = 0xCEB;
    } else if (sp24 == 0) {
        ret = 0x10F8;
    } else if (sp1C != 0) {
        ret = 0x10F9;
    } else {
        ret = 0x10FA;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/balloonburst/func_80800BE8_chballoonburst.s")
#else
// NONMATCHING: stack slots (flag/mem/vec), constant regs a0/a1 hoisting and scheduling, R_ rodata label
void func_80800BE8_chballoonburst(Actor* arg0, s32 arg1)
{
    u8* mem;
    s32 flag;
    f32 vec[3];
    Actor* spawned;
    f32 r;
    s32 idx;

    mem = actor_getAdditionalMem(arg0, 0);
    flag = flag_getValue(0);
    if (flag) {
        if (arg0->unk3C) {
            ml_vec3f_copy(vec, func_80106790(arg0->unk3C)->position);
        } else {
            ml_vec3f_assign_value(vec, 1400.0f, 350.0f, -1400.0f);
        }
    } else {
        vec[0] = rand_fBounded(-1800.0f, 1800.0f);
        vec[1] = rand_fBounded(100.0f, 200.0f);
        vec[2] = rand_fBounded(-1800.0f, 1800.0f);
    }
    spawned = func_80108528(0x350, vec, (s32)rand_fBounded(0.0f, 360.0f), &arg0);
    r = rand_f();
    if (r < 0.1666f) {
        idx = 0;
    } else if (r < 0.5f) {
        idx = 1;
    } else {
        idx = 2;
    }
    if (arg1 != -1) {
        idx = arg1;
    }
    spawned->actorData[4] = 2 - idx;
    spawned->unk64_20 = (*(s32*)(mem + 0xC) == 0);
    switch (idx) {
    case 0:
        func_80102424(spawned, 4);
        func_801032B0(spawned, 0x78C, 0);
        spawned->unk54 = 350.0f;
        break;
    case 1:
        func_80102424(spawned, 3);
        func_801032B0(spawned, 0x78D, 0);
        spawned->unk54 = 300.0f;
        break;
    case 2:
        func_80102424(spawned, 2);
        func_801032B0(spawned, 0x796, 0);
        spawned->unk54 = 250.0f;
        break;
    }
    spawned->unk3C = arg0->unk0;
    spawned->unk6C_0 = arg0->unk6C_0;
    spawned->unk64_19 = *(s32*)(mem + 0xC);
    if (flag) {
        spawned->unk54 = 50.0f;
        _susubgame_entrypoint_6(arg0, mem + 0x18, 4, 0xA0, 0);
        if (arg1 != -1) {
            if (arg0->unk3C) {
                func_80801B6C_chballoonburst(func_80106790(arg0->unk3C));
            }
        }
        arg0->unk3C = spawned->unk0;
    }
}
#endif

void func_80800EDC_chballoonburst(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    *(u16*)((u8*)arg0 + 0x6E) = (*(u16*)((u8*)arg0 + 0x6E) & 0xFE00) | 5;
    *(s32*)(mem + 0xC) = 1;
    _subaddiemulti_entrypoint_3(0xA);
    _sumultiscore_entrypoint_3(mem + 0x30);
    _sumultiscore_entrypoint_4(mem + 0x30, 6, 0, 1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/balloonburst/func_80800F4C_chballoonburst.s")
#else
// NONMATCHING: stack slot of spilled float is 4 lower (sp+0x28 vs sp+0x2C)
void func_80800F4C_chballoonburst(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    f32 f;

    _sumultiscore_entrypoint_6(mem + 0x30);
    switch (arg0->unk70_10) {
    case 1:
        if (!func_800C954C()) {
            if (!flag_getValue(0x6AD)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEC, 7, NULL, 0x22);
                func_80101FDC(arg0, 2);
            }
        }
        break;
    case 3:
        if (_subaddiefind_entrypoint_9(0x350) < 8) {
            f = rand_fBounded(0.5f, 1.0f) / (f32)_gcstatusDll_entrypoint_11();
            if (func_800D9154(&arg0->unk58, f)) {
                func_80108B04(arg0, -1);
            }
        }
        if (func_800CEAD0(arg0->unk6C_0)) {
            func_80801338_chballoonburst(arg0);
        }
        break;
    case 4:
        if (_susubgame_entrypoint_9()) {
            _susubgame_entrypoint_5(arg0, (s32)(mem + 0x18), 5, 1, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, *(s32*)(mem + 0x10), *(s32*)(mem + 0x14), NULL, 0x22);
            func_80101FDC(arg0, 5);
        }
        break;
    }
}
#endif

void func_808010D8_chballoonburst(Actor* arg0, s32 arg1)
{
    _sumultiscore_entrypoint_12((u8*)actor_getAdditionalMem(arg0, 0) + 0x30, arg1, 1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/balloonburst/func_8080110C_chballoonburst.s")
#else
// NONMATCHING: default epilogue layout; original has extra dead b/li tail
s32 func_8080110C_chballoonburst(Actor* arg0, s32 arg1, Unk8080110C arg2)
{
    switch (arg1) {
    case 0x2E:
        func_808011A8_chballoonburst(arg0, arg2.unk0, arg2.unk2);
        return 1;
    case 0x30:
        return func_80801254_chballoonburst(arg0, arg2.unk0, arg2.unk2);
    case 0x3D:
        func_80800BE8_chballoonburst(arg0, -1);
        return 1;
    case 0x95:
        func_80801290_chballoonburst(arg0);
        return 1;
    }
    return 0;
}
#endif

void func_808011A8_chballoonburst(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 i;

    switch (arg1) {
    case 0xCEC:
        func_80800970_chballoonburst(arg0, 1);
        break;
    case 0x10CF:
    case 0x10D0:
        for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
            func_800F7C58(i, 0x5D, 1);
        }
        _subaddiemulti_entrypoint_2();
        func_80101FDC(arg0, 6);
        _gcfrontend_entrypoint_10();
        break;
    }
}

s32 func_80801254_chballoonburst(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x10CF) {
        return *(s32*)((u8*)actor_getAdditionalMem(arg0, 0) + 8) + 1;
    }
    return 0;
}

void func_80801290_chballoonburst(Actor* arg0)
{
    s32 i;

    func_800BF744(1, 1);
    func_800BF744(2, 0);
    func_800BF544(0, 0, 0);
    if (arg0->unk70_10 == 1) {
        _subaddiemulti_entrypoint_1(2, 0);
    }
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        func_800F7C58(i, 0x5D, 1);
        func_800F4CEC(i, 0x77);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/balloonburst/func_80801338_chballoonburst.s")
#else
// NONMATCHING: frame 8 bytes bigger / arr slot, register allocation in the insertion sort swap
void func_80801338_chballoonburst(Actor* arg0)
{
    u8* mem;
    s32 arr[8];
    s32 best;
    s32 i;
    s32 j;
    s32 tmp;
    s32 val;

    mem = actor_getAdditionalMem(arg0, 0);
    best = -1;
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        arr[i] = _sumultiscore_entrypoint_8(mem + 0x30, i, 6);
        if (best < arr[i]) {
            best = arr[i];
        }
        func_800AA20C(i, arr[i]);
    }
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        if (best == arr[i]) {
            _sumultiscore_entrypoint_11(mem + 0x30, i, 6, 3.0f);
        }
    }
    for (j = 1; j < _gcstatusDll_entrypoint_11(); j++) {
        for (i = j; i > 0 && arr[i - 1] < arr[i]; i--) {
            tmp = arr[i];
            arr[i] = arr[i - 1];
            arr[i - 1] = tmp;
        }
    }
    func_800FC6B0(0x16);
    i = 0;
    if (arr[0] != arr[1]) {
        while (_sumultiscore_entrypoint_8(mem + 0x30, i, 6) != arr[0]) {
            i++;
        }
        *(s32*)(mem + 8) = i;
        val = 0x10CF;
    } else {
        val = 0x10D0;
    }
    _subaddiemulti_entrypoint_1(0, 0);
    *(s32*)(mem + 0x10) = val;
    *(s32*)(mem + 0x14) = 6;
    func_80101FDC(arg0, 4);
}
#endif

void func_8080154C_chballoonburst(Actor* arg0)
{
    f32 f;

    if (rand_percentChance(0.5f)) {
        f = 1.0f;
    } else {
        f = -1.0f;
    }
    arg0->unk50 = rand_fBounded(100.0f, 200.0f) * f;
    _subaddiefade_entrypoint_2(arg0);
    func_8010A800(arg0, 2);
    func_80801AFC_chballoonburst(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/balloonburst/func_808015D4_chballoonburst.s")
#else
// NONMATCHING: float register choice, load order and operand order of one mul.s/add.s (commutative)
void func_808015D4_chballoonburst(Actor* arg0)
{
    f32 delta;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    f32 y;

    delta = time_getDelta();
    sp38 = 0;
    sp34 = flag_getValue(0);
    sp30 = 0;
    sp2C = 1;
    if (func_800CEAD0(arg0->unk6C_0)) {
        actor_disableCollision(arg0);
    }
    arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] + arg0->unk50 * delta);
    y = arg0->position[1];
    if (y < 2800.0f) {
        arg0->position[1] = y + delta * arg0->unk54;
    } else {
        sp38 = 1;
    }
    if (_subaddiefade_entrypoint_0(arg0) == 0xFF) {
        func_8010A800(arg0, 0);
    }
    switch (arg0->unk70_10) {
    case 4:
        sp30 = flag_getValue(3);
        break;
    case 3:
        sp30 = flag_getValue(2);
        break;
    case 2:
        sp30 = flag_getValue(1);
        break;
    case 5:
        y = ml_map_f(arg0->unk58, 0.0f, 1.4f, 0.2f, 1.0f);
        sp2C = 0;
        func_80102FDC(arg0, y);
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            actor_disableCollision(arg0);
            actor_mark_delete(arg0);
            return;
        }
        break;
    }
    if (sp2C != 0 && ((sp34 == 0 && sp38 != 0) || (sp34 != 0 && sp30 != 0))) {
        func_80801B6C_chballoonburst(arg0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/balloonburst/func_808017A4_chballoonburst.s")
#else
// NONMATCHING: arg2 spill: original also keeps a home-slot copy (frame 8 bigger, slots differ)
s32 func_808017A4_chballoonburst(Actor* arg0, s32 arg1, Actor* arg2)
{
    s32 v24;
    s32 v20;
    u8* mem;

    switch (arg1) {
    case 0x40:
        if ((s32)arg0->unk70_10 >= 2 && (s32)arg0->unk70_10 < 6) {
            v24 = _subaddiemulti_entrypoint_5(arg2);
            v20 = arg0->actorData[4] + 1;
            mem = actor_getAdditionalMem(func_80106790(arg0->unk3C), 0);
            if (*(s32*)(mem + 0xC)) {
                _sumultiscore_entrypoint_7(mem + 0x30, v24, 6, v20);
            } else {
                *(s32*)(mem + 4) += v20;
            }
            _chscorepoints_entrypoint_2(v20, v24, arg0->position, 1);
            func_80801948_chballoonburst(arg0);
            actor_disableCollision(arg0);
            actor_mark_delete(arg0);
            if (*(u16*)((u8*)arg2 + 0x18) & 1) {
                func_8010114C((void*)arg2, 0x98, 0);
            }
        }
        break;
    case 0x29:
        if (arg0->unk64_20) {
            func_8010DC50(4);
        }
        break;
    case 0x2A:
        if (arg0->unk64_20) {
            func_8010DCB4(4);
        }
        break;
    case 0x1F:
        if (arg0->unk64_20) {
            func_8010DD20(arg0, 4, (s32)arg2);
        } else {
            func_801015D0(arg0);
        }
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

void func_80801948_chballoonburst(Actor* arg0)
{
    func_8010D930(1, arg0->unk70_0, arg0->position, &D_80801D18_chballoonburst);
    if (arg0->unk64_20) {
        func_80801A50_chballoonburst(arg0, 0x771, 2);
        func_80801A50_chballoonburst(arg0, 0x772, 3);
        func_80801A50_chballoonburst(arg0, 0x773, 4);
        func_80801ABC_chballoonburst(arg0);
        func_80801A10_chballoonburst(arg0);
    } else {
        func_80801A50_chballoonburst(arg0, 0x771, 2);
        func_80801A50_chballoonburst(arg0, 0x772, 2);
        func_80801A50_chballoonburst(arg0, 0x773, 2);
    }
}

void func_80801A10_chballoonburst(Actor* arg0)
{
    func_800BBCB8(arg0->position, arg0->position, arg0->scale, 8, &D_80801D28_chballoonburst);
}

void func_80801A50_chballoonburst(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 handle = func_800B53A4(arg2);
    func_800BA670((void*)handle, arg1);
    func_800BABB8(handle, arg0->position, arg0->position, arg0->scale, &D_80801D5C_chballoonburst);
    func_800BA22C(handle, arg2);
}

void func_80801ABC_chballoonburst(Actor* arg0)
{
    func_800BBCB8(arg0->position, NULL, arg0->scale, 1, &D_80801D98_chballoonburst);
}

void func_80801AFC_chballoonburst(Actor* arg0)
{
    if (arg0->unk64_20) {
        func_800BBCB8(arg0->position, NULL, arg0->scale, 0xE, &D_80801DBC_chballoonburst);
    }
    func_8010D930(4, arg0->unk70_0, arg0->position, &D_80801DF0_chballoonburst);
}

void func_80801B6C_chballoonburst(Actor* arg0)
{
    if (arg0->unk70_10 != 5) {
        arg0->unk58 = 1.4f;
        func_80102424(arg0, 5);
        func_8010D930(5, arg0->unk70_0, arg0->position, &D_80801DFC_chballoonburst);
    }
}
