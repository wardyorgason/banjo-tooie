#include "common.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EB3750.h"
#include "core2/1EB2840.h"
#include "core2/1EDED00.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE27C0.h"
#include "su/expression.h"
#include "su/baddiedialog.h"
#include "su/baddieDll.h"
#include "su/baddierouteDll.h"
#include "su/baddieaudioquick.h"
#include "su/deflect.h"
#include "gl/splinefind.h"
#include "ch/boggy/kids.h"
#include "gameflags.h"
#include "gc/dialogcamera.h"
#include "core2/1EA1DA0.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x6];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u8 unk8[0xC];
    /* 0x14 */ union {
        struct {
            /* 0x14 */ s16 unk14;
            /* 0x16 */ s16 unk16;
        };
        struct {
            /* 0x14 */ u8 padB[2];
            /* 0x16 */ u8 unk16_7 : 1;
            /* 0x16 */ u8 unk16_6 : 1;
            /* 0x16 */ u8 unk16_5 : 1;
            /* 0x16 */ u8 unk16_0 : 5;
            /* 0x17 */ u8 pad17;
        };
    };
    /* 0x18 */ u8 pad18[0x8];
    /* 0x20 */ f32 unk20;
} BoggyBoyExtra;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ u32 unk14_31_14 : 18;
    /* 0x14 */ u32 unk14_13 : 1;
    /* 0x14 */ u32 unk14_0 : 13;
} BoggyBoyFlags;

extern void _subaddiefx_entrypoint_1(Actor*, void*);
extern s32 D_80800C00_chboggyboy;
extern s32 D_80800C18_chboggyboy;
extern void func_80105230(Actor*, s32);
extern void func_80102924(Actor*, f32);
extern void func_808009F4_chboggyboy(Actor*);
extern void func_8080082C_chboggyboy(Actor*);

extern ActorData D_80800CB8_chboggyboy;
ActorData* chboggyboy_entrypoint_0()
{
    return &D_80800CB8_chboggyboy;
}
void func_8080000C_chboggyboy(Actor* arg0)
{
    BoggyBoyExtra* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (_chboggykids_entrypoint_0(arg0) == 0) {
        actor_mark_delete(arg0);
        return;
    }
    *(f32*)&arg0->actorData[3] = 300.0f;
    if (flag_getValue(FLAG_0B8_FTT_WW_MOGGY) == 0) {
        actor_disableCollision(arg0);
    } else {
        mem->unk16_6 = 1;
    }
    _subaddieDll_entrypoint_1(arg0);
    _subaddierouteDll_entrypoint_3(arg0, mem->unk8, arg0->position);
    mem->unk14 = 0;
    func_8080082C_chboggyboy(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/boy/func_808000B8_chboggyboy.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/boy/func_80800570_chboggyboy.s")
#else
// NONMATCHING: &arg2 address built in a base register for the lh pair, a3 spill and delay-slot order; rodata label
extern f32 D_80800D10_chboggyboy[];
extern s32 D_80800D20_chboggyboy;
void func_808006C4_chboggyboy(Actor* arg0, s32 arg1, s32 arg2);
void func_80800978_chboggyboy(Actor* arg0, s32 arg1);
void func_80800A64_chboggyboy(Actor* arg0);
void func_80800AD0_chboggyboy(Actor* arg0);

s32 func_80800570_chboggyboy(Actor* a, s32 arg1, s32 arg2)
{
    Actor* arg0 = a;

    switch (arg1) {
        case 0x2E:
            func_808006C4_chboggyboy(arg0, *(s16*)&arg2, *((s16*)&arg2 + 1));
            return 1;
        case 0x40:
            func_80800978_chboggyboy(arg0, arg2);
            return 1;
        case 0x95:
            _subaddierouteDll_entrypoint_1(arg0);
            return 1;
        case 0x29:
            func_80800A64_chboggyboy(arg0);
            return 1;
        case 0x52:
            _gcdialogcamera_entrypoint_3(D_80800D10_chboggyboy, arg0->scale);
            return 1;
        case 0x2D:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800D20_chboggyboy);
            func_800C9C70(1.0f, 0x525, 1.05f, 0x55F0, arg0->position, 200.0f, 3000.0f);
            return 1;
        case 0x30:
            return 3 - func_800DA980(0x8C, 3);
        case 0x2A:
            func_80800AD0_chboggyboy(arg0);
            return 1;
        case 0x2B:
        case 0x2C:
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
        case 0x3D:
        case 0x3E:
        case 0x3F:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x4A:
        case 0x4B:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
        default:
            return 0;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/boy/func_808006C4_chboggyboy.s")
#else
// NONMATCHING: register choice (a1 kept in a3), instruction order and delay-slot fill only
void func_808006C4_chboggyboy(Actor* arg0, s32 arg1, s32 arg2)
{
    BoggyBoyExtra* mem;
    s32 res;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x108A:
            flag_setValueTrue(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED);
            event_sendToActorsOfType(0x13F, 0x23, 0);
            func_80102424(arg0, 5);
            _subaddieDll_entrypoint_4(arg0, 1);
            func_808009F4_chboggyboy(arg0);
            break;
        case 0x1098:
        case 0x1099:
            mem->unk16_5 = 0;
            break;
        default:
            res = _subaddiedialog_entrypoint_9(arg0, arg2, (s32)&D_80800C00_chboggyboy, 3);
            switch (res) {
                case 1:
                    actor_enableCollision(arg0);
                    mem->unk16_6 = 1;
                case 2:
                    func_80102924(arg0, arg0->rotation[1] + 180.0f);
                    func_80102424(arg0, 3);
                    mem->unk14 = 0;
                    break;
                default:
                    func_80102424(arg0, 1);
                    break;
            }
            break;
    }
}
#endif

void func_80800AD0_chboggyboy(Actor* arg0);

void func_808007F4_chboggyboy(Actor* arg0)
{
    void* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddiefx_entrypoint_1(arg0, (u8*)mem + 0x18);
    func_80800AD0_chboggyboy(arg0);
}

void func_8080082C_chboggyboy(Actor* arg0)
{
    BoggyBoyExtra* mem;
    f32 sp18[3];

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk6 = _glsplinefind_entrypoint_0(0x3A1, sp18);
    ml_vec3f_to_vec3s((s16*)mem, sp18);
}

void func_8080086C_chboggyboy(Actor* arg0)
{
    BoggyBoyExtra* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk16_7 && func_800D9154(&mem->unk20, 1.6f)) {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800C18_chboggyboy);
    }
    if (arg0->unk70_10 == 0x10) {
        if (!((BoggyBoyFlags*)mem)->unk14_13) {
            actor_mark_delete(arg0);
        }
        return;
    }
    func_80105834(arg0);
    _sudeflect_entrypoint_0(arg0->position, 100.0f, 50.0f, 10);
    func_80105230(arg0, 0);
    if (func_80105A5C(arg0)) {
        if (((BoggyBoyFlags*)mem)->unk14_13) {
            func_80102424(arg0, 0x10);
            arg0->unk64_16 = 0;
        } else {
            actor_mark_delete(arg0);
        }
    }
}

void func_80800978_chboggyboy(Actor* arg0, s32 arg1)
{
    BoggyBoyExtra* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddiedialog_entrypoint_11(arg0->unk0, 0x108A, 0xE, arg0->position, 0x3B);
    func_80102424(arg0, 0xE);
    actor_disableCollision(arg0);
    mem->unk16_7 = 1;
    mem->unk16_6 = 0;
}

void func_808009F4_chboggyboy(Actor* arg0)
{
    s32 arg1;

    arg1 = (func_800DA980(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED, 3) == 3) ? 0x1099 : 0x1098;
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, 0xF, arg0->position, 0x3B);
    ((BoggyBoyExtra*)actor_getAdditionalMem(arg0, 0))->unk16_5 = 1;
}

void func_80800A64_chboggyboy(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1) == 0) {
        _suexpression_entrypoint_7(arg0, 1, 0x3B);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 20.0f);
        _suexpression_entrypoint_17(actor_getAdditionalMem(arg0, 1), 0x3E8);
    }
}

void func_80800AD0_chboggyboy(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1) != 0) {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
