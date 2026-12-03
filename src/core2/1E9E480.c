#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C4B90.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C4C34.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C4E58.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C5008.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C5094.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C5148.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C517C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C5190.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C51A4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C524C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C52F4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C53EC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C5464.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C54CC.s")

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 unkC;
    u8 padD[3];
} Unk800C54F0_Entry;

typedef struct {
    Unk800C54F0_Entry unk0[6];
    s32 pad60;
    f32 unk64[5];
    f32 unk78;
    f32 unk7C;
} Unk800C54F0_Struct;

extern Unk800C54F0_Struct D_8012A9A0;
extern f32 D_8012AA04[];
extern f32 D_8012AA18;
extern f32 D_8012AA1C;

s32 func_800A89A0(s32);
f32 *func_800A8984(s32);
f32 func_800A8AD4(s32);
void func_80015CE8(s32, s32);
void func_800C524C(s32, s32);
void func_800CA6F0(f32 *, f32);
f32 func_800CA6FC(f32 *);
void func_800CA558(f32 *, f32);
void func_800CA510(f32 *, f32);
void func_800CAF34(f32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C54F0.s")
#else
// NONMATCHING: original loads D_8012AA1C and D_8012AA18 with one shared `lui at`; this C emits a second lui (and schedules around it)
void func_800C54F0(s32 arg0) {
    f32 *p;
    s32 count;
    Unk800C54F0_Entry *e;
    s32 pad;
    f32 temp;
    f32 b;
    f32 a;

    count = func_800A89A0(arg0);
    p = func_800A8984(arg0);
    e = &D_8012A9A0.unk0[arg0];
    switch (e->unkC) {
    case 1:
        e->unk0 += e->unk4;
        if (e->unk0 >= e->unk8) {
            e->unk0 = e->unk8;
            e->unkC = 2;
            func_800C524C(arg0, e->unk8);
        }
        break;
    case 3:
        e->unk0 -= e->unk4;
        if (e->unk0 < 0) {
            e->unk0 = 0;
            e->unkC = 0;
        }
        break;
    }
    if (count != 0 && p != NULL) {
        func_80015CE8(count, (s32)p);
        func_800CA6F0(p, D_8012AA04[arg0]);
        temp = func_800A8AD4(arg0);
        b = func_800CA6FC(p);
        a = temp + D_8012AA1C;
        b = b * temp + D_8012AA18;
        func_800CA558(p, a);
        func_800CA510(p, b / a);
        func_800CAF34(p);
    }
    D_8012A9A0.unk7C = 0.0f;
    D_8012A9A0.unk78 = D_8012A9A0.unk7C;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C5668.s")
