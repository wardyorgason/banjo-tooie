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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/custom_big/func_808000B4_sccustom_big.s")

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
