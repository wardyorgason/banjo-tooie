#include "common.h"

f32 func_80028B74(s32 arg0);
extern f32 D_80041D18;
extern f32 D_80041D1C;

typedef struct {
    f32 pad0[4];
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} Unk1E3EDE0;

f32 func_800287FC(Unk1E3EDE0* arg0, s32 arg1);

/* --- declarations for the functions below --- */
typedef struct {
    s8 pad0[2];
    s16 unk2;
    s8 pad4[0x24];
    s32 unk28;
    u32 unk2C[1];
} Unk1E3EDE0_Hdr;

typedef struct {
    s32 unk0;
    s8 pad4[0x1C];
    u8 *unk20[1];
} Unk1E3EDE0_Ctx;

typedef struct {
    s16 unk0;
    s16 unk2;
    s8 pad4[4];
    s16 unk8[16];
    s32 unk28;
} Unk1E3EDE0_S;

extern f32 D_80041D10;
extern f32 D_80041D14;

f32 func_80013C48(f32, f32);
Gfx *func_80028520(Unk1E3EDE0_Ctx *, s32, u8 *, u32, Gfx *);
Gfx *func_800286FC(Unk1E3EDE0_Hdr *, s32, s32, Gfx *);
void func_800288C0(f32, f32, f32, f32 *, f32 *);
void func_80028A24(Unk1E3EDE0_S *);

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_800272B0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80027AF0.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80028010.s")
#else
// NONMATCHING: -O0 original (argument spills, frame size, unfilled delay slots, registers, dead b/nop tail)
typedef struct {
    s8 pad0[0x14];
    void *unk14[4];
    f32 unk24;
    s32 unk28;
} Unk28010_P;

typedef struct {
    s32 unk0;
    s32 unk4;
    s8 pad8[0x10];
    s32 unk18;
    s8 pad1C[8];
    Unk28010_P *unk24;
} Unk28010_S;

typedef struct {
    s8 pad0[0x28];
    u8 *unk28[1];
} Unk28010_Ctx;

Gfx *func_80028328(Unk1E3EDE0_Ctx *, s32, u8 *, u32, s32, Gfx *);

Gfx *func_80028010(Unk28010_Ctx *arg0, Unk28010_S *arg1, s32 arg2, s32 arg3, Gfx *arg4)
{
    Gfx *gfx;
    Gfx *cur;
    s32 len;
    s32 frac;
    s32 n;
    s32 d;
    s32 iv;
    s32 sv;
    s32 off;
    s16 half;
    u8 *p;
    f32 f;
    f32 g;
    f32 h;

    gfx = arg4;
    len = 0x2E0;
    frac = 0;
    n = 0xB8;
    if (arg1->unk24 != NULL)
    {
        d = arg1->unk4 - arg1->unk0;
        f = func_800287FC((Unk1E3EDE0 *)arg1, n);
        f = f / (f32)d;
        f = (f32)(s32)(f * 32768.0f);
        f = f / 32768.0f;
        g = 1.0f - f;
        h = arg1->unk24->unk24 + g * (f32)n;
        iv = (s32)h;
        arg1->unk24->unk24 = h - (f32)iv;
        p = arg0->unk28[arg2] + (-(arg1->unk4 - arg1->unk18)) * 2;
        frac = ((u32)p & 7) >> 1;
        gfx = func_80028328((Unk1E3EDE0_Ctx *)arg0, arg2, p - frac * 2, len, iv + frac, gfx);
        sv = (s32)(g * 32768.0f);
        half = arg3 >> 8;
        cur = gfx;
        gfx++;
        cur->words.w0 = (osVirtualToPhysical(arg1->unk24->unk14[arg2]) & 0xFFFFFF) | 0x05000000;
        cur->words.w1 = ((arg1->unk24->unk28 & 3) << 30) | ((sv & 0xFFFF) << 14) | (((len + frac * 2) & 0xFFF) << 2) | (half & 3);
        arg1->unk24->unk28 = 0;
        arg1->unk18 += iv - n;
    }
    else
    {
        p = arg0->unk28[arg2] + (-arg1->unk4) * 2;
        gfx = func_80028328((Unk1E3EDE0_Ctx *)arg0, arg2, p, arg3, 0xB8, gfx);
    }
    return gfx;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80028328.s")
#else
// NONMATCHING: -O0 original (argument spills, frame 56 vs 64, registers, scheduling, dead b/nop tails)
Gfx *func_80028328(Unk1E3EDE0_Ctx *arg0, s32 arg1, u8 *arg2, u32 arg3, s32 arg4, Gfx *arg5)
{
    u8 *src;
    u8 *end;
    Gfx *gfx;
    s32 w;
    s32 h;

    gfx = arg5;
    src = arg0->unk20[arg1] + arg0->unk0 * 2;
    if (arg2 < arg0->unk20[arg1])
    {
        arg2 += arg0->unk0 * 2;
    }
    end = arg4 * 2 + arg2;
    if (src < end)
    {
        w = (end - src) >> 1;
        h = (src - arg2) >> 1;
        gfx->words.w0 = ((h * 2 & 0xFFF) << 12) | 0x04000000 | (arg3 & 0xFFF);
        gfx->words.w1 = osVirtualToPhysical(arg2);
        gfx++;
        gfx->words.w0 = ((w * 2 & 0xFFF) << 12) | 0x04000000 | ((arg3 + h * 2) & 0xFFF);
        gfx->words.w1 = osVirtualToPhysical(arg0->unk20[arg1]);
        gfx++;
    }
    else
    {
        gfx->words.w0 = ((arg4 * 2 & 0xFFF) << 12) | 0x04000000 | (arg3 & 0xFFF);
        gfx->words.w1 = osVirtualToPhysical(arg2);
        gfx++;
    }
    return gfx;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80028520.s")
#else
// NONMATCHING: -O0 original (argument spills, frame 56 vs 64, registers, scheduling, dead b/nop tails)
Gfx *func_80028520(Unk1E3EDE0_Ctx *arg0, s32 arg1, u8 *arg2, u32 arg3, Gfx *arg4)
{
    u8 *src;
    u8 *end;
    Gfx *gfx;
    s32 w;
    s32 h;

    gfx = arg4;
    src = arg0->unk20[arg1] + arg0->unk0 * 2;
    if (arg2 < arg0->unk20[arg1])
    {
        arg2 += arg0->unk0 * 2;
    }
    end = arg2 + 0x170;
    if (src < end)
    {
        w = (end - src) >> 1;
        h = (src - arg2) >> 1;
        gfx->words.w0 = ((h * 2 & 0xFFF) << 12) | 0x06000000 | (arg3 & 0xFFF);
        gfx->words.w1 = osVirtualToPhysical(arg2);
        gfx++;
        gfx->words.w0 = ((w * 2 & 0xFFF) << 12) | 0x06000000 | ((arg3 + h * 2) & 0xFFF);
        gfx->words.w1 = osVirtualToPhysical(arg0->unk20[arg1]);
        gfx++;
    }
    else
    {
        gfx->words.w0 = 0x06170000 | (arg3 & 0xFFF);
        gfx->words.w1 = osVirtualToPhysical(arg2);
        gfx++;
    }
    return gfx;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_800286FC.s")
#else
// NONMATCHING: -O0 original (everything spilled to the stack, unfilled delay slots, dead b/nop tails)
Gfx *func_800286FC(Unk1E3EDE0_Hdr *arg0, s32 arg1, s32 arg2, Gfx *arg3)
{
    Gfx *gfx;
    s16 half;
    u32 addr;

    gfx = arg3;
    half = arg2 >> 8;
    gfx->words.w0 = 0xB000020;
    gfx->words.w1 = osVirtualToPhysical((u8 *)arg0 + 8);
    gfx++;
    gfx->words.w0 = ((arg0->unk28 & 0xFF) << 16) | 0x0E000000 | (*(s16 *)((u8 *)arg0 + 2) & 0xFFFF);
    addr = arg0->unk2C[arg1];
    gfx->words.w1 = (osVirtualToPhysical((void *)addr) & 0xFFFFFF) | ((u32)(u8)half << 24);
    arg0->unk28 = 0;
    gfx++;
    return gfx;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_800287FC.s")
#else
// NONMATCHING: scheduling, branch-likely and register names only
f32 func_800287FC(Unk1E3EDE0* arg0, s32 arg1)
{
    volatile f32 sp4;
    f32 t;

    arg0->unk14 = arg0->unk14 + arg0->unk10 * (f32)arg1;
    if (arg0->unk14 > 2.0f)
    {
        arg0->unk14 = arg0->unk14 - 4.0f;
    }
    else
    {
        arg0->unk14 = arg0->unk14;
    }
    t = arg0->unk14;
    sp4 = t;
    t = sp4;
    if (t < 0.0f)
    {
        sp4 = -t;
    }
    sp4 = sp4 - 1.0f;
    return arg0->unk1C * sp4;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_800288C0.s")
#else
// NONMATCHING: -O0 original (argument/result spills, scheduling, registers, dead b/nop tail)
void func_800288C0(f32 arg0, f32 arg1, f32 arg2, f32 *arg3, f32 *arg4)
{
    f32 s;
    f32 c;
    f32 t;

    if (arg0 - 200.0f <= arg1)
    {
        arg1 = arg0 - 200.0f;
    }
    s = func_80013C48(arg1 * D_80041D10, arg0);
    c = s * s;
    t = s * D_80041D14 / arg2;
    arg3[0] = c / (1.0f + c + t);
    arg3[1] = arg3[0] * 2.0f;
    arg3[2] = arg3[0];
    arg4[1] = (c - 1.0f) * 2.0f / (1.0f + c + t);
    arg4[2] = ((1.0f + c) - t) / ((1.0f + c) + t);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80028A24.s")
#else
// NONMATCHING: -O0 original (stack spills, delay slots, loop not unrolled, dead b/nop tail)
void func_80028A24(Unk1E3EDE0_S *arg0)
{
    s32 i;
    s16 n;
    f32 step;
    f32 v;

    n = (s16)((s32)((f32)arg0->unk0 * 16384.0f) >> 15);
    arg0->unk2 = 16384.0f - (f32)n;
    arg0->unk28 = 0;
    for (i = 0; i < 8; i++)
    {
        arg0->unk8[i] = 0;
    }
    arg0->unk8[8] = n;
    step = (f32)n / 16384.0f;
    v = step;
    for (i = 9; i < 16; i++)
    {
        v = v * step;
        arg0->unk8[i] = (s16)(v * 16384.0f);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80028B74.s")
#else
// NONMATCHING: if/else arms emitted in the other order, branch-likely, registers and delay slots
f32 func_80028B74(s32 arg0)
{
    volatile f32 sp4;
    volatile f32 sp0;

    sp0 = 1.0f;
    if (arg0 < 0)
    {
        sp4 = D_80041D1C;
        arg0 = -arg0;
    }
    else
    {
        sp4 = D_80041D18;
    }
    while (arg0 != 0)
    {
        if (arg0 & 1)
        {
            sp0 *= sp4;
        }
        sp4 *= sp4;
        arg0 >>= 1;
    }
    return sp0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80028C04.s")
#else
// NONMATCHING: -O0 original (argument spills, unfilled delay slots, registers, dead b/nop tail)
extern f32 D_80041D20;
extern f32 D_80041D24;
void func_80028C04(Unk1E3EDE0_S *arg0, f32 arg1)
{
    f32 sp30[3];
    f32 sp24[3];
    s32 i;

    if (arg0->unk2 == 0)
    {
        return;
    }
    if (arg0->unk2 < 10)
    {
        arg0->unk2 = 10;
    }
    func_800288C0(arg1, (f32)arg0->unk0 + 10.0f, (f32)arg0->unk2 / 10.0f, sp30, sp24);
    for (i = 3; i < 8; i++)
    {
        arg0->unk8[i] = 0;
    }
    arg0->unk8[0] = (s16)(sp30[0] * (D_80041D20 - (f32)arg0->unk2 * 128.0f));
    arg0->unk8[1] = (s16)(sp30[1] * (D_80041D24 - (f32)arg0->unk2 * 128.0f));
    arg0->unk8[2] = 0;
    arg0->unk8[8] = (s16)(sp24[1] * -16384.0f);
    arg0->unk8[9] = (s16)(sp24[2] * -16384.0f);
    for (i = 10; i < 16; i++)
    {
        arg0->unk8[i] = 0;
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80028DF0.s")

typedef struct {
    s8 pad0[0xC];
    void *unkC;
    void *unk10;
    s8 pad14[0x14];
    void *unk28;
    s8 pad2C[8];
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    void *unk40;
    f32 unk44;
    s32 unk48;
    f32 unk4C;
    s32 unk50;
    void *unk54;
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    s16 unk68;
    s8 pad6A[4];
    s16 unk6E;
    s32 unk70;
    s32 unk74;
    s32 unk78;
    s32 unk7C;
    s32 unk80;
    s32 unk84;
    s8 pad88[4];
    s8 unk8C;
    s8 pad8D[3];
    s16 unk90;
    s16 unk92;
    s8 pad94[0x24];
    s32 unkB8;
    void *unkBC;
} Unk293B4;

extern void *func_80020EE4(s32, s32, s32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_800293B4.s")
#else
// NONMATCHING: -O0 original (argument spills, unfilled delay slots, repeated base reloads, duplicate stores merged, dead b/nop tail)
void func_800293B4(Unk293B4 *arg0, void *(*arg1)(void *), s32 arg2)
{
    arg0->unkC = func_80020EE4(0, 0, arg2, 1, 0x20);
    arg0->unk10 = func_80020EE4(0, 0, arg2, 1, 0x20);
    arg0->unk28 = arg1((u8 *)arg0 + 0x2C);
    arg0->unk34 = 0;
    arg0->unk38 = 1;
    arg0->unk3C = 0;
    arg0->unk40 = func_80020EE4(0, 0, arg2, 1, 0x20);
    arg0->unk4C = 0.0f;
    arg0->unk50 = 1;
    arg0->unk44 = 1.0f;
    arg0->unk48 = 0;
    arg0->unk54 = func_80020EE4(0, 0, arg2, 1, 0x50);
    arg0->unk78 = 1;
    arg0->unk84 = 0;
    arg0->unk5A = 1;
    arg0->unk68 = 1;
    arg0->unk6E = 1;
    arg0->unk5C = 1;
    arg0->unk5E = 1;
    arg0->unk60 = 0;
    arg0->unk62 = 0;
    arg0->unk66 = 1;
    arg0->unk64 = 0;
    arg0->unk66 = 1;
    arg0->unk64 = 0;
    arg0->unk70 = 0;
    arg0->unk74 = 0;
    arg0->unk58 = 0;
    arg0->unk7C = 0;
    arg0->unk80 = 0;
    arg0->unk8C = 0;
    arg0->unk92 = 0;
    arg0->unk90 = 0;
    arg0->unkBC = func_80020EE4(0, 0, arg2, 1, 8);
    arg0->unkB8 = 0;
}
#endif
