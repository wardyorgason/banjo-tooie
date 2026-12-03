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

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E34F80/func_8001D5C4.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E34F80/func_8001DA60.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E34F80/func_8001DB90.s")

extern s32 D_8007D170[];
void func_8001DC6C(void) {
    if (D_8007D170[0x1A8] != 0) {
        D_8007D170[0x1A8] = 0;
    } else {
        D_8007D170[0x1A8] = 1;
    }
}
