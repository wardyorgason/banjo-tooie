#include "fx/fontstring.h"

char *func_80800000_fxfontstring(char *s) {
    while (*s != 0) {
        s++;
    }
    return s;
}

void fxfontstring_entrypoint_0(char *s, s32 arg1) {
    s = func_80800000_fxfontstring(s);
    *s++ = 0xFD;
    *s++ = arg1 ? 0x68 : 0x6C;
    *s = 0;
}

void fxfontstring_entrypoint_1(char *s, s32 arg1) {
    s32 v;

    s = func_80800000_fxfontstring(s);
    *s++ = 0xFD;
    *s++ = 0x61;
    if (arg1 <= 0) {
        *s = 1;
    } else {
        v = (arg1 > 0xFF) ? 0xFF : arg1;
        *s = v;
    }
    s++;
    *s = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/fx/fontstring/fxfontstring_entrypoint_2.s")
#else
// NONMATCHING: pointer kept in $s0 with a 0x20 frame (0x18 in the original, which uses $v0)
char *fxfontstring_entrypoint_2(char *s, s32 arg1, s32 arg2, s32 arg3) {
    s32 v;

    s = func_80800000_fxfontstring(s);
    s[0] = 0xFD;
    s[1] = 0x63;
    s += 2;
    if (arg1 <= 0) {
        *s = 1;
    } else {
        v = (arg1 > 0xFF) ? 0xFF : arg1;
        *s = v;
    }
    s++;
    if (arg2 <= 0) {
        *s = 1;
    } else {
        v = (arg2 > 0xFF) ? 0xFF : arg2;
        *s = v;
    }
    s++;
    if (arg3 <= 0) {
        *s = 1;
    } else {
        v = (arg3 > 0xFF) ? 0xFF : arg3;
        *s = v;
    }
    s[1] = 0;
    return s + 1;
}
#endif

void fxfontstring_entrypoint_3(char *s, s32 arg1, s32 arg2) {
    s = func_80800000_fxfontstring(s);
    s[0] = 0xFD;
    s[1] = 0x69;
    s[2] = arg1 & 0xFF;
    s[3] = (arg1 >> 8) & 0xFF;
    s[4] = arg2 + 1;
    s[5] = 0;
}
