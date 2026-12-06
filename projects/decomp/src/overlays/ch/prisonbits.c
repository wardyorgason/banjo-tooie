#include "common.h"

void func_8080003C_chprisonbits();
s32 func_80800280_chprisonbits(s32 arg0);
void func_80800344_chprisonbits(Actor* arg0);
void func_80800DAC_chprisonbits(Actor* arg0);

s32 flag_getValue();
void flag_setValueTrue();
void _chswitch_entrypoint_7();
s32 _chswitch_entrypoint_10();
Actor* _subaddiefind_entrypoint_2(s32, s32);
void _suexpression_entrypoint_8(Actor*, u32);
void _susubgame_entrypoint_0(Actor*, void*, s32);
void _susubgame_entrypoint_4(Actor*, void*);
void _susubgame_entrypoint_5(Actor*, s32, s32, s32, s32);
void _susubgame_entrypoint_6(Actor*, void*, s32, s32, s32);
void _susubgame_entrypoint_12(u8*, s32*);
s32 _chdoormake_entrypoint_0(Actor*, f32, u32, s32);
void _chdoormake_entrypoint_5(Actor*, f32);
void _chdoormake_entrypoint_8(Actor*, u32);
void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);
void func_80102424(Actor*, s32);
void* actor_getAdditionalMem(Actor*, u32);
void func_800CD08C(s32, f32*);
void actor_mark_delete(Actor*);
void func_80105834(Actor*);
s32 func_80105A5C(Actor*);
s32 _subaddiedialog_entrypoint_7(Actor*, s32, s32*);
void _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
void _subaddieaudioquick_entrypoint_4(Actor*, f32*, u32*, u32*);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
void* _gccubesearch_entrypoint_0(s32, Actor*);
void _gspropctrl_entrypoint_11(void*, f32*);
void _glcutDll_entrypoint_17();
s32 _glcutDll_entrypoint_20();
s32 map_getCurrent();
s32 event_sendToActorsOfType(s32, s32, s32);
s32 func_80090128();
s32 func_8010C500(Actor*);
void func_8010C820(Actor*, s32, s32);
void _suexpression_entrypoint_10(void*, Unk80132ED0*, u32);
s32 func_80102128(Actor*, s32, s32, f32, s32);
s32 func_80102844(Actor*, f32, s32, f32*);
s32 func_8010CE70(Actor*, s32, s32);
s32 func_8010B990(Actor*, s32);
s32 func_8010BF4C(Actor*, void*, f32, s32, s32);
s32 func_80102CF4(Actor*, f32);
int func_800F0064(f32*, f32, f32*);
void func_800F7F98(u32, s32);
void func_801058C4(Actor*, s32, f32, u32);
f32 time_getDelta(void);
void _capod_entrypoint_22(void);
s32 _glsplinefind_entrypoint_1(s32);
s32 character_getActiveIndex(void);
s32 func_80800BB4_chprisonbits(Actor*);
s32 func_80800C84_chprisonbits(Actor*);
int func_80800DFC_chprisonbits(Actor*);
void func_80800C18_chprisonbits(Actor*);

extern s32 D_80801100_chprisonbits;
extern s32 D_8080111C_chprisonbits;
extern s32 D_8080112C_chprisonbits;
extern s32 D_80801138_chprisonbits;
extern s32 D_80801144_chprisonbits;
extern s32 D_80801098_chprisonbits;
typedef struct {
    u8 b[0xF];
} Unk808010F0;

typedef struct {
    u8 b[5];
} Unk808010F0Entry;

extern Unk808010F0 D_808010F0_chprisonbits[];
s32 flag_getMultipleValue(s32, s32);
void flag_setMultipleValue(s32, s32, s32);
s32 rand_iBounded(s32, s32);
void func_80800CC4_chprisonbits(Actor*, s32, s32);
s32 _suexpression_entrypoint_7(Actor*, u32, s16);
void _suexpression_entrypoint_12(void*, f32, f32);
void _suexpression_entrypoint_14(void*, f32, f32);
s32 _susubgame_entrypoint_3(Actor*, void*, s32, u32);
void _gcdialogcamera_entrypoint_3(f32*, f32);
void _gcdialogcamera_entrypoint_5(f32*);
void ml_vec3f_assign_value(f32*, f32, f32, f32);
f32 func_8010CD28(Actor*);
void _suexpression_entrypoint_8(Actor*, u32);

extern ActorData D_80800F78_chprisonbits;
ActorData* chprisonbits_entrypoint_0()
{
    return &D_80800F78_chprisonbits;
}
extern ActorData D_80800FC0_chprisonbits;
ActorData* chprisonbits_entrypoint_1()
{
    return &D_80800FC0_chprisonbits;
}
extern ActorData D_80801008_chprisonbits;
ActorData* chprisonbits_entrypoint_2()
{
    return &D_80801008_chprisonbits;
}
extern ActorData D_80801050_chprisonbits;
ActorData* chprisonbits_entrypoint_3()
{
    return &D_80801050_chprisonbits;
}
extern ActorData D_808010A8_chprisonbits;
ActorData* chprisonbits_entrypoint_4()
{
    return &D_808010A8_chprisonbits;
}
void func_8080003C_chprisonbits()
{
    _chswitch_entrypoint_7();
}

void func_8080005C_chprisonbits(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* actor;

    actor = _subaddiefind_entrypoint_2(0x120, 0);
    arg0->position[0] = actor->position[0] + arg2;
    arg0->position[2] = actor->position[2];
    func_8080003C_chprisonbits(arg0, arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_808000C0_chprisonbits.s")
#else
// NONMATCHING: the 15-byte struct copy uses lwl/lwr+byte tail instead of lw,lw,lw,lwr (same bytes copied); registers
void func_808000C0_chprisonbits(Actor* arg0)
{
    Unk808010F0 path;
    u8* p;
    u8* src;
    s32 i;

    path = D_808010F0_chprisonbits[0];
    p = actor_getAdditionalMem(arg0, 1);
    p[6] = 0;
    p[0] = 0;
    if (flag_getMultipleValue(0x32B, 2) == 0) {
        flag_setMultipleValue(0x32B, rand_iBounded(0, 3) + 1, 2);
    }
    src = &path.b[flag_getMultipleValue(0x32B, 2) * 5 - 5];
    for (i = 0; i < 5; i++) {
        p[i] = src[i];
    }
    p[5] = 0;
    func_8080005C_chprisonbits(arg0, 0, -0xAF);
    *(u8*)((u8*)arg0 + 0x65) = (*(u8*)((u8*)arg0 + 0x65) & ~8) | ((flag_getValue(0xD5) << 3) & 8);
}
#endif

void func_808001E0_chprisonbits(s32 arg0)
{
    func_8080003C_chprisonbits(arg0,1);
}

void func_80800200_chprisonbits(Actor* arg0)
{
    func_8080005C_chprisonbits(arg0, 2, 0xAF);
}

void func_80800224_chprisonbits(Actor* arg0)
{
    if (_chdoormake_entrypoint_0(arg0, 90.0f, 0x60, 0xD5)) {
        _chdoormake_entrypoint_8(arg0, 5);
        _chdoormake_entrypoint_5(arg0, 3.0f);
        _chdoormake_entrypoint_9(arg0, 0, 0, 0x10);
    }
}

s32 func_80800280_chprisonbits(s32 arg0)
{
    return flag_getValue(arg0);
}

s32 func_808002A0_chprisonbits(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 7:
        event_sendToActorsOfType(0x11F, 0xA, 0);
        break;
    case 0xA:
        func_80800344_chprisonbits(arg0);
        break;
    case 0x91:
        if (flag_getValue(0xD5)) {
            return 0;
        }
        /* fallthrough */
    default:
        return _chswitch_entrypoint_10(arg0, arg1, arg2);
    }
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_80800344_chprisonbits.s")
#else
// NONMATCHING: register choice for the u8 index temp, the original's andi mask before the second use, branch-likely vs plain
void func_80800344_chprisonbits(Actor* arg0)
{
    u8* p;
    s32 idx;
    s32 ret;

    p = actor_getAdditionalMem(arg0, 1);
    idx = p[6];
    if (p[idx] != 0) {
        ret = func_80800280_chprisonbits(p[idx] - 1);
        if (ret == 0) {
            ret = func_80800280_chprisonbits(p[0] - 1);
            if (ret != 0) {
                p[6] = 0;
            }
        }
        if (ret != 0) {
            if (flag_getValue(0xD5) != 0) {
                p[6] = 0;
            } else {
                idx = p[6] + 1;
                p[6] = idx;
                if (p[idx] == 0) {
                    flag_setValueTrue(0xD5);
                    event_sendToActorsOfType(0x11E, 7, 0);
                }
            }
        } else if (func_80800280_chprisonbits(0) != 0) {
            p[6] = 0;
        } else if (func_80800280_chprisonbits(1) != 0) {
            p[6] = 0;
        } else if (func_80800280_chprisonbits(2) != 0) {
            p[6] = 0;
        }
    }
}
#endif

void func_8080044C_chprisonbits(Actor* arg0)
{
    u8* p;

    p = actor_getAdditionalMem(arg0, 0);
    _susubgame_entrypoint_0(arg0, p + 0x1C, 1);
    _susubgame_entrypoint_12(p + 0x1C, &D_80801098_chprisonbits);
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 0xA);
        return;
    }
    if (flag_getValue(0x5C) && map_getCurrent() == 0xB9) {
        actor_mark_delete(arg0);
        return;
    }
    func_80800DAC_chprisonbits(arg0);
    _gspropctrl_entrypoint_11(_gccubesearch_entrypoint_0(0x127, arg0), (f32*)(p + 0x10));
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_80800518_chprisonbits.s")
#else
// NONMATCHING: stack slots 4 bytes off, call scheduling, jump table / rodata labels
void func_80800518_chprisonbits(Actor* arg0)
{
    u8* mem;
    f32* q;
    f32* r;
    f32 sp3C[3];

    mem = actor_getAdditionalMem(arg0, 0);
    func_8010C820(arg0, 0x28, 0x1E);
    if (actor_getAdditionalMem(arg0, 1) != 0) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    }
    switch (arg0->unk70_10) {
    case 3:
        if (func_80800BB4_chprisonbits(arg0) != 0) {
            return;
        }
        if (func_80800C84_chprisonbits(arg0) != 0) {
            return;
        }
        func_80102128(arg0, 0x1F, 0x11, func_80800DFC_chprisonbits(arg0) ? 1.0f : 0.4f, 2);
        break;
    case 2:
        if (func_80800DFC_chprisonbits(arg0) != 0) {
            *(f32*)&arg0->actorData[3] = 450.0f;
            func_8010CE70(arg0, (s32)(time_getDelta() * 350.0f), -1);
            func_8010B990(arg0, 0x300105);
            func_80800BB4_chprisonbits(arg0);
            return;
        }
        if (func_80800BB4_chprisonbits(arg0) == 0 && func_80800C84_chprisonbits(arg0) == 0) {
            func_80102128(arg0, 0x1F, 7, 0.3f, 3);
        }
        if ((func_8010BF4C(arg0, mem, 420.0f, (s32)(time_getDelta() * 350.0f), 0x300105) & 0x24) != 0) {
            if (func_80102CF4(arg0, 20.0f) != 0) {
                func_80800DAC_chprisonbits(arg0);
            }
        }
        if (func_800F0064(arg0->position, 100.0f, (f32*)mem) != 0) {
            func_80800DAC_chprisonbits(arg0);
        }
        break;
    case 5:
        func_80800C84_chprisonbits(arg0);
        func_8010CE70(arg0, 5, 6);
        break;
    case 6:
        func_8010CE70(arg0, 6, -1);
        break;
    case 7:
        *(f32*)&arg0->actorData[3] = 350.0f;
        q = (f32*)(mem + 0x10);
        func_80102844(arg0, time_getDelta() * 350.0f, -1, q);
        func_8010B990(arg0, 5);
        r = arg0->position;
        if (func_800F0064(q, 120.0f, r) != 0) {
            _capod_entrypoint_22();
            func_800F7F98(character_getActiveIndex(), 0);
            _susubgame_entrypoint_5(arg0, (s32)(mem + 0x1C), 3, 1, 0x2000);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xF18, 0xE, r, 0x32);
            func_80102424(arg0, 4);
        }
        break;
    case 4:
        func_80800C18_chprisonbits(arg0);
        func_8010CE70(arg0, 9, -1);
        break;
    case 8:
        q = (f32*)(mem + 0x10);
        func_80102844(arg0, 8.0f, -1, q);
        if (func_80102CF4(arg0, 60.0f) != 0) {
            sp3C[0] = ((f32*)mem)[4];
            sp3C[1] = arg0->position[1];
            sp3C[2] = ((f32*)mem)[6];
            *(f32*)&arg0->actorData[3] = 300.0f;
            func_8010BF4C(arg0, q, 300.0f, 6, 0x1005);
            if (func_800F0064(arg0->position, 100.0f, sp3C) != 0) {
                func_801058C4(arg0, (s32)_glsplinefind_entrypoint_1(0x127), *(f32*)&arg0->actorData[3], 1);
            }
        }
        break;
    case 9:
    case 10:
        break;
    }
}
#endif

void func_8080090C_chprisonbits(Actor* arg0)
{
    u8* p;

    func_80105834(arg0);
    if (func_80105A5C(arg0)) {
        p = actor_getAdditionalMem(arg0, 0);
        flag_setValueTrue(0x5C);
        _susubgame_entrypoint_4(arg0, p + 0x1C);
        actor_mark_delete(arg0);
    }
}

void func_80800970_chprisonbits(Actor* arg0)
{
    u8* p;

    p = actor_getAdditionalMem(arg0, 0);
    if (actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_8(arg0, 1);
    }
    _susubgame_entrypoint_4(arg0, p + 0x1C);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_808009C4_chprisonbits.s")
#else
// NONMATCHING: frame 0x40 vs 0x48 (stack slots 8 lower) and the original's unreachable tail (b/move v0,zero/li v0,1)
s32 func_808009C4_chprisonbits(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* p;
    f32 sp34[3];

    p = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x2E:
        func_80800CC4_chprisonbits(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0x49:
        if (arg2 == 0xC) {
            _susubgame_entrypoint_6(arg0, (u8*)actor_getAdditionalMem(arg0, 0) + 0x1C, 0x11, 0x2820, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xF42, 0x44, arg0->position, 0x32);
            func_80102424(arg0, 9);
            return 1;
        }
        return 0;
    case 0x29:
        _suexpression_entrypoint_7(arg0, 1, 0x32);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 45.0f, 15.0f);
        _suexpression_entrypoint_14(actor_getAdditionalMem(arg0, 1), 1.0f, 1.0f);
        return 1;
    case 0x2A:
        _suexpression_entrypoint_8(arg0, 1);
        return 1;
    case 0x57:
        return _susubgame_entrypoint_3(arg0, p + 0x1C, arg2 & 0xFFFF, ((u32)arg2 & 0xFFFF0000) >> 16);
    case 0x52:
        ml_vec3f_assign_value(sp34, 0.0f, func_8010CD28(arg0), 0.0f);
        _gcdialogcamera_entrypoint_3((f32*)&D_80801098_chprisonbits, arg0->scale);
        _gcdialogcamera_entrypoint_5(sp34);
        return 1;
    default:
        return 0;
    }
}
#endif

s32 func_80800BB4_chprisonbits(Actor* arg0)
{
    s32 ret;
    u8* p;

    ret = _subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, &D_80801100_chprisonbits);
    if (ret != 0 && ret != 0x1208) {
        p = actor_getAdditionalMem(arg0, 0);
        _susubgame_entrypoint_5(arg0, (s32)(p + 0x1C), 4, 0, 0);
    }
    return ret;
}

void func_80800C18_chprisonbits(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, (u32*)&D_8080111C_chprisonbits, (u32*)&D_80801144_chprisonbits);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, (u32*)&D_8080112C_chprisonbits, 0.75f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, (u32*)&D_80801138_chprisonbits, 0.6f);
}

s32 func_80800C84_chprisonbits(Actor* arg0)
{
    if (flag_getValue(0x514)) {
        func_80102424(arg0, 7);
        return 1;
    }
    return 0;
}

void func_80800CC4_chprisonbits(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* p;

    p = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0xF18:
        func_80102424(arg0, 8);
        _susubgame_entrypoint_6(arg0, p + 0x1C, 0xE, 0x2030, 0);
        break;
    case 0xF42:
        _susubgame_entrypoint_4(arg0, p + 0x1C);
        _glcutDll_entrypoint_17();
        break;
    case 0xF4F:
        _susubgame_entrypoint_4(arg0, p + 0x1C);
        func_80102424(arg0, 3);
        break;
    default:
        _susubgame_entrypoint_4(arg0, p + 0x1C);
        func_80102424(arg0, 3);
        break;
    }
}

void func_80800DAC_chprisonbits(Actor* arg0)
{
    u8* p;

    p = actor_getAdditionalMem(arg0, 0);
    func_800CD08C(arg0->unk70_25 - 1, (f32*)p);
    ((f32*)p)[1] = arg0->position[1];
}

int func_80800DFC_chprisonbits(Actor* arg0)
{
    return !flag_getValue(0x5B) && func_80090128() && func_8010C500(arg0);
}

void chprisonbits_entrypoint_5(Actor* arg0, s32 arg1)
{
    Actor* a;
    u8* p;

    a = _subaddiefind_entrypoint_2(0x117, 0);
    if (a == NULL) {
        return;
    }
    if (flag_getValue(0x6A4)) {
        return;
    }
    p = actor_getAdditionalMem(a, 0);
    _susubgame_entrypoint_6(a, p + 0x1C, 2, 0x430, 0);
    _subaddiedialog_entrypoint_11(a->unk0, 0xF4F, 0x44, a->position, 0x32);
    func_80102424(a, 9);
    flag_setValueTrue(0x6A4);
}
