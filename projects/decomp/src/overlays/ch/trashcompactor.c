#include "common.h"
#include "ca/pod.h"
#include "ch/doormake.h"
#include "ch/switch.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1EDA900.h"
#include "core2/1EE1510.h"
#include "su/baddiefade.h"

void func_800C87DC(s32 *);
void _chdoormake_entrypoint_9(Actor *, s32, s32, s32);

extern ActorData D_808008D0_chtrashcompactor;
ActorData* chtrashcompactor_entrypoint_0()
{
    return &D_808008D0_chtrashcompactor;
}
extern ActorData D_80800918_chtrashcompactor;
ActorData* chtrashcompactor_entrypoint_1()
{
    return &D_80800918_chtrashcompactor;
}
extern ActorData D_80800960_chtrashcompactor;
ActorData* chtrashcompactor_entrypoint_2()
{
    return &D_80800960_chtrashcompactor;
}
extern ActorData D_808009A8_chtrashcompactor;
ActorData* chtrashcompactor_entrypoint_3()
{
    return &D_808009A8_chtrashcompactor;
}
void func_80800030_chtrashcompactor(Actor *arg0) {
    s32 sp24[3];

    ml_vec3f_copy((f32 *)arg0->actorData, arg0->position);
    ml_vec3f_copy((f32 *)&arg0->actorData[4], arg0->position);
    ((f32 *)arg0->actorData)[5] = 0.0f;
    if (arg0->unk74_7 == 0x32) {
        *(s32 *)&arg0->unk50 = 0x8000000;
    } else {
        *(s32 *)&arg0->unk50 = 0x10000000;
    }
    ((f32 *)arg0->actorData)[7] = 800.0f;
    func_800C87DC(sp24);
    _subaddiefade_entrypoint_11(arg0, sp24);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcompactor/func_808000BC_chtrashcompactor.s")
#else
// NONMATCHING: frame 128 vs 136 (stack slots 8 lower, three unused gap words), temp register numbers, move s0,a0 scheduling, .rodata vs R_ labels
extern s32 D_808009F0_chtrashcompactor;
extern s32 D_808009FC_chtrashcompactor;
extern s32 D_80800A0C_chtrashcompactor;
extern void func_80104004(Actor *, f32 *, f32 *);
extern void _sudeflect_entrypoint_2(f32 *, f32 *, s32);

void func_808000BC_chtrashcompactor(Actor *arg0)
{
    s32 sp84;
    s32 skip;
    s32 sp7C;
    f32 sp70[3];
    s32 sp6C;
    s32 sp64;
    s32 sp5C;
    s32 sp58;
    Actor *other;
    f32 sp44[3];
    f32 sp38[3];

    sp7C = 0;
    sp84 = character_getActiveIndex();
    skip = character_includedInTransformMask(sp84, 0x10000);
    if (skip == 0) {
        if (flag_getValue(0x1A0) == 0) {
            if (func_800F6438(sp84) && func_800F6478(sp84) && arg0->unk74_7 == 0x33) {
                character_getCoords(sp84, sp70);
                if (-2500.0f < sp70[0] && -800.0f < sp70[2]) {
                    *(u8 *)((u8 *)arg0 + 0x65) |= 0x8;
                    _capod_entrypoint_13(arg0->unk0, 0, 8, 0x10);
                    event_sendToActorsOfType(0x3A7, 0xA, 1);
                    _chmrtannoy_entrypoint_0();
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x1334, 0x44, arg0->position, 0xA3);
                    flag_setValueTrue(0x1A0);
                    func_80101FDC(arg0, 2);
                    arg0->unk58 = 8.0f;
                }
            }
            skip = 1;
        }
    }
    arg0->unk54 = _subaddieaudioloop_entrypoint_8(arg0, (f32 *)&D_808009F0_chtrashcompactor,
                                                 arg0->unk70_10 != 1, arg0->unk54);
    switch (arg0->unk70_10) {
    case 1:
        sp7C = 1;
        if (skip == 0) {
            if (func_80090248() && (*(u32 *)&arg0->unk50 & (u32)func_8008FDC4()) && func_80090150()) {
                func_80090708(2);
                *(u8 *)((u8 *)arg0 + 0x65) |= 0x8;
                _capod_entrypoint_13(arg0->unk0, 0, (arg0->unk74_7 == 0x32) ? 2 : 4, 0x20);
                func_80101FDC(arg0, 3);
                arg0->unk58 = 0.45f;
            }
        }
        break;
    case 2:
        if (timer_reachedZero(&arg0->unk58)) {
            *(u8 *)((u8 *)arg0 + 0x65) |= 0x10;
            func_80101FDC(arg0, 3);
            arg0->unk58 = 0.45f;
        }
        break;
    case 3:
        sp6C = timer_reachedZero(&arg0->unk58);
        func_800EFE50(arg0->position, (f32 *)((u8 *)arg0 + 0x18), (f32 *)((u8 *)arg0 + 0x28),
                      func_800F12D4(arg0->unk58, 0.0f, 0.45f, 1.0f, 0.0f));
        if (sp6C) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808009FC_chtrashcompactor);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800A0C_chtrashcompactor);
            func_800E15CC(2, 80.0f, 0.85f);
            func_800187B4(0, 2.0f, 1.0f, 1.0f);
            func_80101FDC(arg0, 4);
            if (!arg0->unk64_20) {
                func_800904C8(0x9A);
            }
            arg0->unk58 = 0.85f;
        }
        break;
    case 4:
        sp64 = timer_reachedZero(&arg0->unk58);
        ((f32 *)arg0->actorData)[7] = ml_map_f(arg0->unk58, 0.0f, 0.85f, 400.0f, 800.0f);
        if (sp64) {
            func_80101FDC(arg0, 5);
            arg0->unk58 = 0.8f;
        }
        break;
    case 5:
        if (timer_reachedZero(&arg0->unk58)) {
            func_80101FDC(arg0, 6);
            arg0->unk58 = 0.15f;
        }
        break;
    case 6:
        sp5C = timer_reachedZero(&arg0->unk58);
        ((f32 *)arg0->actorData)[7] = ml_map_f(arg0->unk58, 0.0f, 0.15f, 800.0f, 400.0f);
        if (sp5C) {
            if (!arg0->unk64_20) {
                func_80090708(0);
                func_800904C8(0x5A);
                func_80090658(1);
            }
            func_80101FDC(arg0, 7);
            arg0->unk58 = 1.0f;
        }
        break;
    case 7:
        sp58 = timer_reachedZero(&arg0->unk58);
        func_800EFE50(arg0->position, (f32 *)((u8 *)arg0 + 0x18), (f32 *)((u8 *)arg0 + 0x28),
                      func_800F12D4(arg0->unk58, 0.0f, 0.45f, 0.0f, 1.0f));
        if (sp58) {
            if (!arg0->unk64_20) {
                func_80090658(0);
                if (arg0->unk64_19) {
                    _capod_entrypoint_14();
                    *(u8 *)((u8 *)arg0 + 0x65) &= 0xFFF7;
                }
            }
            *(u8 *)((u8 *)arg0 + 0x65) &= 0xFFEF;
            func_80101FDC(arg0, 8);
            arg0->unk58 = 3.5f;
        }
        break;
    case 8:
        sp7C = 1;
        if (timer_reachedZero(&arg0->unk58)) {
            func_80101FDC(arg0, 1);
        }
        break;
    }
    if (arg0->unk3C != NULL) {
        other = func_80106790(arg0->unk3C);
        ml_vec3f_copy(other->position, arg0->position);
        other->position[1] += ((f32 *)arg0->actorData)[7];
    }
    if (sp7C != 0) {
        func_80104004(arg0, sp44, sp38);
        ml_vec3f_add(sp44, arg0->position);
        ml_vec3f_add(sp38, arg0->position);
        _sudeflect_entrypoint_2(sp44, sp38, 0xA);
    }
}
#endif

s32 func_80800684_chtrashcompactor(Actor *arg0, s32 arg1, s32 arg2) {
    Actor *other;

    switch (arg1) {
        case 0x3D:
            other = func_801084B0(0x3B5, &arg0);
            if (other != NULL) {
                func_80108944(other, arg0);
                other->position[1] += ((f32 *)arg0->actorData)[7];
                arg0->unk3C = other->unk0;
            }
            break;
        case 0x95:
            arg0->unk3C = NULL;
            func_80108B04(arg0, 0);
            if (!flag_getValue(0x1A0)) {
                event_sendToActorsOfType(0x3A7, 0xA, 0);
            }
            break;
        case 0xB:
            if (arg2 == 8) {
                arg0->unk64_19 = 0;
            }
            return 3;
        case 0x9F:
            if (arg0->unk64_19) {
                _capod_entrypoint_14();
                arg0->unk64_19 = 0;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void func_808007A4_chtrashcompactor(Actor *arg0) {
    _chswitch_entrypoint_7(arg0, 0x9F5);
    _chswitch_entrypoint_8(arg0, 0x200);
    _chswitch_entrypoint_9(arg0);
}

void func_808007DC_chtrashcompactor(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 7) {
        event_sendToActorsOfType(0x3B7, 7, 0);
    } else {
        _chswitch_entrypoint_10(arg0, arg1, arg2);
    }
}

void func_8080081C_chtrashcompactor(Actor *arg0) {
    s32 sp24[3];

    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 200.0f, 1, 0x9F5)) {
        _chdoormake_entrypoint_9(arg0, 0, 0, 0x10);
        _chdoormake_entrypoint_8(arg0, 0xC);
    }
    func_800C87DC(sp24);
    _subaddiefade_entrypoint_11(arg0, sp24);
}
