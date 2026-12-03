#include "core1/1E34F80.h"

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E34F80/func_8001D450.s")
#else
// NONMATCHING: register choice and blue-channel andi hoisted to the top
u16 func_8001D450(u16 arg0) {
    s32 x;
    s32 r;
    s32 g;
    s32 b;

    x = arg0;
    r = ((x & 0xF800) / 2) & 0xF800;
    g = ((x & 0x7C0) / 2) & 0x7C0;
    r |= g;
    b = ((x & 0x3E) / 2) & 0x3E;
    return (r | b) | 1;
}
#endif

u8 func_8001D4C4(u8 arg0, u8 arg1, f32 arg2) {
    f32 a = arg0;
    f32 b = arg1;

    return (u8)((b - a) * arg2 + a);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E34F80/func_8001D5C4.s")
#else
// NONMATCHING: register numbers and stack slot order only
void func_8001D5C4(u16 *arg0, u8 *arg1) {
    u16 green;
    u16 blue;
    u16 red;
    f32 t;

    green = (*arg0 >> 3) & 0xF8;
    blue = (*arg0 << 2) & 0xF8;
    red = (*arg0 >> 8) & 0xF8;
    if (arg1[3] != 0) {
        t = arg1[3] * (1.0f / 256.0f);
        red = func_8001D4C4(red, arg1[0], t) & 0xF8;
        green = func_8001D4C4(green, arg1[1], t) & 0xF8;
        blue = func_8001D4C4(blue, arg1[2], t) & 0xF8;
    }
    *arg0 = (red << 8) | (green << 3) | (blue >> 2) | 1;
}
#endif

extern void osInvalDCache(void *addr, s32 len);
extern void osWritebackDCache(void *addr, s32 len);
extern u16 D_8003F778[];

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E34F80/func_8001D6C0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E34F80/func_8001D800.s")

void func_8001D96C()
{
    func_8001D800(0xC);
}

extern s32 D_8007D800;
void func_8001D98C(u16 arg0) {
    if (arg0 < 0x38) {
        D_8007D800 = arg0;
    }
}

extern s32 D_8007D804;
void func_8001D9AC(u16 num) {
    if (num < 30) {
    D_8007D804 = num;
    }
}

void func_8001D9CC(u16 arg0, u16 arg1) {
    func_8001D98C(arg0);
    func_8001D9AC(arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E34F80/func_8001DA00.s")

void func_8001DA58(void) {
}

extern s32 D_8007D810;
extern s32 D_8007D80C;
extern s32 D_8007D170[];
extern s32 func_80014ED4(void);
extern void osInvalDCache(void *addr, s32 len);
extern void osWritebackDCache(void *addr, s32 len);
extern void func_8001D6C0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E34F80/func_8001DA60.s")
#else
// NONMATCHING: only the registers of the hoisted 0x38/0x20 constants differ
void func_8001DA60(s32 arg0) {
    s32 i;
    s32 idx;
    s32 sel;
    s32 j;
    u8 *row;
    u8 *p;
    s32 v;
    s32 n;

    if (D_8007D810 != 0) {
        return;
    }
    if (arg0 == 0) {
        arg0 = func_80014ED4();
    }
    n = func_80014EC8();
    osInvalDCache((void *)arg0, n);
    row = (u8 *)D_8007D170;
    for (i = 0; i != 0x1E; i++) {
        idx = (i + D_8007D80C) % 0x1E;
        sel = 1;
        for (j = 0, p = row; j != 0x38; j++, p++) {
            v = *p;
            if (sel != 0) {
                if (v == 0) {
                    continue;
                }
                if (v == 0x20) {
                    continue;
                }
                sel = 0;
            }
            if (v != 0) {
                func_8001D6C0(arg0, j, idx, v & 0xFF);
            }
        }
        row += 0x38;
    }
    n = func_80014EC8();
    osWritebackDCache((void *)arg0, n);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E34F80/func_8001DB90.s")

void func_8001DC6C(void) {
    if (D_8007D170[0x1A8] != 0) {
        D_8007D170[0x1A8] = 0;
    } else {
        D_8007D170[0x1A8] = 1;
    }
}
