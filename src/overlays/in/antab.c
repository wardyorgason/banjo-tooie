#include "common.h"
#include "core2/1EB5980.h"
#include "core2/1EDFED0.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} InAntabEntry;

extern InAntabEntry *D_80806D5C_inantab[];
void func_80101CDC(Actor *, f32);

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ void *unk10;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
} InAntabSfx;

extern InAntabSfx D_80806E30_inantab[];
void func_800E13F0(s32 arg0, f32 arg1);
void func_800E1410(s32 arg0, f32 arg1, f32 arg2);
void func_800E144C(s32 arg0, f32 arg1);
s32 func_800E1540(s32);
s32 func_800E1664(s32 arg0, f32 arg1, f32 arg2, f32 *arg3, void *arg4, s16 arg5);

void func_800BFCD0(s32 arg0, s32 arg1);
extern void _inantab_entrypoint_0(void);
extern void _inantab_entrypoint_3(void);
extern void _indrv_audio_entrypoint_0(void);
extern void _indrv_fx_entrypoint_0(void);
extern void _indrv_lights_entrypoint_0(void);
void _anseq_entrypoint_2(s32 arg0, f32 duration, void *func_ptr, s32 arg3, s32 arg4);
void _anseq_entrypoint_3(s32 arg0, f32 duration, void *func_ptr, s32 arg3, s32 arg4, s32 arg5);
void _chanim_entrypoint_4(s32 arg0, f32 scale, s32 arg2, s32 arg3, s32 arg4);
extern f32 D_80806F80_inantab[];
extern f32 D_80806F8C_inantab[];
extern f32 D_80806F98_inantab[];
extern f32 D_80806FA4_inantab[];
extern f32 D_80806FB0_inantab[];
extern f32 D_80806FD8_inantab[];
extern f32 D_80806FE0_inantab[];
extern f32 D_80807038_inantab[];
extern f32 D_80807040_inantab[];
extern f32 D_8080704C_inantab[];
extern f32 D_80807058_inantab[];
extern f32 D_80807064_inantab[];
extern f32 D_80807070_inantab[];
extern f32 D_8080707C_inantab[];
extern f32 D_80807088_inantab[];
extern f32 D_80807094_inantab[];
extern f32 D_808070A0_inantab[];
extern f32 D_808070C8_inantab[];
extern f32 D_808070D0_inantab[];
extern f32 D_808070D4_inantab[];
extern f32 D_808070F8_inantab[];
extern f32 D_80807120_inantab[];
extern f32 D_80807144_inantab[];
extern f32 D_8080716C_inantab[];
extern f32 D_80807190_inantab[];
extern f32 D_808071B8_inantab[];
extern f32 D_808071C0_inantab[];
extern f32 D_808071C8_inantab[];
extern f32 D_80807238_inantab[];
extern f32 D_80807248_inantab[];
extern f32 D_80807250_inantab[];
extern f32 D_80807260_inantab[];
extern f32 D_8080726C_inantab[];
extern f32 D_80807274_inantab[];
extern f32 D_80807280_inantab[];
extern f32 D_8080728C_inantab[];
extern f32 D_80807298_inantab[];
extern f32 D_808072A4_inantab[];
extern f32 D_808072B0_inantab[];
extern f32 D_808072D8_inantab[];
extern f32 D_808072E0_inantab[];
extern f32 D_8080730C_inantab[];
extern f32 D_80807354_inantab[];
extern f32 D_808073A8_inantab[];
extern f32 D_80807458_inantab[];
extern f32 D_808074AC_inantab[];
extern f32 D_808074DC_inantab[];
extern f32 D_808074E8_inantab[];
extern f32 D_80807534_inantab[];
extern f32 D_8080755C_inantab[];
extern f32 D_80807560_inantab[];
extern f32 D_8080756C_inantab[];
extern f32 D_80807578_inantab[];
extern f32 D_80807584_inantab[];
extern f32 D_80807590_inantab[];
extern f32 D_808075B8_inantab[];
extern f32 D_808075C0_inantab[];
extern f32 D_808075CC_inantab[];
extern f32 D_808075F0_inantab[];
extern f32 D_80807614_inantab[];
extern f32 D_80807618_inantab[];
extern f32 D_8080761C_inantab[];
extern f32 D_80807640_inantab[];
extern f32 D_80807664_inantab[];
extern f32 D_80807684_inantab[];

void inantab_entrypoint_0()
{
    func_800BF744();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/in/antab/func_80800020_inantab.s")
#else
// NONMATCHING: IDO skips global optimisation for a function this size without -Olimit (the original was optimised), so args and the loop pointer live in stack slots instead of s-registers (frame 0x28 vs 0x3C8), 0.0f/float constants are rematerialised (li/lui+ori instead of f20 and R_ loads), loops end in bne instead of bnel, jtbl vs .rodata label; every call, argument, loop range and return value is the same (checked event by event)
s32 func_80800020_inantab(s32 arg0, s32 arg1, s32 arg2)
{
    f32 *p;

    switch (arg0) {
    case 0x1:
        p = D_80806F80_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 1, 1); } while (++p != D_80806F8C_inantab);
        p = D_80806F8C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 1, 0); } while (++p != D_80806F98_inantab);
        p = D_80806F80_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 2, 1); } while (++p != D_80806F8C_inantab);
        p = D_80806F8C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 2, 0); } while (++p != D_80806F98_inantab);
        p = D_80806F80_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 3, 1); } while (++p != D_80806F8C_inantab);
        p = D_80806F8C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 3, 0); } while (++p != D_80806F98_inantab);
        p = D_80806F98_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 4, 1); } while (++p != D_80806FA4_inantab);
        p = D_80806FA4_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 4, 0); } while (++p != D_80806FB0_inantab);
        p = D_80806F98_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 5, 1); } while (++p != D_80806FA4_inantab);
        p = D_80806FA4_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 5, 0); } while (++p != D_80806FB0_inantab);
        p = D_80806F98_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 6, 1); } while (++p != D_80806FA4_inantab);
        p = D_80806FA4_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 6, 0); } while (++p != D_80806FB0_inantab);
        p = D_80806F80_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x10000, 0x7CCBFF00, 0); } while (++p != D_80806F8C_inantab);
        p = D_80806F8C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x10000, 0x6D87FF00, 0x19); } while (++p != D_80806F98_inantab);
        p = D_80806F98_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x10000, 0x7CCBFF00, 0); } while (++p != D_80806FA4_inantab);
        p = D_80806FA4_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x10000, 0x6D87FF00, 0x19); } while (++p != D_80806FB0_inantab);
        p = D_80806F80_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x20000, 0x7CCBFF00, 0); } while (++p != D_80806F8C_inantab);
        p = D_80806F8C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x20000, 0, 0x19); } while (++p != D_80806F98_inantab);
        p = D_80806F98_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x20000, 0x7CCBFF00, 0); } while (++p != D_80806FA4_inantab);
        p = D_80806FA4_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x20000, 0, 0x19); } while (++p != D_80806FB0_inantab);
        p = D_80806F80_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x30000, 0x7CCBFF00, 0); } while (++p != D_80806F8C_inantab);
        p = D_80806F8C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x30000, 0, 0x19); } while (++p != D_80806F98_inantab);
        p = D_80806F98_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x30000, 0x7CCBFF00, 0); } while (++p != D_80806FA4_inantab);
        p = D_80806FA4_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x30000, 0, 0x19); } while (++p != D_80806FB0_inantab);
        p = D_80806F80_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x40000, 0x7CCBFF00, 0); } while (++p != D_80806F8C_inantab);
        p = D_80806F8C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x40000, 0, 0x19); } while (++p != D_80806F98_inantab);
        p = D_80806F98_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x40000, 0x7CCBFF00, 0); } while (++p != D_80806FA4_inantab);
        p = D_80806FA4_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x40000, 0, 0x19); } while (++p != D_80806FB0_inantab);
        p = D_80806F80_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x70000, 0x7CCBFF00, 0); } while (++p != D_80806F8C_inantab);
        p = D_80806F8C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x70000, 0, 0x19); } while (++p != D_80806F98_inantab);
        p = D_80806F98_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x70000, 0x7CCBFF00, 0); } while (++p != D_80806FA4_inantab);
        p = D_80806FA4_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x70000, 0, 0x19); } while (++p != D_80806FB0_inantab);
        p = D_80806FD8_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_audio_entrypoint_0, arg2, 1, -0x2); } while (++p != D_80806FE0_inantab);
        return 1;
    case 0x2B:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 7, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 8, 0);
        return 1;
    case 0x2C:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 7, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 8, 0);
        return 1;
    case 0x2D:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 7, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 8, 0);
        return 1;
    case 0x2E:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 7, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 8, 0);
        return 1;
    case 0x2F:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 7, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 8, 0);
        return 1;
    case 0x30:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 1);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 7, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 8, 1);
        return 1;
    case 0x31:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 1);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 7, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 8, 1);
        return 1;
    case 0x32:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 1);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 7, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 8, 1);
        return 1;
    case 0x33:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 1);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 7, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 8, 1);
        return 1;
    case 0x5A:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 7, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 8, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 9, 1);
        _chanim_entrypoint_4(arg1, 0.98f, arg2, 9, 0);
        return 1;
    case 0x5B:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 7, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 8, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 9, 0);
        return 1;
    case 0x7:
        p = D_80807038_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_audio_entrypoint_0, arg2, 2, -0x2); } while (++p != D_80807040_inantab);
        return 1;
    case 0x8:
        p = D_80807040_inantab;
        do { _chanim_entrypoint_4(arg1, *p, arg2, 1, 1); } while (++p != D_8080704C_inantab);
        p = D_8080704C_inantab;
        do { _chanim_entrypoint_4(arg1, *p, arg2, 1, 0); } while (++p != D_80807058_inantab);
        p = D_80807058_inantab;
        do { _chanim_entrypoint_4(arg1, *p, arg2, 1, 1); } while (++p != D_80807064_inantab);
        p = D_80807064_inantab;
        do { _chanim_entrypoint_4(arg1, *p, arg2, 1, 0); } while (++p != D_80807070_inantab);
        return 1;
    case 0x9:
        p = D_80807070_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 1, 1); } while (++p != D_8080707C_inantab);
        p = D_8080707C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 1, 0); } while (++p != D_80807088_inantab);
        p = D_80807070_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 2, 1); } while (++p != D_8080707C_inantab);
        p = D_8080707C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 2, 0); } while (++p != D_80807088_inantab);
        p = D_80807070_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 3, 1); } while (++p != D_8080707C_inantab);
        p = D_8080707C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 3, 0); } while (++p != D_80807088_inantab);
        p = D_80807070_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 4, 1); } while (++p != D_8080707C_inantab);
        p = D_8080707C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 4, 0); } while (++p != D_80807088_inantab);
        p = D_80807070_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 5, 1); } while (++p != D_8080707C_inantab);
        p = D_8080707C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 5, 0); } while (++p != D_80807088_inantab);
        p = D_80807070_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 6, 1); } while (++p != D_8080707C_inantab);
        p = D_8080707C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 6, 0); } while (++p != D_80807088_inantab);
        p = D_80807088_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 1, 1); } while (++p != D_80807094_inantab);
        p = D_80807094_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 1, 0); } while (++p != D_808070A0_inantab);
        p = D_80807088_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 2, 1); } while (++p != D_80807094_inantab);
        p = D_80807094_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 2, 0); } while (++p != D_808070A0_inantab);
        p = D_80807088_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 3, 1); } while (++p != D_80807094_inantab);
        p = D_80807094_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 3, 0); } while (++p != D_808070A0_inantab);
        p = D_80807088_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 4, 1); } while (++p != D_80807094_inantab);
        p = D_80807094_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 4, 0); } while (++p != D_808070A0_inantab);
        p = D_80807088_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 5, 1); } while (++p != D_80807094_inantab);
        p = D_80807094_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 5, 0); } while (++p != D_808070A0_inantab);
        p = D_80807088_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 6, 1); } while (++p != D_80807094_inantab);
        p = D_80807094_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 6, 0); } while (++p != D_808070A0_inantab);
        p = D_80807070_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x10000, -0x6A500100, 0); } while (++p != D_8080707C_inantab);
        p = D_8080707C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x10000, 0x6D87FF00, 0x19); } while (++p != D_80807088_inantab);
        p = D_80807088_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x10000, -0x6A500100, 0); } while (++p != D_80807094_inantab);
        p = D_80807094_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x10000, 0x6D87FF00, 0x19); } while (++p != D_808070A0_inantab);
        p = D_80807070_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x20000, -0x6A500100, 0); } while (++p != D_8080707C_inantab);
        p = D_8080707C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x20000, 0x6D87FF00, 0x19); } while (++p != D_80807088_inantab);
        p = D_80807088_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x20000, -0x6A500100, 0); } while (++p != D_80807094_inantab);
        p = D_80807094_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x20000, 0x6D87FF00, 0x19); } while (++p != D_808070A0_inantab);
        p = D_80807070_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x30000, -0x6A500100, 0); } while (++p != D_8080707C_inantab);
        p = D_8080707C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x30000, 0x6D87FF00, 0x19); } while (++p != D_80807088_inantab);
        p = D_80807088_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x30000, -0x51340100, 0); } while (++p != D_80807094_inantab);
        p = D_80807094_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x30000, 0x6D87FF00, 0x19); } while (++p != D_808070A0_inantab);
        p = D_80807070_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x40000, -0x6A500100, 0); } while (++p != D_8080707C_inantab);
        p = D_8080707C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x40000, 0x6D87FF00, 0x19); } while (++p != D_80807088_inantab);
        p = D_80807088_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x40000, 0x7CCBFF00, 0); } while (++p != D_80807094_inantab);
        p = D_80807094_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x40000, 0x6D87FF00, 0x19); } while (++p != D_808070A0_inantab);
        p = D_80807070_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x50000, -0x6A500100, 0); } while (++p != D_8080707C_inantab);
        p = D_8080707C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x50000, 0x6D87FF00, 0x19); } while (++p != D_80807088_inantab);
        p = D_80807088_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x50000, 0x7CCBFF00, 0); } while (++p != D_80807094_inantab);
        p = D_80807094_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x50000, 0x6D87FF00, 0x19); } while (++p != D_808070A0_inantab);
        p = D_80807070_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x70000, -0x6A500100, 0); } while (++p != D_8080707C_inantab);
        p = D_8080707C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x70000, 0x6D87FF00, 0x19); } while (++p != D_80807088_inantab);
        p = D_80807088_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x70000, -0x6A500100, 0); } while (++p != D_80807094_inantab);
        p = D_80807094_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x70000, 0x6D87FF00, 0x19); } while (++p != D_808070A0_inantab);
        p = D_80807070_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x80000, -0x6A500100, 0); } while (++p != D_8080707C_inantab);
        p = D_8080707C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x80000, 0x6D87FF00, 0x19); } while (++p != D_80807088_inantab);
        p = D_80807088_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x80000, -0x6A500100, 0); } while (++p != D_80807094_inantab);
        p = D_80807094_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x80000, 0x6D87FF00, 0x19); } while (++p != D_808070A0_inantab);
        p = D_808070C8_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_audio_entrypoint_0, arg2, 1, -0x2); } while (++p != D_808070D0_inantab);
        return 1;
    case 0xA:
        p = D_808070D0_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x60000, 0xFF0000, 0x100); } while (++p != D_808070D4_inantab);
        return 1;
    case 0x19:
        _anseq_entrypoint_3(arg1, 0.01f, _inantab_entrypoint_3, arg2, 6, -0x1);
        return 1;
    case 0xB:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 9, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 0xA, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 0xB, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 5, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 6, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 7, 0);
        return 1;
    case 0x34:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 9, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 0xA, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 0xB, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 5, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 6, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 7, 0);
        return 1;
    case 0x35:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 9, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 0xA, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 0xB, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 5, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 6, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 7, 0);
        return 1;
    case 0x38:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 9, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 0xA, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 0xB, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 5, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 6, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 7, 0);
        return 1;
    case 0x36:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 9, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 0xA, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 0xB, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 5, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 6, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 7, 0);
        return 1;
    case 0x62:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 4, 1);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 9, 1);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 0xA, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 0xB, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 6, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 7, 1);
        return 1;
    case 0x6A:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 5, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 6, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 7, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 0x32, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 0x33, 1);
        return 1;
    case 0x6B:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 9, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 0xA, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 0xB, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 5, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 6, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 7, 0);
        return 1;
    case 0xC:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 5, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 6, 0);
        return 1;
    case 0x5C:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 5, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 6, 0);
        return 1;
    case 0x5D:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 5, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 6, 0);
        p = D_808070D4_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0x17, 6); } while (++p != D_808070F8_inantab);
        p = D_808070F8_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0x17, 6); } while (++p != D_80807120_inantab);
        _anseq_entrypoint_3(arg1, 0.9152f, _inantab_entrypoint_3, arg2, 3, -0x1);
        return 1;
    case 0x1D:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 5, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 6, 0);
        p = D_80807120_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xD, 5); } while (++p != D_80807144_inantab);
        p = D_80807120_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xD, 6); } while (++p != D_80807144_inantab);
        p = D_80807144_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xD, 5); } while (++p != D_8080716C_inantab);
        p = D_80807144_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xD, 6); } while (++p != D_8080716C_inantab);
        return 1;
    case 0x1E:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 5, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 6, 0);
        p = D_8080716C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xD, 5); } while (++p != D_80807190_inantab);
        p = D_8080716C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xD, 6); } while (++p != D_80807190_inantab);
        p = D_80807190_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xD, 5); } while (++p != D_808071B8_inantab);
        p = D_80807190_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xD, 6); } while (++p != D_808071B8_inantab);
        return 1;
    case 0x56:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 2);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 5, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 6, 0);
        return 1;
    case 0x59:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 5, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 6, 0);
        _chanim_entrypoint_4(arg1, 0.08f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.97f, arg2, 3, 0);
        return 1;
    case 0x57:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 6, 1);
        return 1;
    case 0x64:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 6, 1);
        p = D_808071B8_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0x19, 4); } while (++p != D_808071C0_inantab);
        return 1;
    case 0x4A:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 1, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 2, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 5, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 6, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 7, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 8, 0);
        return 1;
    case 0x4B:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 1, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 2, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 1);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 6, 1);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 7, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 8, 1);
        return 1;
    case 0x53:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 2);
        return 1;
    case 0x65:
        p = D_808071C0_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0x19, 4); } while (++p != D_808071C8_inantab);
        return 1;
    case 0x66:
        _anseq_entrypoint_2(arg1, 0.66f, _inantab_entrypoint_0, 4, 1);
        _anseq_entrypoint_2(arg1, 0.66f, _inantab_entrypoint_0, 3, 0);
        return 1;
    case 0xD:
        p = D_808071C8_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 1, 4); } while (++p != D_80807238_inantab);
        p = D_808071C8_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 1, 0xD); } while (++p != D_80807238_inantab);
        p = D_808071C8_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 3, 5); } while (++p != D_80807238_inantab);
        p = D_80807238_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 2, 7); } while (++p != D_80807248_inantab);
        p = D_80807248_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 2, 8); } while (++p != D_80807250_inantab);
        p = D_80807250_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 2, 9); } while (++p != D_80807260_inantab);
        p = D_80807260_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 2, 0xA); } while (++p != D_8080726C_inantab);
        p = D_8080726C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 2, 0xB); } while (++p != D_80807274_inantab);
        p = D_80807274_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 2, 0xC); } while (++p != D_80807280_inantab);
        return 1;
    case 0xE:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 1);
        return 1;
    case 0x60:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 0);
        return 1;
    case 0x63:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 0);
        _anseq_entrypoint_3(arg1, 0.001f, _inantab_entrypoint_3, arg2, 1, -0x1);
        return 1;
    case 0xF:
        p = D_80807280_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 1, 1); } while (++p != D_8080728C_inantab);
        p = D_8080728C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 1, 0); } while (++p != D_80807298_inantab);
        p = D_80807280_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 2, 1); } while (++p != D_8080728C_inantab);
        p = D_8080728C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 2, 0); } while (++p != D_80807298_inantab);
        p = D_80807280_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 3, 1); } while (++p != D_8080728C_inantab);
        p = D_8080728C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 3, 0); } while (++p != D_80807298_inantab);
        p = D_80807280_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 4, 1); } while (++p != D_8080728C_inantab);
        p = D_8080728C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 4, 0); } while (++p != D_80807298_inantab);
        p = D_80807280_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 5, 1); } while (++p != D_8080728C_inantab);
        p = D_8080728C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 5, 0); } while (++p != D_80807298_inantab);
        p = D_80807280_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 6, 1); } while (++p != D_8080728C_inantab);
        p = D_8080728C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 6, 0); } while (++p != D_80807298_inantab);
        p = D_80807298_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 1, 1); } while (++p != D_808072A4_inantab);
        p = D_808072A4_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 1, 0); } while (++p != D_808072B0_inantab);
        p = D_80807298_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 2, 1); } while (++p != D_808072A4_inantab);
        p = D_808072A4_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 2, 0); } while (++p != D_808072B0_inantab);
        p = D_80807298_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 3, 1); } while (++p != D_808072A4_inantab);
        p = D_808072A4_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 3, 0); } while (++p != D_808072B0_inantab);
        p = D_80807298_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 4, 1); } while (++p != D_808072A4_inantab);
        p = D_808072A4_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 4, 0); } while (++p != D_808072B0_inantab);
        p = D_80807298_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 5, 1); } while (++p != D_808072A4_inantab);
        p = D_808072A4_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 5, 0); } while (++p != D_808072B0_inantab);
        p = D_80807298_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 6, 1); } while (++p != D_808072A4_inantab);
        p = D_808072A4_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 6, 0); } while (++p != D_808072B0_inantab);
        p = D_80807280_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x20000, -0x6A500100, 0); } while (++p != D_8080728C_inantab);
        p = D_8080728C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x20000, 0x6D87FF00, 0x19); } while (++p != D_80807298_inantab);
        p = D_80807298_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x20000, -0x6A500100, 0); } while (++p != D_808072A4_inantab);
        p = D_808072A4_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x20000, 0x6D87FF00, 0x19); } while (++p != D_808072B0_inantab);
        p = D_80807280_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x40000, -0x6A500100, 0); } while (++p != D_8080728C_inantab);
        p = D_8080728C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x40000, 0x6D87FF00, 0x19); } while (++p != D_80807298_inantab);
        p = D_80807298_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x40000, 0x7CCBFF00, 0); } while (++p != D_808072A4_inantab);
        p = D_808072A4_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x40000, 0x6D87FF00, 0x19); } while (++p != D_808072B0_inantab);
        p = D_80807280_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x50000, -0x6A500100, 0); } while (++p != D_8080728C_inantab);
        p = D_8080728C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x50000, 0x6D87FF00, 0x19); } while (++p != D_80807298_inantab);
        p = D_80807298_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x50000, 0x7CCBFF00, 0); } while (++p != D_808072A4_inantab);
        p = D_808072A4_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x50000, 0x6D87FF00, 0x19); } while (++p != D_808072B0_inantab);
        p = D_80807280_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x70000, -0x6A500100, 0); } while (++p != D_8080728C_inantab);
        p = D_8080728C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x70000, 0x6D87FF00, 0x19); } while (++p != D_80807298_inantab);
        p = D_80807298_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x70000, -0x6A500100, 0); } while (++p != D_808072A4_inantab);
        p = D_808072A4_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x70000, 0x6D87FF00, 0x19); } while (++p != D_808072B0_inantab);
        p = D_80807280_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x80000, -0x6A500100, 0); } while (++p != D_8080728C_inantab);
        p = D_8080728C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x80000, 0x6D87FF00, 0x19); } while (++p != D_80807298_inantab);
        p = D_80807298_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x80000, -0x6A500100, 0); } while (++p != D_808072A4_inantab);
        p = D_808072A4_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x80000, 0x6D87FF00, 0x19); } while (++p != D_808072B0_inantab);
        p = D_808072D8_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_audio_entrypoint_0, arg2, 1, -0x2); } while (++p != D_808072E0_inantab);
        return 1;
    case 0x10:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 1);
        _anseq_entrypoint_3(arg1, 0.001f, _inantab_entrypoint_3, arg2, 2, -0x1);
        p = D_808072E0_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 4, 4); } while (++p != D_8080730C_inantab);
        p = D_8080730C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 4, 5); } while (++p != D_80807354_inantab);
        p = D_80807354_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 4, 6); } while (++p != D_808073A8_inantab);
        p = D_808073A8_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 5, 7); } while (++p != D_80807458_inantab);
        return 1;
    case 0x11:
        _anseq_entrypoint_3(arg1, 0.697f, _inantab_entrypoint_3, arg2, 3, -0x1);
        _anseq_entrypoint_3(arg1, 0.99f, _inantab_entrypoint_3, arg2, 3, -0x1);
        p = D_80807458_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 5, 8); } while (++p != D_808074AC_inantab);
        p = D_808074AC_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 5, 8); } while (++p != D_808074DC_inantab);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 1);
        return 1;
    case 0x12:
        p = D_808074DC_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 5, 8); } while (++p != D_808074E8_inantab);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 1);
        return 1;
    case 0x1A:
        p = D_808074E8_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xA, 0xA); } while (++p != D_80807534_inantab);
        p = D_808074E8_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xA, 0xB); } while (++p != D_80807534_inantab);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 1);
        return 1;
    case 0x13:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 1);
        return 1;
    case 0x14:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 1);
        return 1;
    case 0x15:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 1);
        _anseq_entrypoint_3(arg1, 0.44f, _inantab_entrypoint_3, arg2, 4, -0x1);
        return 1;
    case 0x51:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 0);
        return 1;
    case 0x52:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 0);
        return 1;
    case 0x16:
        p = D_80807534_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0x15, 4); } while (++p != D_8080755C_inantab);
        _anseq_entrypoint_3(arg1, 0.8f, _inantab_entrypoint_3, arg2, 5, -0x1);
        p = D_8080755C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 8, 4); } while (++p != D_80807560_inantab);
        p = D_8080755C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 8, 4); } while (++p != D_80807560_inantab);
        return 1;
    case 0x17:
        p = D_80807560_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 1, 1); } while (++p != D_8080756C_inantab);
        p = D_8080756C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 1, 0); } while (++p != D_80807578_inantab);
        p = D_80807560_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 2, 1); } while (++p != D_8080756C_inantab);
        p = D_8080756C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 2, 0); } while (++p != D_80807578_inantab);
        p = D_80807560_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 3, 1); } while (++p != D_8080756C_inantab);
        p = D_8080756C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 3, 0); } while (++p != D_80807578_inantab);
        p = D_80807560_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 4, 1); } while (++p != D_8080756C_inantab);
        p = D_8080756C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 4, 0); } while (++p != D_80807578_inantab);
        p = D_80807560_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 5, 1); } while (++p != D_8080756C_inantab);
        p = D_8080756C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 5, 0); } while (++p != D_80807578_inantab);
        p = D_80807560_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 6, 1); } while (++p != D_8080756C_inantab);
        p = D_8080756C_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 6, 0); } while (++p != D_80807578_inantab);
        p = D_80807578_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 1, 1); } while (++p != D_80807584_inantab);
        p = D_80807584_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 1, 0); } while (++p != D_80807590_inantab);
        p = D_80807578_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 2, 1); } while (++p != D_80807584_inantab);
        p = D_80807584_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 2, 0); } while (++p != D_80807590_inantab);
        p = D_80807578_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 3, 1); } while (++p != D_80807584_inantab);
        p = D_80807584_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 3, 0); } while (++p != D_80807590_inantab);
        p = D_80807578_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 4, 1); } while (++p != D_80807584_inantab);
        p = D_80807584_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 4, 0); } while (++p != D_80807590_inantab);
        p = D_80807578_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 5, 1); } while (++p != D_80807584_inantab);
        p = D_80807584_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 5, 0); } while (++p != D_80807590_inantab);
        p = D_80807578_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 6, 1); } while (++p != D_80807584_inantab);
        p = D_80807584_inantab;
        do { _anseq_entrypoint_2(arg1, *p, func_800BFCD0, 6, 0); } while (++p != D_80807590_inantab);
        p = D_80807560_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x20000, -0x6A500100, 0); } while (++p != D_8080756C_inantab);
        p = D_8080756C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x20000, 0x6D87FF00, 0x19); } while (++p != D_80807578_inantab);
        p = D_80807578_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x20000, 0x7CCBFF00, 0); } while (++p != D_80807584_inantab);
        p = D_80807584_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x20000, 0x6D87FF00, 0x19); } while (++p != D_80807590_inantab);
        p = D_80807560_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x30000, -0x6A500100, 0); } while (++p != D_8080756C_inantab);
        p = D_8080756C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x30000, 0x6D87FF00, 0x19); } while (++p != D_80807578_inantab);
        p = D_80807578_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x30000, -0x6A500100, 0); } while (++p != D_80807584_inantab);
        p = D_80807584_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x30000, 0x6D87FF00, 0x19); } while (++p != D_80807590_inantab);
        p = D_80807560_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x40000, -0x6A500100, 0); } while (++p != D_8080756C_inantab);
        p = D_8080756C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x40000, 0x6D87FF00, 0x19); } while (++p != D_80807578_inantab);
        p = D_80807578_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x40000, -0x6A500100, 0); } while (++p != D_80807584_inantab);
        p = D_80807584_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x40000, 0x6D87FF00, 0x19); } while (++p != D_80807590_inantab);
        p = D_80807560_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x50000, -0x6A500100, 0); } while (++p != D_8080756C_inantab);
        p = D_8080756C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x50000, 0x6D87FF00, 0x19); } while (++p != D_80807578_inantab);
        p = D_80807578_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x50000, -0x6A500100, 0); } while (++p != D_80807584_inantab);
        p = D_80807584_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x50000, 0x6D87FF00, 0x19); } while (++p != D_80807590_inantab);
        p = D_80807560_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x60000, -0x6A500100, 0); } while (++p != D_8080756C_inantab);
        p = D_8080756C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x60000, 0x6D87FF00, 0x19); } while (++p != D_80807578_inantab);
        p = D_80807578_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x60000, -0x6A500100, 0); } while (++p != D_80807584_inantab);
        p = D_80807584_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x60000, 0x6D87FF00, 0x19); } while (++p != D_80807590_inantab);
        p = D_808075B8_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_audio_entrypoint_0, arg2, 1, -0x2); } while (++p != D_808075C0_inantab);
        return 1;
    case 0x18:
        p = D_808075C0_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 9, 4); } while (++p != D_808075CC_inantab);
        return 1;
    case 0x1B:
        p = D_808075CC_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xB, 4); } while (++p != D_808075F0_inantab);
        return 1;
    case 0x28:
        _anseq_entrypoint_3(arg1, 0.01f, _inantab_entrypoint_3, arg2, 7, -0x1);
        return 1;
    case 0x29:
        p = D_808075F0_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0x10, 4); } while (++p != D_80807614_inantab);
        return 1;
    case 0x2A:
        _anseq_entrypoint_3(arg1, 0.01f, _inantab_entrypoint_3, arg2, 3, -0x1);
        return 1;
    case 0x3A:
        _anseq_entrypoint_3(arg1, 0.01f, _inantab_entrypoint_3, arg2, 8, -0x1);
        return 1;
    case 0x3B:
        _anseq_entrypoint_3(arg1, 0.01f, _inantab_entrypoint_3, arg2, 9, -0x1);
        return 1;
    case 0x3C:
        _anseq_entrypoint_3(arg1, 0.01f, _inantab_entrypoint_3, arg2, 0xA, -0x1);
        return 1;
    case 0x3D:
        _anseq_entrypoint_3(arg1, 0.01f, _inantab_entrypoint_3, arg2, 0xB, -0x1);
        return 1;
    case 0x3E:
        _anseq_entrypoint_3(arg1, 0.01f, _inantab_entrypoint_3, arg2, 0xC, -0x1);
        return 1;
    case 0x44:
        _anseq_entrypoint_3(arg1, 0.01f, _inantab_entrypoint_3, arg2, 0xD, -0x1);
        return 1;
    case 0x45:
        p = D_80807614_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0x11, 4); } while (++p != D_80807618_inantab);
        return 1;
    case 0x46:
        p = D_80807618_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0x12, 4); } while (++p != D_8080761C_inantab);
        return 1;
    case 0x1C:
        p = D_8080761C_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xC, 4); } while (++p != D_80807640_inantab);
        return 1;
    case 0x58:
        p = D_80807640_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0x16, 4); } while (++p != D_80807664_inantab);
        return 1;
    case 0x5E:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 2);
        return 1;
    case 0x5F:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 4, 1);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 1);
        return 1;
    case 0x1F:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        _anseq_entrypoint_3(arg1, 0.33f, _inantab_entrypoint_3, arg2, 3, -0x1);
        _anseq_entrypoint_3(arg1, 0.669f, _inantab_entrypoint_3, arg2, 3, -0x1);
        return 1;
    case 0x20:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        return 1;
    case 0x21:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        return 1;
    case 0x22:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.03f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.426f, arg2, 4, 1);
        _chanim_entrypoint_4(arg1, 0.934f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.934f, arg2, 4, 0);
        return 1;
    case 0x23:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        return 1;
    case 0x24:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        p = D_80807664_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xE, 4); } while (++p != D_80807684_inantab);
        p = D_80807664_inantab;
        do { _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xE, 5); } while (++p != D_80807684_inantab);
        return 1;
    default:
        return 0;
    case 0x2:
    case 0x3:
    case 0x4:
    case 0x5:
    case 0x6:
    case 0x39:
        break;
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/in/antab/func_808057BC_inantab.s")
#else
// NONMATCHING: arg2 and loop pointer kept in saved registers (s3/s0) instead of arg2 reloaded from its stack home and the pointer spilled around calls (frame 0x38 vs 0x70); jtbl label vs .rodata; dead trailing return dropped
extern f32 D_80807684_inantab[];
extern f32 D_808076D8_inantab[];
extern f32 D_8080771C_inantab[];
extern f32 D_80807740_inantab[];
extern f32 D_80807764_inantab[];
extern f32 D_80807768_inantab[];
extern f32 D_8080776C_inantab[];
extern f32 D_80807770_inantab[];
extern f32 D_8080777C_inantab[];
extern void _indrv_fx_entrypoint_0(void);
extern void _indrv_lights_entrypoint_0(void);
extern void _indrv_audio_entrypoint_0(void);
extern void _inantab_entrypoint_1(void);
void _anseq_entrypoint_3(s32 arg0, f32 duration, void *func_ptr, s32 arg3, s32 arg4, s32 arg5);
void _anseq_entrypoint_4(s32 arg0, f32 duration, void *func_ptr, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void _chanim_entrypoint_4(s32 arg0, f32 scale, s32 arg2, s32 arg3, s32 arg4);
void _chanim_entrypoint_5(s32 arg0, f32 scale, s32 arg2, s32 arg3, s32 arg4);

s32 func_808057BC_inantab(s32 arg0, s32 arg1, s32 arg2)
{
    f32 *p;

    switch (arg0) {
    case 0x26:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        p = D_80807684_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xE, 4);
            p++;
        } while (p != D_808076D8_inantab);
        p = D_80807684_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xE, 5);
            p++;
        } while (p != D_808076D8_inantab);
        p = D_808076D8_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xE, 4);
            p++;
        } while (p != D_8080771C_inantab);
        p = D_808076D8_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xE, 5);
            p++;
        } while (p != D_8080771C_inantab);
        return 1;
    case 0x37:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.03f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.426f, arg2, 4, 1);
        _chanim_entrypoint_4(arg1, 0.934f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.934f, arg2, 4, 0);
        return 1;
    case 0x25:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.0348f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.418f, arg2, 3, 0);
        return 1;
    case 0x67:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.0312f, arg2, 3, 1);
        return 1;
    case 0x27:
        p = D_8080771C_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xF, 4);
            p++;
        } while (p != D_80807740_inantab);
        _anseq_entrypoint_3(arg1, 0.1f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.15f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.2f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.25f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.3f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.35f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.4f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.45f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.5f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.55f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.6f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.65f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.7f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.75f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.8f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.85f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.9f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.95f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.99f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        return 1;
    case 0x3F:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 2, 3);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 1);
        return 1;
    case 0x40:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 2, 1);
        return 1;
    case 0x41:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 2);
        return 1;
    case 0x42:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 2);
        return 1;
    case 0x43:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 2, 2);
        return 1;
    case 0x47:
        _anseq_entrypoint_4(arg1, 0.0f, _inantab_entrypoint_1, arg2, 0, 0x100, 0x200);
        _anseq_entrypoint_4(arg1, 0.5f, _inantab_entrypoint_1, arg2, 0, 0x100, 0x200);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 1, 0);
        _chanim_entrypoint_4(arg1, 0.5f, arg2, 1, 1);
        _chanim_entrypoint_5(arg1, -1.0f, arg2, 2, 4);
        return 1;
    case 0x48:
        p = D_80807740_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0x13, -1);
            p++;
        } while (p != D_80807764_inantab);
        return 1;
    case 0x49:
        p = D_80807764_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0x14, -1);
            p++;
        } while (p != D_80807768_inantab);
        p = D_80807768_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x30000, -0x100, 0);
            p++;
        } while (p != D_8080776C_inantab);
        p = D_8080776C_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x30000, 0, 0x4C);
            p++;
        } while (p != D_80807770_inantab);
        return 1;
    case 0x4C:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 0);
        return 1;
    case 0x4D:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 0);
        return 1;
    case 0x4E:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 0);
        return 1;
    case 0x4F:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 0);
        return 1;
    case 0x50:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        p = D_80807770_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0x18, 4);
            p++;
        } while (p != D_8080777C_inantab);
        return 1;
    case 0x54:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 0);
        return 1;
    case 0x55:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 0);
        return 1;
    case 0x61:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 1);
        return 1;
    case 0x68:
        _anseq_entrypoint_3(arg1, 0.1f, _indrv_fx_entrypoint_0, arg2, 0x1A, 4);
        _anseq_entrypoint_3(arg1, 0.2f, _indrv_fx_entrypoint_0, arg2, 0x1B, 5);
        _anseq_entrypoint_3(arg1, 0.3f, _indrv_fx_entrypoint_0, arg2, 0x1C, 6);
        _anseq_entrypoint_3(arg1, 0.4f, _indrv_fx_entrypoint_0, arg2, 0x1D, 7);
        _anseq_entrypoint_3(arg1, 0.5f, _indrv_fx_entrypoint_0, arg2, 0x1E, 8);
        _anseq_entrypoint_3(arg1, 0.15f, _indrv_fx_entrypoint_0, arg2, 0x1A, 6);
        _anseq_entrypoint_3(arg1, 0.25f, _indrv_fx_entrypoint_0, arg2, 0x1B, 9);
        _anseq_entrypoint_3(arg1, 0.35f, _indrv_fx_entrypoint_0, arg2, 0x1C, 0xA);
        _anseq_entrypoint_3(arg1, 0.6f, _indrv_fx_entrypoint_0, arg2, 0x1D, 0xB);
        _anseq_entrypoint_3(arg1, 0.7f, _indrv_fx_entrypoint_0, arg2, 0x1E, 0xC);
        p = D_8080777C_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_audio_entrypoint_0, arg2, 0xB5, -2);
            p++;
        } while (p != D_8080777C_inantab + 1);
        return 1;
    default:
        return 0;
    }
    return 1;
}
#endif

void func_808064DC_inantab(s32 arg0, s32 arg1, s32 arg2)
{
    if (!func_80800020_inantab(arg0, arg1, arg2)) {
        func_808057BC_inantab(arg0, arg1, arg2);
    }
}

void inantab_entrypoint_1(Unk80132ED0 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Actor *actor;

    actor = func_80106790(arg0);
    if (arg1 == 0) {
        func_80101CDC(actor, rand_fBounded(arg2 * 0.00390625f, arg3 * 0.00390625f));
    }
}

void inantab_entrypoint_2(s32 arg0,s32 arg1)
{
    func_8010114C(arg0,0x5A,arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/in/antab/inantab_entrypoint_3.s")
#else
// NONMATCHING: id kept in v0 (original a0 with a copy in a2), unk10 in t0; registers and scheduling only
void inantab_entrypoint_3(s32 arg0, s32 arg1, s32 arg2)
{
    u8 id;
    s32 v;

    id = D_80806E30_inantab[arg1].unk15;
    if (D_80806E30_inantab[arg1].unk10) {
        func_800E1664(id, D_80806E30_inantab[arg1].unk0, D_80806E30_inantab[arg1].unk8, NULL, D_80806E30_inantab[arg1].unk10, D_80806E30_inantab[arg1].unk14);
        return;
    }
    v = func_800E1540(id);
    if (-1.0f != D_80806E30_inantab[arg1].unk0) {
        func_800E13F0(v, D_80806E30_inantab[arg1].unk0);
    }
    if (-1.0f != D_80806E30_inantab[arg1].unk4) {
        func_800E1410(v, D_80806E30_inantab[arg1].unk4, D_80806E30_inantab[arg1].unk8);
    }
    if (-1.0f != D_80806E30_inantab[arg1].unkC) {
        func_800E144C(v, D_80806E30_inantab[arg1].unkC);
    }
}
#endif





void inantab_entrypoint_4(s32 arg0, s32 arg1, s32 arg2, s16 arg3)
{
    InAntabEntry *p;
    s32 id;

    p = D_80806D5C_inantab[arg0];
    while ((id = p->unk2) != 0) {
        if (arg3 == p->unk0) {
            func_808064DC_inantab(id, arg2, arg1);
            return;
        }
        p++;
    }
}
