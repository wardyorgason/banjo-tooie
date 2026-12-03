#include "common.h"
#include "core2/1ED8C80.h"
#include "core2/1EDED00.h"
#include "core2/1EB3750.h"
#include "core2/1EDB4D0.h"
#include "core2/1EC3810.h"
#include "gl/cutDll.h"
#include "ca/pod.h"
#include "su/baddieDll.h"
#include "su/baddiedialog.h"

void _capod_entrypoint_22(void);
void _suexpression_entrypoint_8(Actor*, u32);
s32 func_80105494(Actor*);
void func_808003BC_chbabydino(Actor*, s32, s32);
s32 func_808005F0_chbabydino(Actor*, s32);
void func_80105A9C(Actor*, f32);
s32 _subaddiedialog_entrypoint_8(Actor*, f32*, s32, s32, s32);
void _capod_entrypoint_21(Unk80132ED0*, u32, u8, s32);
void func_800F82D4(s32, s32);
int func_800DB9B0(void);
u32 character_getActiveIndex(void);
extern s32 D_808007D4_chbabydino;
extern s32 D_80800700_chbabydino;

extern ActorData D_80800770_chbabydino;
ActorData* chbabydino_entrypoint_0()
{
    return &D_80800770_chbabydino;
}
void func_8080000C_chbabydino(Actor* arg0) {
    MapId map = map_getCurrent();

    if (func_80105494(arg0)) {
        func_80105A9C(arg0, 500.0f);
    }
    switch (map) {
        case MAP_EA_WW_CAVE_OF_HORRORS:
            if (flag_getValue(0x98)) {
                arg0->unk64_20 = 1;
            }
            if (flag_getValue(0x8A) || flag_getValue(0x588)) {
                actor_mark_delete(arg0);
            } else {
                func_80102424(arg0, 2);
            }
            break;
        case MAP_EC_WW_TRAIN_STATION:
            if (_glcutDll_entrypoint_19(0x1F) == 0) {
                actor_mark_delete(arg0);
            }
            break;
        case MAP_121_INSIDE_CHUFFY_WAGON:
            if (flag_getValue(0x588)) {
                func_80102424(arg0, 5);
            } else {
                actor_mark_delete(arg0);
            }
            break;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/babydino/func_8080011C_chbabydino.s")

void func_8080028C_chbabydino(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/babydino/func_808002AC_chbabydino.s")

void func_808003BC_chbabydino(Actor* arg0, s32 arg1, s32 arg2) {
    s32 var1;

    if (arg0->unk64_19) {
        _capod_entrypoint_22();
        arg0->unk64_19 = 0;
    }
    if (arg1 == 0x107E) {
        return;
    }
    if (arg1 == 0x1080) {
        return;
    }
    var1 = flag_getValue(0x588) ? 5 : 2;
    func_80102424(arg0, var1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/babydino/func_80800448_chbabydino.s")
#else
// NONMATCHING: original uses branch-likely (beqzl/bltzl/bnezl) where this gives plain branches
void func_80800448_chbabydino(Actor* arg0) {
    s32 var = 0;

    if (flag_getValue(0x98) && !arg0->unk64_20) {
        if (func_800DB9B0() == 0) {
            flag_setValueTrue(0x89);
            arg0->unk64_20 = 1;
            func_800F82D4(character_getActiveIndex(), 0);
            if (flag_getValue(0x4EE)) {
                func_80102424(arg0, 3);
                _subaddieDll_entrypoint_4(arg0, 1);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x107E, 0xC, 0, 0x39);
                _capod_entrypoint_13(arg0->unk0, 0, 3, 0x31);
            } else {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x107F, 0xE, 0, 0x39);
                func_80102424(arg0, 1);
                var = 1;
            }
        } else {
            var = _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_808007D4_chbabydino, (s32)&D_80800700_chbabydino, 5);
        }
        if (var != 0) {
            _capod_entrypoint_21(arg0->unk0, 0, 0xB, 0);
            arg0->unk64_19 = 1;
        }
    }
}
#endif

s32 func_808005A0_chbabydino(Actor* arg0, s32 arg1) {
    func_80105834(arg0);
    if (func_80105A5C(arg0)) {
        if (arg1 != 0) {
            actor_mark_delete(arg0);
        }
        return 0;
    }
    return 1;
}

s32 func_808005F0_chbabydino(Actor* arg0, s32 arg1) {
    switch (map_getCurrent()) {
        case MAP_EA_WW_CAVE_OF_HORRORS:
            if (_glcutDll_entrypoint_19(0x1F) != 0) {
                func_80102424(arg0, 3);
                _subaddieDll_entrypoint_4(arg0, 1);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1080, 0xC, 0, 0x39);
                _capod_entrypoint_13(arg0->unk0, 0, 3, 0x2821);
                return 1;
            }
            break;
        case MAP_EC_WW_TRAIN_STATION:
            if (_glcutDll_entrypoint_19(0x1F) != 0) {
                func_80102424(arg0, 4);
                _subaddieDll_entrypoint_4(arg0, 1);
                _capod_entrypoint_13(arg0->unk0, 0, 7, 0x2821);
                return 1;
            }
            break;
    }
    return 0;
}
