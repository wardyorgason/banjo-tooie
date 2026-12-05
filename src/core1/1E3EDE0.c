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
Gfx *func_80028010(Unk28010_Ctx *, Unk28010_S *, s32, s32, Gfx *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_800272B0.s")
#else
// NONMATCHING: -O0 original (argument spills, frame size, unfilled delay slots, registers, constants folded, dead b/nop tails)
typedef struct {
    s32 unk0;
    s32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s8 padE[2];
    f32 unk10;
    s8 pad14[8];
    f32 unk1C;
    Unk1E3EDE0_Hdr *unk20;
    void *unk24;
} Unk272B0_Elem;

typedef struct {
    s32 unk0;
    Unk272B0_Elem *unk4;
    u8 unk8;
    s8 pad9[0x17];
    u8 *unk20[2];
    u8 *unk28[2];
} Unk272B0_Ctx;

typedef struct {
    s8 pad0[0x20];
    Unk272B0_Ctx *unk20;
    s8 pad24[0x24];
} Unk272B0_Slot;

typedef struct {
    s8 pad0[0x34];
    Unk272B0_Slot *unk34;
    s8 pad38[8];
    s32 unk40;
} Unk272B0_Game;

extern Unk272B0_Game *D_800411F4;
extern u8 D_8007EA33[];
extern u8 D_8007EA34[];
extern f32 D_80041CE0;
Gfx *func_8002BD40(void *, Gfx *, s32, s32 *);

Gfx *func_800272B0(void *arg0, Gfx *arg1, s32 arg2)
{
    Gfx *gfx;
    Gfx *cur;
    Unk272B0_Ctx *ctx;
    Unk272B0_Elem *elem;
    u8 *p60;
    u8 *p64;
    u8 *p68;
    s16 h6E;
    s16 h70;
    s16 h72;
    s16 h74;
    s16 tmp;
    s16 j;
    u32 i;
    u32 sv;
    s32 local58;

    gfx = arg1;
    ctx = D_800411F4->unk34[arg2].unk20;
    p60 = NULL;
    local58 = 1;
    gfx = func_8002BD40(arg0, arg1, arg2, &local58);
    h70 = 0x7C0;
    h6E = 0x930;
    h74 = 0;
    h72 = 0x170;
    if (D_8007EA33[arg2] == 0)
    {
        cur = gfx++;
        cur->words.w0 = 0xC00C000;
        cur->words.w1 = (h70 & 0xFFFF) | 0x07C00000;
        cur = gfx++;
        cur->words.w0 = 0xC004000;
        cur->words.w1 = (h70 & 0xFFFF) | 0x09300000;
    }
    gfx = func_80028520((Unk1E3EDE0_Ctx *)ctx, 0, ctx->unk28[0], h70, gfx);
    if (D_8007EA33[arg2] != 0)
    {
        gfx = func_80028520((Unk1E3EDE0_Ctx *)ctx, 1, ctx->unk28[1], 0x930, gfx);
    }
    i = 0;
    do
    {
        cur = gfx++;
        cur->words.w0 = (h6E & 0xFFFFFF) | 0x02000000;
        cur->words.w1 = 0x170;
        j = 0;
        if (ctx->unk8 > 0)
        {
            do
            {
                elem = ctx->unk4 + j;
                p68 = ctx->unk28[i] + (-elem->unk0) * 2;
                p64 = ctx->unk28[i] + (-elem->unk4) * 2;
                if (D_8007EA34[arg2] != 0 && D_8007EA33[arg2] != 0)
                {
                    elem->unk8 = -elem->unk8;
                    elem->unkA = -elem->unkA;
                }
                if (p68 == p60)
                {
                    tmp = h72;
                    h72 = h74;
                    h74 = tmp;
                }
                else
                {
                    gfx = func_80028328((Unk1E3EDE0_Ctx *)ctx, i, p68, h74, 0xB8, gfx);
                }
                gfx = func_80028010((Unk28010_Ctx *)ctx, (Unk28010_S *)elem, i, h72, gfx);
                if (elem->unk8 != 0)
                {
                    cur = gfx++;
                    cur->words.w0 = (elem->unk8 & 0xFFFF) | 0x0C000000;
                    cur->words.w1 = ((h74 & 0xFFFF) << 16) | (h72 & 0xFFFF);
                    if (elem->unk24 == NULL && elem->unk20 == NULL)
                    {
                        gfx = func_80028520((Unk1E3EDE0_Ctx *)ctx, i, p64, h72, gfx);
                    }
                }
                if (elem->unkA != 0)
                {
                    cur = gfx++;
                    cur->words.w0 = (elem->unkA & 0xFFFF) | 0x0C000000;
                    cur->words.w1 = ((h72 & 0xFFFF) << 16) | (h74 & 0xFFFF);
                    gfx = func_80028520((Unk1E3EDE0_Ctx *)ctx, i, p68, h74, gfx);
                }
                if (elem->unk20 != NULL)
                {
                    gfx = func_800286FC(elem->unk20, i, h72, gfx);
                }
                if (elem->unk24 == NULL)
                {
                    gfx = func_80028520((Unk1E3EDE0_Ctx *)ctx, i, p64, h72, gfx);
                }
                if (elem->unkC != 0)
                {
                    if (D_8007EA33[arg2] != 0)
                    {
                        cur = gfx++;
                        cur->words.w0 = (elem->unkC & 0xFFFF) | 0x0C000000;
                        cur->words.w1 = ((h72 & 0xFFFF) << 16) | (h6E & 0xFFFF);
                    }
                    else
                    {
                        sv = (u32)((f32)elem->unkC * D_80041CE0);
                        if (sv >= 0x8000)
                        {
                            sv = 0x7FFF;
                        }
                        cur = gfx++;
                        cur->words.w0 = (sv & 0xFFFF) | 0x0C000000;
                        cur->words.w1 = ((h72 & 0xFFFF) << 16) | (h6E & 0xFFFF);
                    }
                }
                p60 = ctx->unk28[i] + elem->unk4 * 2;
                j++;
            } while (j < ctx->unk8);
        }
        if (D_8007EA33[arg2] != 0 && i == 0)
        {
            gfx = func_80028328((Unk1E3EDE0_Ctx *)ctx, 1, ctx->unk28[1], h70, 0xB8, gfx);
            if (D_8007EA34[arg2] != 0)
            {
                cur = gfx++;
                cur->words.w0 = 0xC005A82;
                cur->words.w1 = ((h6E & 0xFFFF) << 16) | 0x650;
            }
            else
            {
                cur = gfx++;
                cur->words.w0 = 0xC005A82;
                cur->words.w1 = ((h6E & 0xFFFF) << 16) | 0x4E0;
            }
        }
        cur = gfx++;
        cur->words.w0 = (h6E & 0xFFFFFF) | 0x0A000000;
        cur->words.w1 = 0x07C00170;
        ctx->unk28[i] += 0x170;
        if (ctx->unk20[i] + ctx->unk0 * 2 < ctx->unk28[i])
        {
            ctx->unk28[i] -= ctx->unk0 * 2;
        }
        i++;
    } while (i <= D_8007EA33[arg2]);
    return gfx;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80027AF0.s")
#else
// NONMATCHING: -O0 original (argument spills, frame size, unfilled delay slots, registers, dead b/nop tails), .rodata vs jtbl_80041CE4 label
extern f32 D_80041D04;
extern f32 D_80041D08;

s32 func_80027AF0(Unk272B0_Ctx *arg0, s32 arg1, s32 *arg2)
{
    Unk272B0_Ctx *ctx;
    Unk272B0_Elem *elem;
    s32 idx;
    s32 e;
    s32 val;
    f32 sp1C;

    ctx = arg0;
    idx = arg1 & 7;
    e = arg1 >> 3;
    val = *arg2;
    if (e >= ctx->unk8)
    {
        return 0;
    }
    switch (idx)
    {
    case 0:
        ctx->unk4[e].unk0 = ((val * D_800411F4->unk40) / 1000) & ~7;
        break;
    case 1:
        ctx->unk4[e].unk4 = ((val * D_800411F4->unk40) / 1000) & ~7;
        break;
    case 2:
        ctx->unk4[e].unkA = val;
        break;
    case 3:
        ctx->unk4[e].unk8 = val;
        break;
    case 4:
        ctx->unk4[e].unkC = val;
        break;
    case 5:
        ctx->unk4[e].unk10 = (f32)val / 1000.0f * 2.0f / (f32)D_800411F4->unk40;
        break;
    case 6:
        sp1C = (f32)val;
        break;
    case 7:
        if (ctx->unk4[e].unk20 != NULL)
        {
            *(s16 *)ctx->unk4[e].unk20 = val;
            func_80028A24((Unk1E3EDE0_S *)ctx->unk4[e].unk20);
        }
        break;
    }
    if ((u32)ctx->unk4[e].unk0 >= (u32)ctx->unk0 - 0x10)
    {
        ctx->unk4[e].unk0 = ctx->unk0 - 0x10;
    }
    if ((u32)ctx->unk4[e].unk0 >= (u32)ctx->unk0 - 8)
    {
        ctx->unk4[e].unk0 = ctx->unk0 - 8;
    }
    if ((u32)ctx->unk4[e].unk0 >= (u32)ctx->unk4[e].unk4)
    {
        ctx->unk4[e].unk4 = ctx->unk4[e].unk0 + 8;
    }
    if (ctx->unk4[e].unk24 != NULL)
    {
        if (idx != 6)
        {
            if ((u32)(ctx->unk4[e].unk4 - ctx->unk4[e].unk0) != 0)
            {
                sp1C = ctx->unk4[e].unk1C / (f32)(u32)(ctx->unk4[e].unk4 - ctx->unk4[e].unk0) * D_80041D04;
            }
            else
            {
                sp1C = 0.0f;
            }
        }
        ctx->unk4[e].unk1C = (f32)(u32)(ctx->unk4[e].unk4 - ctx->unk4[e].unk0) * (sp1C / D_80041D08);
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80028010.s")
#else
// NONMATCHING: -O0 original (argument spills, frame size, unfilled delay slots, registers, dead b/nop tail)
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

extern void *func_80020EE4(s32, s32, s32, s32, s32);
extern s32 D_80041268[];
extern f32 D_80041D28;

typedef struct {
    s8 pad0[0x14];
    void *unk14;
    void *unk18;
    s8 pad1C[8];
    f32 unk24;
    s32 unk28;
} Unk28DF0_C;

typedef struct {
    s16 unk0;
    s16 unk2;
    s8 pad4[4];
    s16 unk8[16];
    s32 unk28;
    void *unk2C;
    void *unk30;
} Unk28DF0_D;

typedef struct {
    u32 unk0;
    u32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s8 padE[2];
    f32 unk10;
    f32 unk14;
    s32 unk18;
    f32 unk1C;
    Unk28DF0_D *unk20;
    Unk28DF0_C *unk24;
} Unk28DF0_B;

typedef struct {
    u32 unk0;
    Unk28DF0_B *unk4;
    u8 unk8;
    s8 pad9[0x17];
    s16 *unk20;
    s16 *unk24;
    s16 *unk28;
    s16 *unk2C;
} Unk28DF0_A;

typedef struct {
    s8 pad0[0x18];
    s32 unk18;
    u8 unk1C[4];
    s32 unk20[1];
} Unk28DF0_In;

void func_80028A24(Unk1E3EDE0_S *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80028DF0.s")
#else
// NONMATCHING: -O0 original (everything spilled to the stack, unfilled delay slots, no s-registers, dead b/nop tail); same loads, stores and call order
void func_80028DF0(Unk28DF0_A **arg0, Unk28DF0_In *arg1, s16 arg2, void *arg3)
{
    Unk28DF0_A *a;
    Unk28DF0_B *b;
    s32 *data;
    u16 i;
    u16 j;
    u16 k;

    data = NULL;
    a = func_80020EE4(0, 0, (s32)arg3, 1, 0x30);
    *arg0 = a;
    if (arg1->unk1C[arg2] == 6)
    {
        data = (s32 *)arg1->unk20[arg2];
    }
    else
    {
        data = D_80041268;
    }
    i = 0;
    a->unk8 = data[i];
    i++;
    a->unk0 = data[i];
    i++;
    a->unk4 = func_80020EE4(0, 0, (s32)arg3, a->unk8, 0x28);
    a->unk20 = func_80020EE4(0, 0, (s32)arg3, a->unk0, 2);
    a->unk28 = a->unk20;
    a->unk24 = func_80020EE4(0, 0, (s32)arg3, a->unk0, 2);
    a->unk2C = a->unk24;
    for (j = 0; j < a->unk0; j++)
    {
        a->unk24[j] = 0;
        a->unk20[j] = a->unk24[j];
    }
    for (k = 0; k < a->unk8; k++)
    {
        b = &a->unk4[k];
        b->unk0 = data[i];
        i++;
        b->unk4 = data[i];
        i++;
        b->unkA = data[i];
        i++;
        b->unk8 = data[i];
        i++;
        b->unkC = data[i];
        i++;
        if (data[i] != 0)
        {
            b->unk10 = (f32)data[i] / 1000.0f * 2.0f / (f32)arg1->unk18;
            i++;
            b->unk1C = (f32)data[i] / D_80041D28 * (f32)(b->unk4 - b->unk0);
            i++;
            b->unk14 = 1.0f;
            b->unk18 = 0;
            b->unk24 = func_80020EE4(0, 0, (s32)arg3, 1, 0x38);
            b->unk24->unk14 = func_80020EE4(0, 0, (s32)arg3, 1, 0x20);
            b->unk24->unk18 = func_80020EE4(0, 0, (s32)arg3, 1, 0x20);
            b->unk24->unk24 = 0.0f;
            b->unk24->unk28 = 1;
        }
        else
        {
            b->unk24 = NULL;
            i++;
            i++;
        }
        if (data[i] != 0)
        {
            b->unk20 = func_80020EE4(0, 0, (s32)arg3, 1, 0x38);
            b->unk20->unk2C = func_80020EE4(0, 0, (s32)arg3, 1, 8);
            b->unk20->unk30 = func_80020EE4(0, 0, (s32)arg3, 1, 8);
            b->unk20->unk0 = data[i];
            i++;
            func_80028A24((Unk1E3EDE0_S *)b->unk20);
        }
        else
        {
            b->unk20 = NULL;
            i++;
        }
    }
}
#endif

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
