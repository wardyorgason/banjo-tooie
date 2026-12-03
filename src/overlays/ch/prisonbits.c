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

extern s32 D_80801100_chprisonbits;
extern s32 D_8080111C_chprisonbits;
extern s32 D_8080112C_chprisonbits;
extern s32 D_80801138_chprisonbits;
extern s32 D_80801144_chprisonbits;
extern s32 D_80801098_chprisonbits;
typedef struct {
    u8 b[0xE];
} Unk808010F0;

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_808000C0_chprisonbits.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_80800518_chprisonbits.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/prisonbits/func_808009C4_chprisonbits.s")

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
