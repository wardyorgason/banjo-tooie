#include "common.h"
#include "core2/1EB3750.h"

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ u8 unk2;
    /* 0x3 */ u8 unk3;
    /* 0x4 */ s16 unk4[4];
    /* 0xC */ s16 unkC[4];
} Struct_1E837B0;

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
} Struct_8011A480;

extern s32 D_80127770;
extern Struct_1E837B0 D_80127780;
extern u8 D_80127782;
extern u8 D_80127783;
extern s16 D_80127784[];
extern s16 D_80127786;
extern s16 D_80127788;
extern s16 D_8012778A;
extern s16 D_8012778C[];
extern s16 D_8012778E;
extern s16 D_80127790;
extern s16 D_80127792;
extern Struct_8011A480 D_8011A480[];
extern Struct_8011A480 D_8011A498[];

void func_8001BDAC(s32 *, s32);
s32 func_800A9FA0(s32);
s32 func_800AA0D0(void);
s32 func_800AA148(void);
void _gcfrontend_entrypoint_7(s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E837B0/func_800A9EC0.s")
#else
// NONMATCHING: IDO unrolls the 6-entry pointer loop by 4 (subu/andi residual); same store, shift, bounds and relocations
void func_800A9EC0(s32 arg0) {
    Struct_8011A480 *p;

    D_80127770 = 0x3E800;
    for (p = D_8011A480; p != D_8011A498; p++) {
        if (arg0 == p->unk0) {
            D_80127770 = p->unk2 << 10;
            return;
        }
    }
}
#endif

s32 func_800A9F14(s32 arg0) {
    if (arg0 == 2) {
        return 3;
    }
    return 0x12;
}

s32 func_800A9F30(void) {
    s32 sp1C;

    func_8001BDAC(&sp1C, 1);
    return D_80127770 < sp1C;
}

void func_800A9F60(s32 arg0, s32 arg1) {
    flag_setValue(arg0 + 0xD1B, arg1);
}

s32 func_800A9F80(s32 arg0) {
    return flag_getValue(arg0 + 0xD1B);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E837B0/func_800A9FA0.s")
#else
// NONMATCHING: s-register allocation (s0-s3 rotated) and beqzl vs beqz + nop
s32 func_800A9FA0(s32 arg0) {
    s32 count;
    s32 i;

    count = 0;
    for (i = 0x40; i != 0x4E; i++) {
        if (func_800A9F80(i)) {
            if (count == arg0) {
                break;
            }
            count++;
        }
    }
    return i;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E837B0/func_800AA00C.s")
#else
// NONMATCHING: one lui $at per zero store; the original shares one lui $at between two symbols in the same page
void func_800AA00C(void) {
    D_80127780.unk0 = -1;
    D_80127780.unk3 = 0;
    D_80127780.unk2 = 0;
    D_80127786 = 0;
    D_80127784[0] = 0;
    D_80127788 = 0;
    D_8012778A = 0;
    D_8012778C[0] = 0;
    D_8012778E = 0;
    D_80127790 = 0;
    D_80127792 = 0;
}
#endif

void func_800AA054(s32 arg0)
{
    func_800A9F60(arg0,1);
}

void func_800AA074(void) {
    s32 i;

    for (i = 0x40; i != 0x4E; i++) {
        func_800A9F60(i, 0);
    }
}

s32 func_800AA0B8(void) {
    return D_80127783;
}

s32 func_800AA0C4(void) {
    return D_80127780.unk0;
}

s32 func_800AA0D0(void) {
    s32 sum;
    s32 i;

    sum = 0;
    for (i = 0x40; i != 0x4E; i++) {
        sum += func_800A9F80(i);
    }
    return sum;
}

void func_800AA120(void) {
    func_800A9FA0(D_80127780.unk0 + 1);
}

/* Guess: returns s32 -- its asm returns func_800A9FA0's $v0 and
 * overlays/ch/gameselect.c already declares s32 func_800AA148(void). */
s32 func_800AA148(void) {
    return func_800A9FA0(D_80127780.unk0);
}

s32 func_800AA16C(s32 arg0) {
    return D_80127784[arg0];
}

s32 func_800AA180(s32 arg0) {
    return D_8012778C[arg0];
}

s32 func_800AA194(void) {
    return D_80127782;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E837B0/func_800AA1A0.s")
#else
// NONMATCHING: temp register numbers (t6/t7/t8 rotated) and one lui $at per zero store where the original shares one lui $at between two symbols in the same page
void func_800AA1A0(void) {
    D_80127780.unk0++;
    D_80127780.unk3 = 1;
    D_80127780.unk2 = 0;
    D_8012778E = 0;
    D_8012778C[0] = 0;
    D_80127790 = 0;
    D_80127792 = 0;
    _gcfrontend_entrypoint_7(func_800AA148(), 1);
}
#endif

void func_800AA200(s32 arg0) {
    D_80127782 = arg0;
}

void func_800AA20C(s32 arg0, s32 arg1) {
    D_8012778C[arg0] = arg1;
}

void func_800AA220(s32 arg0, s32 arg1) {
    D_80127780.unk4[arg0] += arg1;
}

s32 func_800AA240(void) {
    return func_800AA0C4() >= func_800AA0D0() - 1;
}

s32 func_800AA274(s32 arg0) {
    return func_800A9F80(arg0);
}
