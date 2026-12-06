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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E34F80/func_8001D6C0.s")
#else
// NONMATCHING: frame 0x68 vs 0x58; the tile table address is strength-reduced to a pointer IV (s7 += 952) instead of an element IV plus a spilled col*2
void func_8001D6C0(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    u16 *dst;
    s32 i;
    s32 j;
    s32 k;
    s32 col;
    u16 *row;
    u16 pix;

    arg1 += 2;
    arg2 += 1;
    dst = (u16 *)arg0 + (arg2 * 0x850 + arg1 * 5 + 0x260);
    col = arg3 * 5 - 0xA0;
    for (i = 0, j = 0; i != 0x850; i += 0x130, j += 0x1DC) {
        row = &dst[i];
        osInvalDCache(row, 5);
        for (k = 0; k != 5; k++) {
            pix = D_8003F778[j + col + k];
            if (pix != 0x11) {
                row[k] = pix;
            } else {
                row[k] = func_8001D450(row[k]);
            }
        }
        osWritebackDCache(row, 5);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E34F80/func_8001D800.s")
#else
// NONMATCHING: IDO folds each field access into lui + %lo(D_8007D170+off); the original keeps &D_8007D170 in a2 as a base register
typedef struct {
    u8 buf[0x1E][0x38];
    s32 col;
    s32 row;
    s32 wrap;
    s32 top;
} Console8001D800;

void func_8001D800(u8 arg0) {
    extern s32 D_8007D170[];
    Console8001D800 *c = (Console8001D800 *)D_8007D170;
    s32 ch = arg0;

    while (1) {
        switch (ch) {
            case 9:
                c->col = (c->col + 7) & ~7;
                if (c->col < 0x38) {
                    return;
                }
                ch = 0xA;
                continue;
            case 10:
                c->col = 0;
                c->row++;
                if (c->row >= 0x1E) {
                    c->row -= 0x1E;
                    c->wrap = 1;
                }
                if (c->wrap) {
                    c->top--;
                    if (c->top < 0) {
                        c->top += 0x1E;
                    }
                    bzero(c->buf[c->row], 0x38);
                }
                return;
            case 12:
                bzero(c, 0x690);
            case 13:
                c->col = 0;
                c->row = 0;
                c->top = 0;
                c->wrap = 0;
                return;
        }
        if (ch < 0x20) {
            return;
        }
        if (ch >= 0x7F) {
            return;
        }
        c->buf[c->row][c->col] = ch;
        c->col++;
        if (c->col < 0x38) {
            return;
        }
        ch = 0xA;
    }
}
#endif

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

extern s32 D_8007D810;

s32 func_8001DA00(s32 arg0, s32 arg1) {
    D_8007D810 = 0;
    while (arg1--) {
        func_8001D800(*(u8 *)arg0++);
    }
}

void func_8001DA58(void) {
}

extern s32 D_8007D810;
extern s32 D_8007D80C;
extern s32 D_8007D170[];
extern s32 func_80014ED4(void);
extern void osInvalDCache(void *addr, s32 len);
extern void osWritebackDCache(void *addr, s32 len);
extern void func_8001D6C0(s32 arg0, s32 arg1, s32 arg2, u8 arg3);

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E34F80/func_8001DB90.s")
#else
// NONMATCHING: original multiplies (arg1 + 2) by the width 5 held in s3 (multu); IDO emits sll/addu for *5 here, rest identical
void func_8001DB90(s32 arg0, s32 arg1, s32 arg2, u8 *arg3) {
    u16 *dst;
    s32 i;
    s32 j;
    u16 *row;

    arg1 += 2;
    arg2 += 1;
    dst = (u16 *)arg0 + (arg2 * 0x850 + arg1 * 5 + 0x260);
    for (i = 0; i != 0x850; i += 0x130) {
        row = &dst[i];
        osInvalDCache(row, 5);
        for (j = 0; j != 5; j++) {
            func_8001D5C4(&row[j], arg3);
            osWritebackDCache(row, 5);
        }
    }
}
#endif

void func_8001DC6C(void) {
    if (D_8007D170[0x1A8] != 0) {
        D_8007D170[0x1A8] = 0;
    } else {
        D_8007D170[0x1A8] = 1;
    }
}
