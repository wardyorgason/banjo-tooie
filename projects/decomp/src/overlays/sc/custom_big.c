#include "common.h"

extern char B_808003F0_sccustom_big[];
extern char B_80800400_sccustom_big[];

void string_concatChar(char *, char);
void string_IToA(char *, s32);
s32 string_length(char *);
void string_setNull(char *);
f32 _scinfobar_entrypoint_18(s32);
s32 _scinfobar_entrypoint_19(s32);
s32 _scinfobar_entrypoint_20(s32);
void func_808000B4_sccustom_big(s32, s32, s32, s32, char *);
s32 _scinfobar_entrypoint_11(s32);
s32 _scinfobar_entrypoint_15(s32);
void func_800B7F14(s32);
void func_800B811C(s32);
void graphics_resetTextParams(void);
void graphics_setTextAlpha(s32);
void graphics_setTextFont(s32);
void graphics_setTextPattern(s32);
void graphics_drawChar(s32, s32, s32, char);

char *func_80800000_sccustom_big(s32 arg0) {
    string_setNull(B_808003F0_sccustom_big);
    string_IToA(B_808003F0_sccustom_big, _scinfobar_entrypoint_19(arg0));
    return B_808003F0_sccustom_big;
}

char *func_80800044_sccustom_big(s32 arg0, char arg1) {
    string_setNull(B_80800400_sccustom_big);
    string_IToA(B_80800400_sccustom_big, _scinfobar_entrypoint_19(arg0));
    string_concatChar(B_80800400_sccustom_big, arg1);
    string_IToA(B_80800400_sccustom_big, _scinfobar_entrypoint_20(arg0));
    return B_80800400_sccustom_big;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/custom_big/func_808000B4_sccustom_big.s")
#else
// NONMATCHING: register allocation for the two string pointers (t7/t8/t9 swapped), commutative
// float operand order (mul.s $f24,$f6 vs $f6,$f24; add.s $f26,$f8 vs $f8,$f26), and the n!=2
// test comes out beql+duplicated neg.s instead of bnel with the load in its delay slot
void func_808000B4_sccustom_big(s32 arg0, s32 arg1, s32 arg2, s32 arg3, char *arg4) {
    s32 x;
    f32 f;
    s32 n;
    s32 len;
    s32 i;
    s32 alpha;
    f32 limit;
    f32 v;
    char c;

    x = _scinfobar_entrypoint_11(arg1);
    f = _scinfobar_entrypoint_18(arg1);
    n = _scinfobar_entrypoint_15(arg1);
    graphics_resetTextParams();
    graphics_setTextFont(1);
    graphics_setTextPattern(0xC26);
    alpha = 0xFF;
    limit = 24.0f * f + 8.0f;
    if ((f32)x < limit) {
        alpha = (s32)((1.0f - (limit - (f32)x) / limit) * 255.0f);
    } else {
        alpha = 0xFF;
    }
    len = string_length(arg4) - 1;
    graphics_setTextAlpha(alpha);
    func_800B7F14(arg0);
    for (i = len; i >= 0; i--) {
        v = limit + 16.0f * (f32)i;
        if ((f32)x < v) {
            v = (f32)x;
        }
        if (n != 2) {
            c = arg4[i];
        } else {
            v = -v;
            c = arg4[len - i];
        }
        graphics_drawChar(arg0, (s32)((f32)arg2 + v), arg3, c);
    }
    func_800B811C(arg0);
}
#endif

void sccustom_big_entrypoint_0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_808000B4_sccustom_big(arg0, arg1, arg2, arg3, func_80800000_sccustom_big(arg1));
}

void sccustom_big_entrypoint_1(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_808000B4_sccustom_big(arg0, arg1, arg2, arg3, func_80800044_sccustom_big(arg1, '/'));
}

s32 func_80800314_sccustom_big(s32 arg0, char *arg1) {
    s32 len;
    f32 f;

    len = string_length(arg1);
    f = _scinfobar_entrypoint_18(arg0);
    if (len < 2) {
        len = 2;
    }
    len--;
    return 24.0f * f + 8.0f + 16.0f * len;
}

s32 sccustom_big_entrypoint_2(s32 arg0) {
    return func_80800314_sccustom_big(arg0, func_80800000_sccustom_big(arg0));
}

s32 sccustom_big_entrypoint_3(s32 arg0) {
    return func_80800314_sccustom_big(arg0, func_80800044_sccustom_big(arg0, '/'));
}
