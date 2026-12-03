#include "common.h"
#include "core2/1EA78C0.h"
#include "core2/1EAD060.h"
#include "core2/1ECE0B0.h"
#include "core2/1E82660.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"

/* prototypes for this unit's functions and the helpers they need */
void susubgame_entrypoint_5(s32, void *, s32, s32, s32);
s32 susubgame_entrypoint_6(s32, u8 *, s32, s32, s32);
void susubgame_entrypoint_7(s32, void *, void *, s32, s32);
void susubgame_entrypoint_8(s32, void *, s32, s32, s32);
s32 susubgame_entrypoint_10(s32, s32, s32, s32);
void func_80800814_susubgame(s32, void *, s32);
void _ncpod_entrypoint_12(s32, s32);
void _ncpod_entrypoint_16(s32, s32, s32, s32);
s32 _ncpod_entrypoint_20(s32, s32, s32, s32);
void _ncpod_entrypoint_21(s32, s32, s32);
void _ncpod_entrypoint_22(s32, s32, f32 *);
void _ncpod_entrypoint_23(s32, s32, f32 *);
void _ncpod_entrypoint_24(s32, s32, f32 *);
void _ncpod_entrypoint_32(s32, s32, s32, s32);
void func_8080078C_susubgame(s32, s32);
void func_800F5DC8(s32, f32 *);
void _gcdialogcamera_entrypoint_7(s32, f32 *);
s32 func_80110024(s32);
f32 func_8010CD50(Actor *, u32);
void func_800F497C(s32);
void func_800F49A8(s32, s32);
void func_800F4A58(s32, s32, f32);
void func_800F608C(s32, s32);
void func_800F8294(s32, f32 *);
void func_800F832C(s32, f32 *);
s32 _subaddiemarker_entrypoint_0(void *, s32, f32 *, s32);

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    s16 unk4;
    u8 pad6[2];
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
} SubGameState;

extern f32 D_80800970_susubgame[];

void susubgame_entrypoint_5(s32, void *, s32, s32, s32);
void susubgame_entrypoint_12(SubGameState *, f32 *);
s32 func_808008DC_susubgame(s32);
s32 func_800F6F00(s32);

void susubgame_entrypoint_0(s32 arg0, SubGameState *arg1, s32 arg2)
{
    arg1->unk0 = 0;
    arg1->unk2 = arg2;
    arg1->unk1 = 0;
    arg1->unk4 = 0x15;
    susubgame_entrypoint_12(arg1, D_80800970_susubgame);
}

void susubgame_entrypoint_1(s32 arg0, s16 *arg1, s32 arg2)
{
    arg1[2] = arg2;
}

u8 susubgame_entrypoint_2(s32 arg0, u8 *arg1)
{
    return arg1[0];
}

s32 susubgame_entrypoint_3(s32 arg0, u8 *arg1, s32 arg2, s32 arg3)
{
    if (_gcdialogcamera_entrypoint_0(arg2, arg3)) {
        if (arg1[0] != 2) {
            susubgame_entrypoint_5(arg0, arg1, 5, 1, 0);
        }
        return 2;
    }
    return 1;
}

s32 susubgame_entrypoint_4(s32 arg0, u8 *arg1)
{
    s32 i;

    if (arg1[0] != 0) {
        for (i = 0; i < 8; i++) {
            if (func_808008DC_susubgame(i)) {
                _ncpod_entrypoint_17(func_800A93E4(i), 0);
            }
        }
        arg1[0] = 0;
        if (arg1[1] != 0) {
            arg1[1] = 0;
            _glcutDll_entrypoint_17();
        }
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/bgame/susubgame_entrypoint_5.s")
#else
// NONMATCHING: the two stack vectors sit 0xC higher than the original's (sp+0x68/sp+0x5C vs sp+0x5C/sp+0x50)
void susubgame_entrypoint_5(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4)
{
    f32 sp5C[4];
    f32 sp50[3];
    s32 s3;
    s32 s0;
    s32 i;

    if (func_800D3948() != 0) {
        arg4 |= 4;
    }
    switch (*(u8 *)arg1) {
    case 0:
        func_80800814_susubgame(arg0, arg1, arg4);
        /* fallthrough */
    case 1:
    case 3:
        for (i = 0; i < 4; i++) {
            sp5C[i] = ((f32 *)arg1)[i + 2] * ((Actor *)arg0)->scale;
        }
        i = 0;
        do {
            if (func_808008DC_susubgame(i)) {
                s3 = func_800A93E4(i);
                s0 = func_80110024(func_800A93E4(i));
                _ncpod_entrypoint_12(s0, 1);
                _ncpod_entrypoint_22(s0, 0, sp5C);
                _ncpod_entrypoint_23(s0, 0, ((Actor *)arg0)->position);
                if (*(s16 *)((u8 *)arg1 + 2) & 1) {
                    ml_vec3f_assign_value(sp50, 0.0f, func_8010CD50((Actor *)arg0, i), 0.0f);
                    _ncpod_entrypoint_24(s0, 0, sp50);
                } else {
                    _ncpod_entrypoint_24(s0, 0, ((Actor *)arg0)->rotation);
                }
                func_8080078C_susubgame(s3, i);
            }
            i++;
        } while (i != 8);
        *(u8 *)arg1 = 2;
        /* fallthrough */
    case 2:
        i = 0;
        do {
            if (func_808008DC_susubgame(i)) {
                _ncpod_entrypoint_21(func_800A93E4(i), arg2, arg3);
            }
            i++;
        } while (i != 8);
        break;
    }
}

#endif

s32 susubgame_entrypoint_6(s32 arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4)
{
    if (arg4 == 0) {
        arg4 = *(s32 *)arg0;
    }
    switch (arg1[0]) {
    case 0:
        func_80800814_susubgame(arg0, arg1, arg3);
        /* fallthrough */
    case 2:
    case 3:
        arg1[0] = 1;
        /* fallthrough */
    case 1:
        return _ncpod_entrypoint_20(func_800A93E4(character_getActiveIndex()), arg4, arg2, arg3 | 0x800);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/bgame/susubgame_entrypoint_7.s")
#else
// NONMATCHING: pointer temp gets s2 and the flag gets s1 (original the other way round)
void susubgame_entrypoint_7(s32 arg0, void *arg1, void *arg2, s32 arg3, s32 arg4)
{
    u8 *p;
    s32 i;
    s32 sp;

    if (arg4 == 0) {
        arg4 = *(s32 *)arg0;
    }
    p = arg1;
    switch (p[0]) {
    case 0:
        func_80800814_susubgame(arg0, arg1, arg3);
        /* fallthrough */
    case 2:
    case 3:
        p[0] = 1;
        /* fallthrough */
    case 1:
        i = 0;
        do {
            if (func_808008DC_susubgame(i)) {
                sp = arg3 | 0x800;
                _ncpod_entrypoint_20(func_800A93E4(i), arg4, ((s32 *)arg2)[i], sp);
            }
            i++;
        } while (i < 8);
        break;
    }
}
#endif

void susubgame_entrypoint_8(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4)
{
    u8 *p;
    s32 i;
    s32 sp;

    if (arg4 == 0) {
        arg4 = *(s32 *)arg0;
    }
    p = arg1;
    switch (p[0]) {
    case 0:
        func_80800814_susubgame(arg0, arg1, arg3);
        /* fallthrough */
    case 1:
    case 2:
        p[0] = 3;
        /* fallthrough */
    case 3:
        i = 0;
        do {
            if (func_808008DC_susubgame(i)) {
                sp = arg3 | 0x800;
                _ncpod_entrypoint_32(func_800A93E4(i), arg4, arg2, sp);
            }
            i++;
        } while (i < 8);
        break;
    }
}

s32 susubgame_entrypoint_9(void)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (func_808008DC_susubgame(i)) {
            if (func_800F6F00(i) == 0) {
                return 0;
            }
        }
    }
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/bgame/susubgame_entrypoint_10.s")
#else
// NONMATCHING: both vector locals sit 4 bytes higher than the original (sp+0x3C/sp+0x2C vs sp+0x38/sp+0x24)
s32 susubgame_entrypoint_10(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    f32 sp48;
    f32 pad44;
    f32 sp38[3];
    s32 sp34;
    s32 pad30;
    f32 sp24[3];
    s32 s0;

    sp34 = (u32)func_800DA9E4(arg3, 1) < 1;
    s0 = character_getActiveIndex();
    if (!_subaddiemarker_entrypoint_0((void *)arg0, arg2, sp38, 1)) {
        return 0;
    }
    if (sp34) {
        func_800F608C(s0, arg1);
        func_800F497C(s0);
        func_800F49A8(s0, 1);
        func_800F49D4(s0, func_8010D5DC, *(s32 *)arg0);
        func_800F4A58(s0, sp38, 200.0f);
    } else {
        ml_vec3f_assign_value(sp24, 0.0f, sp48, 0.0f);
        func_800F608C(s0, arg1);
        func_800F8294(s0, sp38);
        func_800F832C(s0, sp24);
        func_800F497C(s0);
    }
    return sp34;
}
#endif

void susubgame_entrypoint_11(s32 arg0)
{
    if (func_800CEAA8(arg0)) {
        func_800CE88C(arg0, 0);
    }
}

void func_8080078C_susubgame(s32 arg0, s32 arg1)
{
    f32 sp3C[3];
    f32 sp30[3];
    s32 pad;
    f32 sp20[3];
    s32 temp;

    temp = func_80110024(func_800A93E4(arg1));
    character_getCoords(arg1, sp3C);
    func_800F5DC8(arg1, sp30);
    _ncpod_entrypoint_23(temp, 1, sp3C);
    _ncpod_entrypoint_24(temp, 1, sp30);
    _gcdialogcamera_entrypoint_7(arg1, sp20);
    _ncpod_entrypoint_22(temp, 1, sp20);
}

void func_80800814_susubgame(s32 arg0, void *arg1, s32 arg2)
{
    s32 i;
    u8 *p;

    p = arg1;
    for (i = 0; i < 8; i++) {
        if (func_808008DC_susubgame(i)) {
            _ncpod_entrypoint_16(func_800A93E4(i), *(s32 *)arg0, *(s16 *)(p + 4), arg2 | 0x800);
        }
    }
    if (arg2 & 0x800) {
        p[1] = 0;
    } else {
        p[1] = 1;
    }
    if (p[1]) {
        _glcutDll_entrypoint_6(map_getCurrent(), 0x79);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/bgame/func_808008DC_susubgame.s")
#else
// NONMATCHING: && result kept in a0 instead of t6/t7 (the delay-slot move to v0 is dropped)
s32 func_808008DC_susubgame(s32 arg0)
{
    if (func_800D3948()) {
        return func_800F6438(arg0) && func_800A9420(arg0);
    }
    return character_getActiveIndex() == arg0;
}
#endif

void susubgame_entrypoint_12(SubGameState *arg0, f32 *arg1)
{
    arg0->unk8 = arg1[0];
    arg0->unkC = arg1[1];
    arg0->unk10 = arg1[2];
    arg0->unk14 = arg1[3];
}
