#include "common.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 padD[3];
} Unk1E9E480_Entry;

typedef struct {
    /* 0x00 */ Unk1E9E480_Entry unk0[5];
    /* 0x50 */ f32 unk50[5];
    /* 0x64 */ f32 unk64[5];
    /* 0x78 */ f32 unk78;
    /* 0x7C */ f32 unk7C;
} Unk1E9E480;

extern Unk1E9E480 D_8012A9A0;
extern f32 D_8012A9F0[];
extern f32 D_8012AA04[];

void func_800C5094(s32, f32);
void func_800C54CC(s32, f32, f32);
void func_800C524C(s32, s32);

extern f32 D_80125890;

f32* func_800A8984(s32);
s32 func_800A89A0(s32);
f32 func_800A8AD4(s32);
f32 func_80015D14(s32);
f32 func_800139F8(f32);
f32 func_80013B7C(f32, f32);
void func_800A8A44(s32, s32*, s32*, s32*, s32*);
void func_800A8A04(s32, s32*, s32*, s32*, s32*);
void func_800A8A88(s32, f32);
void func_80015B34(s32, s32, s32, s32, s32);
void func_80015CE8(s32, s32);
void func_800B9A24(Gfx**, s32, s32*, s32, s32, s32, s32);

extern s32 D_8011A880[];

f32 func_800F214C(f32, f32);
void ml_vec3f_clear(f32[3]);
void ml_vec3f_add(f32[3], f32[3]);
void ml_getdiff_vec3f(f32*, f32*, f32*);
void func_800F23D0(void*, void*, void*);
void *func_800CA7A4(void*);
f32 func_800CA7B4(void*);
f32 func_800CA79C(void*);
f32 func_800CA6FC(f32*);
void func_800CA7E4(s32, f32*);
void *func_800CA7AC(s32);
extern f32 D_80125898;
extern f32 D_80125894;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C4B90.s")
#else
// NONMATCHING: spill slot/frame 8 bytes smaller, $f0 vs spilled temp, operand order
void func_800C4B90(s32 arg0, f32 arg1, f32 arg2)
{
    f32* p = func_800A8984(arg0);
    f32 r;
    f32 t;
    s32 a;

    a = func_800A89A0(arg0);
    if (a == 0)
    {
        return;
    }
    if (p == 0)
    {
        return;
    }
    t = func_800A8AD4(arg0);
    r = func_80015D14(a);
    D_8012A9A0.unk7C += arg1 * t / 40.0f;
    D_8012A9A0.unk78 += arg2 * r / D_80125890;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C4C34.s")
#else
// NONMATCHING: stack slot offsets, register allocation and mul.s operand order
s32 func_800C4C34(s32 arg0, f32 *arg1, f32 *arg2, s32 *arg3)
{
    f32 *p;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    f32 sp58[3];
    f32 sp64[3];
    f32 sp54;
    f32 sp50;
    s32 ok;

    p = func_800A8984(arg0);
    func_800CA7E4((s32)p, sp58);
    ml_getdiff_vec3f(sp64, arg1, sp58);
    func_800F23D0(func_800CA7AC((s32)p), sp64, sp64);
    ok = 0;
    if (sp64[2] < D_80125894)
    {
        ok = 1;
    }
    *arg3 = ok;
    if (ok == 0)
    {
        arg2[0] = 0.0f;
        arg2[1] = 0.0f;
        return 0;
    }
    func_800A8A04(arg0, &sp48, &sp44, &sp40, &sp3C);
    sp54 = func_800CA79C(p) * (f32)sp3C * 0.5f;
    sp50 = 1.0f / sp64[2];
    arg2[0] = (f32)sp40 * 0.5f - sp64[0] * sp54 * sp50 * ((f32)sp40 / (f32)sp3C / func_800CA6FC(p));
    arg2[1] = sp64[1] * sp54 * sp50 + (f32)sp3C * 0.5f;
    if (arg2[0] < 0.0f)
    {
        return 0;
    }
    if ((f32)sp40 < arg2[0])
    {
        return 0;
    }
    if (arg2[1] < 0.0f)
    {
        return 0;
    }
    if ((f32)sp3C < arg2[1])
    {
        return 0;
    }
    arg2[0] += (f32)sp48;
    arg2[1] += (f32)sp44;
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C4E58.s")
#else
// NONMATCHING: stack slot offsets and two mul.s operand orders
void func_800C4E58(s32 arg0, f32 *arg1, f32 *arg2)
{
    f32 *p;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    f32 sp48;
    f32 sp50;
    f32 sp54[3];
    f32 f12;

    p = func_800A8984(arg0);
    func_800A8A04(arg0, &sp44, &sp40, &sp3C, &sp38);
    f12 = func_800CA79C(p) * (f32)sp38 * 0.5f;
    if (func_800F214C(f12, D_80125898) == 0.0f)
    {
        ml_vec3f_clear(arg2);
        return;
    }
    sp50 = 1.0f / f12;
    sp48 = (f32)sp3C / (f32)sp38 / func_800CA6FC(p);
    arg2[2] = -func_800CA7B4(p) - arg1[2];
    arg2[1] = arg2[2] * (arg1[1] - (f32)sp38 * 0.5f) * sp50;
    arg2[0] = arg2[2] * -(arg1[0] - (f32)sp3C * 0.5f) * sp50 / sp48;
    func_800F23D0(func_800CA7A4(p), arg2, arg2);
    func_800CA7E4((s32)p, sp54);
    ml_vec3f_add(arg2, sp54);
}
#endif

void func_800C5008(s32 arg0, f32* arg1, f32* arg2)
{
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;

    func_800A8A04(arg0, &sp2C, &sp28, &sp24, &sp20);
    arg2[0] = arg1[0] * ((f32)sp24 / 304.0f);
    arg2[1] = arg1[1] * ((f32)sp20 / 228.0f);
}

void func_800C5094(s32 arg0, f32 arg1)
{
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;

    func_800A8A44(arg0, &sp34, &sp30, &sp2C, &sp28);
    func_800A8A04(arg0, &sp34, &sp30, &sp2C, &sp24);
    if (sp28 != sp24)
    {
        arg1 = 2.0f * func_80013B7C((f32)sp24, (f32)sp28 / func_800139F8(arg1 * 0.5f));
    }
    func_800A8A88(arg0, arg1);
}

void func_800C5148(s32 arg0, f32 arg1)
{
    D_8012A9F0[arg0] = arg1;
    func_800C5094(arg0, arg1);
}

f32 func_800C517C(s32 arg0)
{
    return D_8012A9F0[arg0];
}

f32 func_800C5190(s32 arg0)
{
    return D_8012AA04[arg0];
}

void func_800C51A4(s32 arg0, f32 arg1)
{
    D_8012AA04[arg0] = arg1;
    if (arg1 != 1.0f)
    {
        func_800C5094(arg0, 2.0f * func_80013B7C(func_800139F8(0.5f * func_800C517C(arg0)), arg1));
    }
    else
    {
        func_800C5094(arg0, func_800C517C(arg0));
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C524C.s")
#else
// NONMATCHING: frame 8 bytes too small, out-param/spill slot offsets shifted
void func_800C524C(s32 arg0, s32 arg1)
{
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 a;
    f32* b;

    a = func_800A89A0(arg0);
    b = func_800A8984(arg0);
    func_800A8A44(arg0, &sp44, &sp40, &sp3C, &sp38);
    func_80015B34(a, sp44, sp40 + arg1, sp3C, sp38 - 2 * arg1);
    func_80015CE8(a, (s32)b);
    func_800C5148(arg0, D_8012A9F0[arg0]);
}
#endif

s32 func_800C52F4(s32 arg0, s32 arg1)
{
    Unk1E9E480_Entry* e = &D_8012A9A0.unk0[arg0];
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 a;

    if (e->unkC == 1 || e->unkC == 2)
    {
        return 0;
    }
    e->unkC = 1;
    e->unk0 = 0;
    e->unk4 = arg1;
    func_800A8A44(arg0, &sp38, &sp34, &sp30, &sp2C);
    a = (s32)((f32)sp30 * 0.5625f);
    if (a & 1)
    {
        a++;
    }
    e->unk8 = (sp2C - a) / 2;
    if (arg1 == 0)
    {
        e->unk0 = e->unk8;
        e->unkC = 2;
        func_800C524C(arg0, e->unk8);
    }
    return 1;
}

s32 func_800C53EC(s32 arg0, s32 arg1)
{
    Unk1E9E480_Entry* e = &D_8012A9A0.unk0[arg0];

    if (e->unkC == 0 || e->unkC == 3)
    {
        return 0;
    }
    e->unkC = 3;
    e->unk4 = arg1;
    func_800C524C(arg0, 0);
    if (arg1 == 0)
    {
        e->unk0 = 0;
    }
    return 1;
}

void func_800C5464(void)
{
    s32 i;

    for (i = 0; i < 5; i++)
    {
        func_800C54CC(i, 40.0f, 1.0f);
    }
}

void func_800C54CC(s32 arg0, f32 arg1, f32 arg2)
{
    D_8012A9A0.unk50[arg0] = arg1;
    D_8012A9A0.unk64[arg0] = arg2;
}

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

extern f32 D_8012AA04[];
extern f32 D_8012AA18;
extern f32 D_8012AA1C;

s32 func_800A89A0(s32);
f32 *func_800A8984(s32);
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
    Unk1E9E480_Entry *e;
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
        temp = ((f32 (*)(s32))func_800A8AD4)(arg0);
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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9E480/func_800C5668.s")
#else
// NONMATCHING: frame 8 bytes too small, out-param/spill slots shifted, one $f register differs
void func_800C5668(s32 arg0, Gfx** arg1)
{
    Unk1E9E480_Entry* e = &D_8012A9A0.unk0[arg0];
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 alpha;

    if (e->unkC != 3 && e->unkC != 1)
    {
        return;
    }
    func_800A8A04(arg0, &sp44, &sp40, &sp3C, &sp38);
    alpha = (s32)((f32)e->unk0 / (f32)e->unk8 * 255.0f);
    func_800B9A24(arg1, alpha, D_8011A880, sp44, sp40, sp3C, e->unk0);
    func_800B9A24(arg1, alpha, D_8011A880, sp44, sp40 + sp38 - e->unk0, sp3C, e->unk0);
}
#endif
