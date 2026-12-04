#include "common.h"
#include "ca/pod.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EC3810.h"
#include "core2/1ED8C80.h"
#include "core2/1EDC070.h"
#include "core2/1EE1510.h"
#include "gl/cutDll.h"
#include "su/baddieDll.h"
#include "su/baddiedialog.h"

void func_80102B6C(Actor*, f32);
void func_800C31DC(u8, f32);
u8 func_800C4350(u8, f32*, s16*);
void func_8080000C_chflysaucercrate(Actor*, s32);

extern s16 D_80800DD0_chflysaucercrate[];

extern ActorData D_80800D78_chflysaucercrate;
ActorData* chflysaucercrate_entrypoint_0()
{
    return &D_80800D78_chflysaucercrate;
}
extern s32 D_80800CF0_chflysaucercrate[];
void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);

void func_8080000C_chflysaucercrate(Actor* arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
    case 4:
        _subaddieDll_entrypoint_4(arg0, 0);
        break;
    case 3:
        flag_setValueTrue(0x91);
        break;
    case 5:
        flag_setValueTrue(0x93);
        _capod_entrypoint_13(arg0->unk0, 0, 4, 0x2810);
        break;
    case 7:
        arg0->unk54 = 0.0f;
        arg0->unk50 = 0.0f;
        break;
    case 8:
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800CF0_chflysaucercrate);
        flag_setValueTrue(0x94);
        func_80108B04(arg0, 0);
        break;
    case 6:
        break;
    }
}

extern void _gcdialogcamera_entrypoint_3(f32*, s32);
extern f32 D_80800DC0_chflysaucercrate[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucercrate/func_808000E4_chflysaucercrate.s")
#else
// NONMATCHING: jump table label (.rodata), li v0,1 scheduling and shared return tail
s32 func_808000E4_chflysaucercrate(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0xB:
        switch (arg2) {
        case 6:
            if (flag_getValue(0x80) != 0) {
                _capod_entrypoint_14();
                func_8080000C_chflysaucercrate(arg0, 2);
                _subaddieDll_entrypoint_4(arg0, 1);
                if (flag_getValue(0xB3) != 0) {
                    _glcutDll_entrypoint_6(0xCA, 0x17);
                    _capod_entrypoint_13(arg0->unk0, 0, 2, 0x2810);
                    return 4;
                }
                _capod_entrypoint_13(arg0->unk0, 0, 0, 0x2010);
                return 4;
            }
            return 3;
        case 12:
            if (_glcutDll_entrypoint_19(0x23) != 0) {
                _glcutDll_entrypoint_17();
            }
            func_8080000C_chflysaucercrate(arg0, 9);
            return 3;
        case 4:
            _glcutDll_entrypoint_17();
            return 3;
        case 2:
            _glcutDll_entrypoint_6(0xD6, 0x23);
        case 0:
        case 1:
        case 3:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        default:
            return 3;
        }
    case 0x2E:
        *(u8*)((u8*)arg0 + 0x74) &= 0xFFBF;
        return 1;
    case 0x3D:
        if (arg2 == 1) {
            actor_mark_delete(arg0);
        }
        func_801084B0(0x2A2, &arg0);
        return 1;
    case 0x52:
        _gcdialogcamera_entrypoint_3(D_80800DC0_chflysaucercrate, *(s32*)((u8*)arg0 + 0x38));
        return 1;
    default:
        return 0;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucercrate/func_8080028C_chflysaucercrate.s")
#else
// NONMATCHING: only register numbers differ in the trailing flag update
void func_8080028C_chflysaucercrate(Actor* arg0, s32 arg1, s32 arg2)
{
    u8 flags;

    arg2 |= 4;
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, 0x41);
    flags = *(u8*)((u8*)arg0 + 0x74);
    *(u8*)((u8*)arg0 + 0x74) = flags | 0x40;
}
#endif

void func_808002D8_chflysaucercrate(Actor* arg0, f32 arg1)
{
    if (arg0->unk5F == 0) {
        arg0->unk5F = func_800C4350(0, arg0->position, D_80800DD0_chflysaucercrate);
    } else {
        func_800C31DC(arg0->unk5F, arg1);
        func_800C4350(arg0->unk5F, arg0->position, NULL);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucercrate/func_80800348_chflysaucercrate.s")

void func_80800904_chflysaucercrate(Actor* arg0)
{
    if (rand_f() < 0.2f) {
        arg0->unk50 = rand_fBounded(-10.0f, 10.0f);
    }
    func_80102B6C(arg0, 1.0f);
    if (rand_f() < 0.2f) {
        arg0->unk54 = rand_fBounded(-10.0f, 10.0f);
    }
    func_80102B2C(arg0, 1.0f);
    if (*(f32*)((u8*)arg0 + 0x4C) < 10.0f) {
        *(f32*)((u8*)arg0 + 0x4C) = rand_fBounded(0.0f, 2.0f) + *(f32*)((u8*)arg0 + 0x4C);
    }
    if (-10.0f < *(f32*)((u8*)arg0 + 0x4C)) {
        *(f32*)((u8*)arg0 + 0x4C) = rand_fBounded(-2.0f, 0.0f) + *(f32*)((u8*)arg0 + 0x4C);
    }
}

void func_80800A2C_chflysaucercrate(Actor* arg0)
{
    func_80102B2C(arg0, 4.0f);
    func_80102B6C(arg0, 4.0f);
    if (*(f32*)((u8*)arg0 + 0x4C) != 0.0f) {
        *(f32*)((u8*)arg0 + 0x4C) = *(f32*)((u8*)arg0 + 0x4C) * 0.8f;
    }
}

void func_80800A88_chflysaucercrate(Actor* arg0)
{
    arg0->scale = 1.25f;
    switch (map_getCurrent()) {
    case 0xCA:
        if (flag_getValue(0x93) != 0) {
            actor_mark_delete(arg0);
        } else if (flag_getValue(0x91) != 0) {
            arg0->position[0] = 4750.0f;
            arg0->position[1] = 525.0f;
            if (flag_getValue(0xB3) != 0) {
                func_8080000C_chflysaucercrate(arg0, 5);
            } else {
                func_8080000C_chflysaucercrate(arg0, 4);
            }
        }
        break;
    case 0xD6:
        if (flag_getValue(0x94) != 0) {
            actor_mark_delete(arg0);
            *(u8*)((u8*)arg0 + 0x65) &= 0xFFFE;
        } else if (_glcutDll_entrypoint_19(0x23) || flag_getValue(0x93)) {
            arg0->position[0] = -7800.0f;
            arg0->position[1] = 1600.0f;
            arg0->position[2] = -4500.0f;
            _subaddieDll_entrypoint_4(arg0, 1);
            func_8080000C_chflysaucercrate(arg0, 6);
            if (_glcutDll_entrypoint_19(0x23)) {
                _capod_entrypoint_13(arg0->unk0, 0, 0xC, 0x2810);
            } else {
                _capod_entrypoint_13(arg0->unk0, 0, 0xC, 0x2010);
            }
        } else {
            actor_mark_delete(arg0);
        }
        break;
    }
}