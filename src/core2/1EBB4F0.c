#include "core2/1EBB4F0.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    f32 unk18;
    s16 unk1C;
    u8 unk1E;
    u8 unk1F;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
    s32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    s8 pad38[0x40];
    s32 unk78;
    s32 unk7C;
    s32 unk80;
    s32 unk84;
}D_8012D470UNK;

extern D_8012D470UNK D_8012D470;

void func_800E1DF4(Gfx**, ImageStruct*);
void func_800E204C(Gfx**, ImageStruct*);
void func_800E2180(Gfx**, ImageStruct*, s32);
void func_800E2260(Gfx**, ImageStruct*);
void func_800E23A4(void);
void func_800E2630(Gfx**, ImageStruct*, s32);
void func_800E2A3C(Gfx**, ImageStruct*, s32);
typedef struct {
    Gfx* unk0;
    Mtx* unk4;
} GfxCtxPair_800E3220;

extern ImageStruct* D_8012D4F0;
extern ImageStruct* D_8012D4F4;

void func_800E3220(Gfx**, ImageStruct*);
void func_800E32CC(Gfx**, ImageStruct*, s32*, s32*);
void func_800E35E0(Gfx**, ImageStruct*, s32*, s32*);
void func_800E8078(Gfx**);
void func_800E42F0(GfxCtxPair_800E3220*, s32);
void* func_800AF5D8(ImageStruct*);
void* func_800AF5E4(ImageStruct*);
void* func_800AF5F0(ImageStruct*);
f32 func_800A8AF0(s32);

extern f32 func_800E42C0(void);
extern f32 func_800E3928(s32, s32);
extern void ml_vec3f_copy(f32[3], f32[3]);
extern s16 D_8012D48C;
s32 func_800E1C00(ImageStruct*, f32*, f32, f32, f32*);
extern void func_800191F8(f32, f32, f32);
extern MtxF* func_800E401C(void);
extern f32 D_8012D498;
extern f32 D_8012D4A0;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBB4F0/func_800E1C00.s")
#else
// NONMATCHING: frame size (40 vs 32), stack slots, register choice, .rodata vs
// D_80125D9x labels and branch-likely vs plain branch differ
s32 func_800E1C00(ImageStruct* arg0, f32* arg1, f32 arg2, f32 arg3, f32* arg4)
{
    f32 limit;
    f32 dist;
    f32 w;
    f32 h;
    s16 val;

    limit = func_800E42C0() * (f32)D_8012D470.unk24;
    dist = func_800E3928((s32)arg1, (s32)arg4);
    ml_vec3f_copy(arg4, arg1);
    if (dist < 0.0f || limit < dist)
    {
        return 0;
    }
    if (D_8012D470.unk21 == 0 && D_8012D470.unk24 == 0x4E20)
    {
        w = (f32)arg0->unk4 * arg2;
        h = (f32)arg0->unk6 * arg3;
        if (w < h)
        {
            w = h;
        }
        if (!(limit * 0.15f < dist) && !(w / dist < 0.1f))
        {
            return 0;
        }
    }
    if (D_8012D470.unk80 == 0 && D_8012D470.unk78 != 0)
    {
        ((void (*)(s32))D_8012D470.unk78)(D_8012D470.unk7C);
    }
    if (D_8012D470.unk22 != 0)
    {
        if (limit - 500.0f < dist)
        {
            val = (s16)((D_8012D470.unk1C * (s32)((1.0f - (dist - (limit - 500.0f)) / 500.0f) * 256.0f)) / 256);
            D_8012D48C = val;
        }
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBB4F0/func_800E1DF4.s")
#else
// NONMATCHING: only register numbers and a little scheduling differ
extern u8 D_801231B0[];

#define GFXW(p, a, b) \
    { \
        Gfx *_g = (p); \
        _g->words.w0 = (a); \
        _g->words.w1 = (b); \
    }

void func_800E1DF4(Gfx **arg0, ImageStruct *arg1) {
    Gfx *gfx;

    gfx = *arg0;
    GFXW(gfx++, 0xDE000000, (u32)(D_801231B0 - 0x80000000));
    if (D_8012D470.unk1F == 0) {
        GFXW(gfx++, 0xE3001801, 0xC0);
    }
    GFXW(gfx++, 0xFA000000,
         ((*(u32 *)&D_8012D470.unk18 & 0xFF) << 8) | (D_8012D470.unk10 << 24) | ((D_8012D470.unk14 & 0xFF) << 16) |
             (D_8012D470.unk1C & 0xFF));
    GFXW(gfx++, 0xFB000000,
         (((D_8012D470.unkC & 0xFF) << 8) | (D_8012D470.unk4 << 24) | ((D_8012D470.unk8 & 0xFF) << 16)) | 0xFF);
    if (D_8012D470.unk1E > 0 && D_8012D470.unk1E < 5) {
        GFXW(gfx++, 0xD9FFFFFF, 1);
        switch (D_8012D470.unk1E) {
            case 1:
                GFXW(gfx++, 0xE200001C, 0x504A50);
                break;
            case 2:
                GFXW(gfx++, 0xE200001C, 0x504250);
                break;
            case 3:
                GFXW(gfx++, 0xE200001C, 0x504A70);
                D_8012D470.unk20 = 0x80;
                break;
            case 4:
                GFXW(gfx++, 0xE200001C, 0x504B70);
                break;
        }
    } else if (D_8012D470.unk1E == 5) {
        GFXW(gfx++, 0xE200001C, 0x504340);
    } else {
        GFXW(gfx++, 0xE200001C, 0x504240);
    }
    if (D_8012D470.unk20 != 0) {
        GFXW(gfx++, 0xE2001E01, 1);
        GFXW(gfx++, 0xF9000000, D_8012D470.unk20);
    }
    *arg0 = gfx;
}
#endif

extern void func_800F26B0(MtxF *, f32, f32, f32);
extern MtxF D_8012D4A8;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBB4F0/func_800E204C.s")
#else
// NONMATCHING: only register choice and fp operand order differ (same operations)
void func_800E204C(Gfx** arg0, ImageStruct* arg1)
{
    Gfx* temp_v1;

    if ((D_8012D470.unk0 == arg1->unk4 || D_8012D470.unk0 == 0) &&
        (D_8012D470.unk2 == arg1->unk6 || D_8012D470.unk2 == 0) &&
        (D_8012D470.unk2C == 1.0f) && (D_8012D470.unk30 == 1.0f))
    {
        return;
    }
    func_800F26B0(&D_8012D4A8,
                  D_8012D470.unk2C * (f32)D_8012D470.unk0 / (f32)arg1->unk4,
                  D_8012D470.unk30 * (f32)D_8012D470.unk2 / (f32)arg1->unk6,
                  1.0f);
    guMtxF2L(&D_8012D4A8, ((GraphicsBuffers *)arg0)->mtx);
    temp_v1 = ((GraphicsBuffers *)arg0)->gfx++;
    temp_v1->words.w0 = 0xDA380000;
    temp_v1->words.w1 = (u32)((GraphicsBuffers *)arg0)->mtx;
    ((GraphicsBuffers *)arg0)->mtx++;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBB4F0/func_800E2180.s")
#else
// NONMATCHING: only frame size (0x38 vs 0x30), stack slots, register choice and
// the order of the third Gfx word build vs the temp reload differ
void func_800E2180(Gfx** arg0, ImageStruct* arg1, s32 arg2) {
    Gfx* temp_v1;
    Gfx* temp_v1_2;
    Gfx* temp_v1_3;
    s16* temp_t2;
    void* temp_v0;

    temp_v1 = (*arg0)++;
    temp_v1->words.w0 = 0xDB060008;
    temp_v1->words.w1 = osVirtualToPhysical(func_800AF5D8(arg1));
    temp_v1_2 = (*arg0)++;
    temp_v1_2->words.w0 = 0xDB060004;
    temp_v1_2->words.w1 = osVirtualToPhysical(func_800AF5E4(arg1));
    temp_t2 = func_800AF5FC(arg1, arg2);
    temp_v0 = func_800AF5F0(arg1);
    temp_v1_3 = (*arg0)++;
    temp_v1_3->words.w0 = 0xDE000000;
    temp_v1_3->words.w1 = osVirtualToPhysical((u8*)temp_v0 + (temp_t2[2] * 8));
}
#endif

void func_800E2260(Gfx** arg0, ImageStruct* arg1) {
    if (((arg1->unk4 == D_8012D470.unk0) || (D_8012D470.unk0 == 0)) &&
        ((arg1->unk6 == D_8012D470.unk2) || (D_8012D470.unk2 == 0)) &&
        (D_8012D470.unk2C == 1.0f) && (D_8012D470.unk30 == 1.0f)) {
        return;
    }
    gSPPopMatrix((*arg0)++, G_MTX_MODELVIEW);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBB4F0/func_800E22F0.s")
#else
// NONMATCHING: only register choice, scheduling (D_8012D470 base hoisted above the
// prologue, lw in the beql delay slot) and beqzl vs beqz differ
void func_800E22F0(s32 arg0, s32 arg1) {
    Gfx* temp_v0;

    if ((D_8012D470.unk1F == 0) || (D_8012D470.unk20 != 0)) {
        temp_v0 = *(Gfx**)arg0;
        *(Gfx**)arg0 = temp_v0 + 1;
        temp_v0->words.w1 = 0;
        temp_v0->words.w0 = 0xE7000000;
        if (D_8012D470.unk1F == 0) {
            temp_v0 = *(Gfx**)arg0;
            *(Gfx**)arg0 = temp_v0 + 1;
            temp_v0->words.w1 = 0;
            temp_v0->words.w0 = 0xE3001801;
        }
        if (D_8012D470.unk20 != 0) {
            temp_v0 = *(Gfx**)arg0;
            *(Gfx**)arg0 = temp_v0 + 1;
            temp_v0->words.w1 = 0;
            temp_v0->words.w0 = 0xE2001E01;
        }
    }
    func_800E8078((Gfx**)arg0);
    func_800E23A4();
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBB4F0/func_800E23A4.s")
#else
// NONMATCHING: 0xFF is loaded twice (original once, with andi) and register numbers differ
void func_800E23A4(void) {
    s32 c;
    s32 w;

    c = 0xFF;
    D_8012D470.unk1C = (u8)c;
    w = D_8012D470.unk1C;
    D_8012D470.unk2 = 0;
    D_8012D470.unk30 = 1.0f;
    D_8012D470.unkC = 0;
    D_8012D470.unk8 = 0;
    D_8012D470.unk4 = 0;
    D_8012D470.unk23 = 0;
    D_8012D470.unk22 = 0;
    D_8012D470.unk20 = 0;
    D_8012D470.unk21 = 0;
    D_8012D470.unk1E = 0;
    D_8012D470.unk1F = c;
    D_8012D470.unk7C = 0;
    D_8012D470.unk78 = 0;
    D_8012D470.unk24 = 0x4E20;
    *(s32 *)&D_8012D470.unk18 = w;
    D_8012D470.unk14 = w;
    D_8012D470.unk10 = w;
    D_8012D470.unk0 = D_8012D470.unk2;
    D_8012D470.unk28 = 0.0f;
    D_8012D470.unk2C = D_8012D470.unk30;
    D_8012D470.unk34 = -10.0f;
}
#endif

void func_800E2434(s32 arg0) {
    D_8012D470.unk20 = arg0;
}

void func_800E2440(s32 arg0, s32 arg1, s32 arg2)
{
    func_800F31DC(&(D_8012D470.unk4), arg0, arg1, arg2);
}

void func_800E2478(s32 arg0) {
    func_800E24F8(arg0, arg0, arg0);
}

void func_800E249C(s32 arg0) {
    D_8012D470.unk24 = arg0;
}

void func_800E24A8(f32 arg0) {
    D_8012D470.unk34 = arg0;
}

void func_800E24B4(s32 arg0)
{
    D_8012D470.unk1F = arg0;
}

void func_800E24C0(s32 arg0) {
    D_8012D470.unk22 = arg0;
}

void func_800E24CC(s32 arg0) {
    D_8012D470.unk23 = arg0;
}

void func_800E24D8(s32 arg0) {
    D_8012D470.unk21 = arg0;
}

void func_800E24E4(s32 arg0, s32 arg1) {
    D_8012D470.unk78 = arg0;
    D_8012D470.unk7C = arg1;
}

void func_800E24F8(s32 arg0, s32 arg1, s32 arg2) {
    func_800F31DC(&D_8012D470.unk10, arg0, arg1, arg2);
}

void func_800E2530(f32 arg0) {
    D_8012D470.unk28 = arg0;
}

void func_800E253C(f32 arg0) {
    D_8012D470.unk30 = arg0;
    D_8012D470.unk2C = (f32)D_8012D470.unk30;
}

void func_800E2554(f32 arg0, f32 arg1) {
    D_8012D470.unk2C = arg0;
    D_8012D470.unk30 = arg1;
}

void func_800E2568(s32 arg0, s32 arg1) {
    D_8012D470.unk0 = arg0;
    D_8012D470.unk2 = arg1;
}

void func_800E257C(s32 arg0) {
    D_8012D470.unk1C = arg0;
}

void func_800E2588(u32 arg0) {
    D_8012D470.unk1E = arg0;
}

void func_800E2594(u32 arg0, void* arg1) {
    Gfx* temp_v1;
    Gfx* temp_v1_2;

    func_800E1DF4((Gfx**)arg0, (ImageStruct*)arg1);
    temp_v1 = (*((Gfx**)arg0))++;
    temp_v1->words.w0 = 0xDB060008;
    temp_v1->words.w1 = osVirtualToPhysical(func_800AF5D8((ImageStruct*)arg1));
    temp_v1_2 = (*((Gfx**)arg0))++;
    temp_v1_2->words.w0 = 0xDB060004;
    temp_v1_2->words.w1 = osVirtualToPhysical(func_800AF5E4((ImageStruct*)arg1));
    D_8012D4F0 = (ImageStruct*)arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBB4F0/func_800E2630.s")
#else
// NONMATCHING: only frame size (0x30 vs 0x28), stack slots, register choice and
// the order of the three colour-field loads differ
void func_800E2630(Gfx** arg0, ImageStruct* arg1, s32 arg2) {
    Gfx* temp_v1;
    s16* temp_t1;
    void* temp_v0;

    if (arg2 != D_8012D470.unk1C) {
        D_8012D470.unk1C = arg2;
        temp_v1 = (*arg0)++;
        temp_v1->words.w0 = 0xFA000000;
        temp_v1->words.w1 = (((*(u32*)&D_8012D470.unk18 & 0xFF) << 8) | (D_8012D470.unk10 << 24)) |
                            ((D_8012D470.unk14 & 0xFF) << 16) | (D_8012D470.unk1C & 0xFF);
    }
    func_800E204C(arg0, (ImageStruct*)D_8012D470.unk80);
    temp_t1 = func_800AF5FC((ImageStruct*)D_8012D470.unk80, arg1);
    temp_v0 = func_800AF5F0((ImageStruct*)D_8012D470.unk80);
    temp_v1 = (*arg0)++;
    temp_v1->words.w0 = 0xDE000000;
    temp_v1->words.w1 = osVirtualToPhysical((u8*)temp_v0 + (temp_t1[2] * 8));
    func_800E2260(arg0, (ImageStruct*)D_8012D470.unk80);
}
#endif

s32 func_800E2720(GraphicsBuffers* arg0, ImageStruct* arg1, s32 arg2, f32* arg3, f32* arg4, s32 arg5)
{
    f32 sx;
    f32 sy;
    f32 sz;
    f32 pos[3];
    Gfx* g;

    if (arg4 != NULL)
    {
        sx = arg4[0];
        sy = arg4[1];
        sz = arg4[2];
    }
    else
    {
        sx = sy = sz = 1.0f;
    }
    if (!func_800E1C00(D_8012D4F0, arg3, sx, sy, pos))
    {
        return 0;
    }
    mlMtxSet(func_800E401C());
    if (D_8012D498 != 0.0f)
    {
        mlMtxRotRoll(D_8012D498);
    }
    func_800191F8(pos[0], pos[1], pos[2]);
    if (arg4 != NULL || arg2 != 0)
    {
        mlMtxScale_xyz((arg2 != 0) ? -sx : sx, sy, sz);
    }
    mlMtxApply(arg0->mtx);
    g = arg0->gfx++;
    g->words.w0 = 0xDA380002;
    g->words.w1 = (u32)arg0->mtx;
    arg0->mtx++;
    func_800E2630((Gfx**)arg0, arg1, arg5);
    gSPPopMatrix(arg0->gfx++, G_MTX_MODELVIEW);
    return 1;
}

s32 func_800E28A4(GraphicsBuffers* arg0, ImageStruct* arg1, s32 arg2, f32* arg3, f32* arg4, f32* arg5, s32 arg6)
{
    f32 sx;
    f32 sy;
    f32 sz;
    f32 pos[3];
    Gfx* g;

    if (arg5 != NULL)
    {
        sx = arg5[0];
        sy = arg5[1];
        sz = arg5[2];
    }
    else
    {
        sx = sy = sz = 1.0f;
    }
    if (!func_800E1C00(D_8012D4F0, arg3, sx, sy, pos))
    {
        return 0;
    }
    func_80019CD4();
    func_800191F8(pos[0], pos[1], pos[2]);
    if (arg4 != NULL)
    {
        mlMtxRotatePYR(arg4[0], arg4[1], arg4[2]);
    }
    if (arg5 != NULL || arg2 != 0)
    {
        mlMtxScale_xyz((arg2 != 0) ? -sx : sx, sy, sz);
    }
    mlMtxApply(arg0->mtx);
    g = arg0->gfx++;
    g->words.w0 = 0xDA380002;
    g->words.w1 = (u32)arg0->mtx;
    arg0->mtx++;
    func_800E2630((Gfx**)arg0, arg1, arg6);
    gSPPopMatrix(arg0->gfx++, G_MTX_MODELVIEW);
    return 1;
}

void func_800E2A14(s32 arg0) {
    func_800E22F0(arg0, D_8012D470.unk80);
    D_8012D470.unk80 = 0;
}

void func_800E2A3C(Gfx** arg0, ImageStruct* arg1, s32 arg2) {
    func_800E1DF4(arg0, arg1);
    func_800E204C(arg0, arg1);
    func_800E2180(arg0, arg1, arg2);
    func_800E2260(arg0, arg1);
    func_800E22F0(arg0, arg1);
}

void func_800E2AA4(GraphicsBuffers* arg0, ImageStruct* arg1, s32 arg2, s32 arg3, f32* arg4, f32* arg5)
{
    f32 sx;
    f32 sy;
    f32 sz;
    f32 pos[3];
    Gfx* g;

    if (arg5 != NULL)
    {
        sx = arg5[0];
        sy = arg5[1];
        sz = arg5[2];
    }
    else
    {
        sx = sy = sz = 1.0f;
    }
    if (!func_800E1C00(arg1, arg4, sx, sy, pos))
    {
        func_800E23A4();
        return;
    }
    func_800E1DF4((Gfx**)arg0, arg1);
    mlMtxSet(func_800E401C());
    if (D_8012D498 != 0.0f)
    {
        mlMtxRotRoll(D_8012D498);
    }
    func_800191F8(pos[0], pos[1], pos[2]);
    if (arg5 != NULL || arg3 != 0)
    {
        mlMtxScale_xyz((arg3 != 0) ? -sx : sx, sy, sz);
    }
    mlMtxApply(arg0->mtx);
    g = arg0->gfx++;
    g->words.w0 = 0xDA380002;
    g->words.w1 = (u32)arg0->mtx;
    arg0->mtx++;
    func_800E204C((Gfx**)arg0, arg1);
    func_800E2180((Gfx**)arg0, arg1, arg2);
    func_800E2260((Gfx**)arg0, arg1);
    gSPPopMatrix(arg0->gfx++, G_MTX_MODELVIEW);
    func_800E22F0((s32)arg0, (s32)arg1);
}

void func_800E2C54(GraphicsBuffers* arg0, ImageStruct* arg1, s32 arg2, s32 arg3, f32* arg4, f32* arg5, f32* arg6)
{
    f32 sx;
    f32 sy;
    f32 sz;
    f32 pos[3];
    Gfx* g;

    if (arg6 != NULL)
    {
        sx = arg6[0];
        sy = arg6[1];
        sz = arg6[2];
    }
    else
    {
        sx = sy = sz = 1.0f;
    }
    if (!func_800E1C00(arg1, arg4, sx, sy, pos))
    {
        func_800E23A4();
        return;
    }
    func_800E1DF4((Gfx**)arg0, arg1);
    func_80019CD4();
    func_800191F8(pos[0], pos[1], pos[2]);
    if (arg5 != NULL)
    {
        mlMtxRotatePYR(arg5[0], arg5[1], arg5[2]);
    }
    if (arg6 != NULL || arg3 != 0)
    {
        mlMtxScale_xyz((arg3 != 0) ? -sx : sx, sy, sz);
    }
    mlMtxApply(arg0->mtx);
    g = arg0->gfx++;
    g->words.w0 = 0xDA380002;
    g->words.w1 = (u32)arg0->mtx;
    arg0->mtx++;
    func_800E204C((Gfx**)arg0, arg1);
    func_800E2180((Gfx**)arg0, arg1, arg2);
    func_800E2260((Gfx**)arg0, arg1);
    gSPPopMatrix(arg0->gfx++, G_MTX_MODELVIEW);
    func_800E22F0((s32)arg0, (s32)arg1);
}

f32 func_800E2DF0(void) {
    f32 scale;
    f32 ratio;

    scale = D_8012D470.unk2C;
    if (D_8012D470.unk23 != 0) {
        ratio = 1.3333334f / func_800A8AF0(func_800A89F8());
        scale = scale * ratio;
    }
    return scale;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBB4F0/func_800E2E48.s")
#else
// NONMATCHING: fp register choice, commutative mul.s operand order and scheduling differ
void func_800E2E48(GraphicsBuffers* arg0, ImageStruct* arg1, s32 arg2, s32* arg3)
{
    f32 pos[3];
    f32 sx;
    f32 sy;
    s32 w;
    s32 h;
    f32 scale;
    Gfx* g;

    func_800E42F0((GfxCtxPair_800E3220*)arg0, 0);
    func_800E1DF4((Gfx**)arg0, arg1);
    if (D_8012D470.unk0 != 0)
    {
        w = D_8012D470.unk0;
    }
    else
    {
        w = arg1->unk8 * 4;
    }
    if (D_8012D470.unk2 != 0)
    {
        h = D_8012D470.unk2;
    }
    else
    {
        h = arg1->unkA * 4;
    }
    scale = func_800E2DF0();
    sx = scale * (f32)w / (f32)arg1->unk8;
    sy = D_8012D470.unk30 * (f32)h / (f32)arg1->unkA;
    ml_vec3f_assign_value(pos, (f32)(arg3[0] - 0x260), (f32)(0x1C8 - arg3[1]), D_8012D470.unk34);
    func_80019CD4();
    func_800191F8(pos[0], pos[1], pos[2]);
    if (D_8012D498 != 0.0f)
    {
        mlMtxRotRoll(D_8012D498);
    }
    if (!(w == arg1->unk4 && h == arg1->unk6 && scale == 1.0f && D_8012D4A0 == 1.0f))
    {
        mlMtxScale_xyz(sx * (f32)arg1->unk8 / (f32)arg1->unk4, sy * (f32)arg1->unkA / (f32)arg1->unk6, 1.0f);
    }
    mlMtxApply(arg0->mtx);
    g = arg0->gfx++;
    g->words.w0 = 0xDA380002;
    g->words.w1 = (u32)arg0->mtx;
    arg0->mtx++;
    func_800E2180((Gfx**)arg0, arg1, arg2);
    gSPPopMatrix(arg0->gfx++, G_MTX_MODELVIEW);
    func_800E22F0((s32)arg0, (s32)arg1);
    func_800E4640((Gfx**)arg0);
}
#endif

void draw_2D_Image(GraphicsBuffers* arg0, ImageStruct* arg1, s32 arg2, s32* arg3)
{
    s32 pad;
    s32 coords[2];
    f32 temp_f0;
    s32 var_a0;
    s32 var_v1;
    s16* temp_v0;

    temp_v0 = func_800AF5FC(arg1, arg2);
    if ((temp_v0[0] == 0) && (temp_v0[1] == 0))
    {
        temp_f0 = func_800E2DF0();
        if (D_8012D470.unk0 != 0)
        {
            var_a0 = D_8012D470.unk0; //Width
        }
        else
        {
            var_a0 = arg1->unk8 * 4;
        }
        if (D_8012D470.unk2 != 0)
        {
            var_v1 = D_8012D470.unk2; //Height
        }
        else
        {
            var_v1 = arg1->unkA * 4;
        }
        coords[0] = (arg3[0] - ((temp_f0 * var_a0) / 2));
        coords[1] = (arg3[1] - ((D_8012D470.unk30 * var_v1) / 2));
    }
    else
    {
        coords[0] = arg3[0];
        coords[1] = arg3[1];
    }
    func_800E2E48(arg0, arg1, arg2, coords);
}

void func_800E3220(Gfx** arg0, ImageStruct* arg1) {
    Gfx* temp_v1;
    Gfx* temp_v1_2;

    func_800E1DF4(arg0, arg1);
    temp_v1 = (*arg0)++;
    temp_v1->words.w0 = 0xDB060008;
    temp_v1->words.w1 = osVirtualToPhysical(func_800AF5D8(arg1));
    temp_v1_2 = (*arg0)++;
    temp_v1_2->words.w0 = 0xDB060004;
    temp_v1_2->words.w1 = osVirtualToPhysical(func_800AF5E4(arg1));
    D_8012D4F4 = arg1;
    func_800E42F0((GfxCtxPair_800E3220*)arg0, 0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBB4F0/func_800E32CC.s")
#else
// NONMATCHING: frame size (0x60 vs 0x68), stack slots, register choice, scheduling and commutative mul.s order differ
void func_800E32CC(Gfx** arg0, ImageStruct* arg1, s32* arg2, s32* arg3)
{
    GraphicsBuffers* gb;
    s16* sp;
    void* base;
    Gfx* g;
    f32 pos[3];
    f32 sx;
    f32 sy;
    s32 w;
    s32 h;

    gb = (GraphicsBuffers*)arg0;
    sp = func_800AF5FC((ImageStruct*)D_8012D470.unk80, arg1);
    if ((s32)arg3 != D_8012D470.unk1C)
    {
        D_8012D470.unk1C = (s32)arg3;
        g = gb->gfx++;
        g->words.w0 = 0xFA000000;
        g->words.w1 = (((*(u32*)&D_8012D470.unk18 & 0xFF) << 8) | (D_8012D470.unk10 << 24)) |
                      ((D_8012D470.unk14 & 0xFF) << 16) | (D_8012D470.unk1C & 0xFF);
    }
    if (D_8012D470.unk0 != 0)
    {
        w = D_8012D470.unk0;
    }
    else
    {
        w = ((ImageStruct*)D_8012D470.unk80)->unk8 * 4;
    }
    if (D_8012D470.unk2 != 0)
    {
        h = D_8012D470.unk2;
    }
    else
    {
        h = ((ImageStruct*)D_8012D470.unk80)->unkA * 4;
    }
    sx = D_8012D470.unk2C * (f32)w / (f32)((ImageStruct*)D_8012D470.unk80)->unk8;
    sy = D_8012D470.unk30 * (f32)h / (f32)((ImageStruct*)D_8012D470.unk80)->unkA;
    ml_vec3f_assign_value(pos, (f32)sp[0] * sx + (f32)(arg2[0] - 0x260), (f32)(0x1C8 - arg2[1]) - (f32)sp[1] * sy, -10.0f);
    func_80019CD4();
    func_800191F8(pos[0], pos[1], pos[2]);
    if (D_8012D470.unk28 != 0.0f)
    {
        mlMtxRotRoll(D_8012D470.unk28);
    }
    if (!(w == ((ImageStruct*)D_8012D470.unk80)->unk4 && h == ((ImageStruct*)D_8012D470.unk80)->unk6 &&
          D_8012D470.unk2C == 1.0f && D_8012D470.unk30 == 1.0f))
    {
        mlMtxScale_xyz(sx * (f32)((ImageStruct*)D_8012D470.unk80)->unk8 / (f32)((ImageStruct*)D_8012D470.unk80)->unk4,
                       sy * (f32)((ImageStruct*)D_8012D470.unk80)->unkA / (f32)((ImageStruct*)D_8012D470.unk80)->unk6,
                       1.0f);
    }
    mlMtxApply(gb->mtx);
    g = gb->gfx++;
    g->words.w0 = 0xDA380002;
    g->words.w1 = (u32)gb->mtx;
    gb->mtx++;
    base = func_800AF5F0((ImageStruct*)D_8012D470.unk80);
    g = gb->gfx++;
    g->words.w0 = 0xDE000000;
    g->words.w1 = osVirtualToPhysical((u8*)base + (sp[2] * 8));
    gSPPopMatrix(gb->gfx++, G_MTX_MODELVIEW);
}
#endif

void func_800E35E0(Gfx** arg0, ImageStruct* arg1, s32* arg2, s32* arg3) {
    s32 w;
    s32 h;
    s32 coords[2];

    if (D_8012D470.unk0 != 0) {
        w = D_8012D470.unk0;
    } else {
        w = ((ImageStruct*)D_8012D470.unk84)->unk8 * 4;
    }
    if (D_8012D470.unk2 != 0) {
        h = D_8012D470.unk2;
    } else {
        h = ((ImageStruct*)D_8012D470.unk84)->unkA * 4;
    }
    coords[0] = arg2[0] - (w / 2);
    coords[1] = arg2[1] - (h / 2);
    func_800E32CC(arg0, arg1, coords, arg3);
}

void func_800E368C(s32 arg0) {
    func_800E22F0(arg0, D_8012D470.unk84);
    D_8012D470.unk84 = 0;
    func_800E4640(arg0);
}