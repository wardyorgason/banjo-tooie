#include "common.h"

void _capod_entrypoint_2(Unk80132ED0 *, u32, s32);
void _capod_entrypoint_3(u32);
void _capod_entrypoint_6(Unk80132ED0 *, s32, s32);
void _capod_entrypoint_7(s32, s32);
void _capod_entrypoint_8(s32);
s32 _gcdialogcamera_entrypoint_0(s32, s32);
void _gcdialogcamera_entrypoint_3(f32*, f32);
void _gcdialogcamera_entrypoint_4(f32*);
void _gcdialogcamera_entrypoint_5(f32*);
void _gcdialogcamera_entrypoint_8(void);
void func_80018820(s32, f32, f32);
void flag_setValueTrue(s32);
s32 func_800E15CC(s32, f32, f32);
void actor_mark_delete(Actor*);
void* actor_getAdditionalMem(Actor*, u32);
s32 func_80101E14(Actor*, f32);
s32 func_80101E4C(Actor*, f32*);
void func_80102424(Actor*, s32);
void func_80105834(Actor*);
s32 func_80105A5C(Actor*);
void func_80105A9C(Actor*, f32);
s32 func_8010C500(Actor*);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
void _suexpression_entrypoint_10(u32*, Unk80132ED0*, u32);

extern ActorData D_80800620_chklungospiral;
ActorData* chklungospiral_entrypoint_0()
{
    return &D_80800620_chklungospiral;
}

void _subaddiemarker_entrypoint_1(Actor*, s32, s32, f32*, s32);
void _subaddieDll_entrypoint_2(Actor*, f32*);
void func_80105BAC(Actor *);
void func_80105230(Actor *, void *);
s32 func_80800430_chklungospiral(Actor *arg0);
void func_808002FC_chklungospiral(Actor *arg0, s32 arg1, s32 arg2);
void func_808003AC_chklungospiral(Actor *arg0, s32 arg1, s32 arg2);
void func_80800480_chklungospiral(Actor *arg0);
extern f32 D_808005F0_chklungospiral[];
extern s32 D_80800668_chklungospiral;
extern s32 D_80800674_chklungospiral;
extern f32 D_80800688_chklungospiral[];

void func_8080000C_chklungospiral(Actor *arg0) {
    f32 sp20[6];

    _subaddiemarker_entrypoint_1(arg0, 0x154, 0x33, sp20, 1);
    _subaddieDll_entrypoint_2(arg0, sp20);
    func_80105A9C(arg0, 300.0f);
    func_80105BAC(arg0);
}

void func_80800060_chklungospiral(Actor *arg0) {
    switch (arg0->unk70_10) {
        case 1:
            if (func_8010C500(arg0)) {
                func_80102424(arg0, 2);
                func_808003AC_chklungospiral(arg0, 0xF, 0x30);
            }
            break;
        case 2:
            func_80800480_chklungospiral(arg0);
            break;
        case 3:
            func_80105834(arg0);
            func_80105230(arg0, &D_80800668_chklungospiral);
            if (func_80105A5C(arg0)) {
                func_80800430_chklungospiral(arg0);
                actor_mark_delete(arg0);
                flag_setValueTrue(0x3C);
            }
            break;
    }
    if (actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/spiral/func_8080015C_chklungospiral.s")
#else
// NONMATCHING: arg0 kept on the stack instead of s0 (frame 32 vs 40), schedule, jtbl label
s32 func_808002A0_chklungospiral(Actor *arg0, s32 arg1, s32 arg2);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, s16, u32, f32*, u32);
s32 _suexpression_entrypoint_7(Actor*, u32, s16);
void _suexpression_entrypoint_8(Actor*, u32);
s32 func_801015D0(Actor*);
void func_800DF744(s32, s32);

s32 func_8080015C_chklungospiral(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0xB:
        if (arg2 == 0xF) {
            func_808002FC_chklungospiral(arg0, 3, 1);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1638, 0xE, NULL, 0xAB);
            return 4;
        }
        return 3;
    case 0x2E:
        func_808003AC_chklungospiral(arg0, 0x16, 0x30);
        func_80102424(arg0, 3);
        break;
    case 0x57:
        return func_808002A0_chklungospiral(arg0, arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 16);
    case 0x29:
        _suexpression_entrypoint_7(arg0, 1, 0xAB);
        break;
    case 0x2A:
        _suexpression_entrypoint_8(arg0, 1);
        break;
    case 0x1F:
        func_801015D0(arg0);
        func_800DF744(3, 0);
        break;
    case 0xC: case 0xD: case 0xE: case 0xF: case 0x10: case 0x11: case 0x12: case 0x13:
    case 0x14: case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1A: case 0x1B:
    case 0x1C: case 0x1D: case 0x1E: case 0x20: case 0x21: case 0x22: case 0x23: case 0x24:
    case 0x25: case 0x26: case 0x27: case 0x28: case 0x2B: case 0x2C: case 0x2D:
    default:
        return 0;
    }
    return 1;
}
#endif

s32 func_808002A0_chklungospiral(Actor *arg0, s32 arg1, s32 arg2) {
    if (_gcdialogcamera_entrypoint_0(arg1, arg2)) {
        if (arg0->unk6C_0 != 2) {
            func_808002FC_chklungospiral(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_808002FC_chklungospiral(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg0->unk6C_0) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0xC, 0);
        case 1:
            _capod_entrypoint_8(1);
            arg0->unk6C_0 = 2;
            _gcdialogcamera_entrypoint_3(D_808005F0_chklungospiral, arg0->scale);
            _gcdialogcamera_entrypoint_4(arg0->position);
            _gcdialogcamera_entrypoint_5(arg0->rotation);
            _gcdialogcamera_entrypoint_8();
        case 2:
            _capod_entrypoint_7(arg1, arg2);
            break;
    }
}

void func_808003AC_chklungospiral(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg0->unk6C_0) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0xC, arg2);
        case 2:
            arg0->unk6C_0 = 1;
        case 1:
            _capod_entrypoint_6(arg0->unk0, arg1, arg2);
            break;
    }
}

s32 func_80800430_chklungospiral(Actor *arg0) {
    if (arg0->unk6C_0) {
        _capod_entrypoint_3(0);
        arg0->unk6C_0 = 0;
        return 1;
    }
    return 0;
}

void func_80800480_chklungospiral(Actor *arg0) {
    if (arg0->unk7C_12) {
        if (func_80101E4C(arg0, D_80800688_chklungospiral)) {
            func_80018820(0, 0.8f, 0.3f);
            func_800E15CC(0, 5.0f, 0.7f);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800674_chklungospiral);
        } else if (func_80101E14(arg0, 0.7f)) {
            func_80018820(0, 1.0f, 0.4f);
            func_800E15CC(0, 10.0f, 0.8f);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800674_chklungospiral);
        }
    }
}
