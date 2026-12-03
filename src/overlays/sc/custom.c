#include "common.h"

extern char B_80800930_sccustom[];
extern char B_80800940_sccustom[];
extern char B_80800950_sccustom[];

void string_setNull(char *);
void string_IToA(char *, s32);
void string_concatChar(char *, char);
s32 string_length(char *);
void time_to_string(char *, s32);
void graphics_resetTextParams(void);
void graphics_setTextAlpha(s32);
void graphics_setTextColors(s8, s8, s8);
void graphics_drawChar(GraphicsBuffers *, s32, s32, char);
void func_800B7F14(GraphicsBuffers *);
void func_800B811C(GraphicsBuffers *);
s32 func_8001211C(void);
f32 _scinfobar_entrypoint_18(s32);
s32 _scinfobar_entrypoint_19(s32);
s32 _scinfobar_entrypoint_20(s32);
s32 _scinfobar_entrypoint_11(s32);
s32 _scinfobar_entrypoint_15(s32);
s32 _scinfobar_entrypoint_17(s32);
void _scinfobar_entrypoint_5(s32, s32);

void func_80800000_sccustom(GraphicsBuffers *, s32, s32, s32, char *);
void func_80800264_sccustom(GraphicsBuffers *, s32, s32, s32, char *);
char *func_808004C8_sccustom(s32);
char *func_8080050C_sccustom(s32, char);
char *func_8080084C_sccustom(s32);
s32 func_808006C4_sccustom(s32, char *);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/custom/func_80800000_sccustom.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/custom/func_80800264_sccustom.s")

char *func_808004C8_sccustom(s32 arg0) {
    string_setNull(B_80800930_sccustom);
    string_IToA(B_80800930_sccustom, _scinfobar_entrypoint_19(arg0));
    return B_80800930_sccustom;
}

char *func_8080050C_sccustom(s32 arg0, char arg1) {
    string_setNull(B_80800940_sccustom);
    string_IToA(B_80800940_sccustom, _scinfobar_entrypoint_19(arg0));
    string_concatChar(B_80800940_sccustom, arg1);
    string_IToA(B_80800940_sccustom, _scinfobar_entrypoint_20(arg0));
    return B_80800940_sccustom;
}

void sccustom_entrypoint_0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_80800000_sccustom(arg0, arg1, arg2, arg3, func_808004C8_sccustom(arg1));
}

extern char *D_80800920_sccustom;

void sccustom_entrypoint_1(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (_scinfobar_entrypoint_19(arg1) == 0x3E7) {
        func_80800264_sccustom(arg0, arg1, arg2, arg3, D_80800920_sccustom);
    } else {
        func_80800000_sccustom(arg0, arg1, arg2, arg3, func_808004C8_sccustom(arg1));
    }
}

void sccustom_entrypoint_2(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 a;
    s32 b;

    a = _scinfobar_entrypoint_19(arg1);
    b = _scinfobar_entrypoint_20(arg1);
    if (b == a) {
        _scinfobar_entrypoint_5(arg1, 1);
    }
    func_80800000_sccustom(arg0, arg1, arg2, arg3, func_8080050C_sccustom(arg1, '/'));
}

s32 func_808006C4_sccustom(s32 arg0, char *arg1) {
    s32 len;
    f32 f;

    len = string_length(arg1);
    f = _scinfobar_entrypoint_18(arg0);
    if (len < 3) {
        len = 3;
    }
    len--;
    return 24.0f * f + 4.0f + 8.0f * len;
}

void sccustom_entrypoint_3(s32 arg0) {
    func_808006C4_sccustom(arg0, func_808004C8_sccustom(arg0));
}

s32 sccustom_entrypoint_4(s32 arg0) {
    s32 len;
    f32 f;

    if (_scinfobar_entrypoint_19(arg0) == 0x3E7) {
        len = string_length(D_80800920_sccustom);
        f = _scinfobar_entrypoint_18(arg0);
        if (len < 3) {
            len = 3;
        }
        len--;
        return 24.0f * f + 4.0f + 10.0f * len;
    }
    return func_808006C4_sccustom(arg0, func_808004C8_sccustom(arg0));
}

void sccustom_entrypoint_5(s32 arg0) {
    func_808006C4_sccustom(arg0, func_8080050C_sccustom(arg0, '/'));
}

char *func_8080084C_sccustom(s32 arg0) {
    string_setNull(B_80800950_sccustom);
    time_to_string(B_80800950_sccustom, _scinfobar_entrypoint_19(arg0));
    return B_80800950_sccustom;
}

void sccustom_entrypoint_6(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_80800000_sccustom(arg0, arg1, arg2, arg3, func_8080084C_sccustom(arg1));
}

void sccustom_entrypoint_7(s32 arg0) {
    func_808006C4_sccustom(arg0, func_8080084C_sccustom(arg0));
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/custom/R_80800910_sccustom.s")
