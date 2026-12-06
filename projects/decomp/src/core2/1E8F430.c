#include "core2/1E8F430.h"


typedef struct {
    /* 0x0 */   s16 coordX;
    /* 0x2 */   s16 coordY;
    /* 0x4 */   s16 unk4;
    /* 0x6 */   u8 unk6_4 : 4;
    /* 0x6 */   u8 unk6_3 : 1;
    /* 0x6 */   u8 unk6_2 : 1;
    /* 0x6 */   u8 unk6_1 : 1;
    /* 0x6 */   u8 unk6_0 : 1;
    /* 0x7 */   u8 unk7;
    /* 0x8 */   f32 unk8;
    /* 0xC */   char* text;
    /* 0x10 */  u8 unk10;
    /* 0x11 */  u8 unk11;
    /* 0x12 */  u8 unk12;
    /* 0x13 */  u8 unk13;
} UNKTEXTSTRUCT;

typedef struct {
    Vector* unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    s16 unk14;
    u8 pad16[2];
    f32 unk18;
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
    u8 unk1F;
    u8 unk20;
    u8 unk21;
    s16 unk22;
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27;
    s16 unk28;
    s16 unk2A;
} UNK80128180;
extern UNK80128180 D_80128180;

/* prototypes for this file's not-yet-decompiled functions */
void func_800B5C7C(s32);
s32 func_800B5E74(u8);
s32 func_800B5FE4();
void func_800B60C0(GraphicsBuffers*, f32*, f32*, f32);
void func_800B7174(UNKTEXTSTRUCT*);
void func_800B71F4(GraphicsBuffers*, UNKTEXTSTRUCT*);
void func_800B7A98(void);

/* prototypes for the functions and data this file calls */
extern u8 D_801281B0[];
extern u8 D_801281A4[];
s32 func_800D35D0(s32, s32);
s32 func_800D3574(s32);
s32 func_800D35BC(s32);
void func_800E79E8(Gfx**);
void func_800E7A4C(Gfx**);
s32 func_800D3724(s32);
void func_800E76A4(Gfx**, s32);
void func_800E7778(Gfx**, u32);
void func_800E7828(Gfx**, u8*);
void func_800E78C8(Gfx**, u32);
void func_800E7928(Gfx**, u32);
void func_800E7988(Gfx**, u32);
void func_800E7A2C(Gfx**);
void func_800F2EBC(u8*, u8*);

extern s32 D_80127128;
extern s32 D_801282B0[2];

extern u8 D_8011A5C2[][2];
extern u8 D_80128151[];

void func_800B5B40(void)
{
    int index;
    for (index = 0; index < 0x28; index++)
    {
        func_800B58D4(D_80128151[index]);
        D_80128151[index] = 0;
    }
}

void func_800B5B88(void)
{
    int index;
    for (index = 0; index < 0x28; index++)
    {
        D_80128151[index] = func_800B5758(D_8011A5C2[index][1]);
    }
}

s32 func_800B5BE4(s32 arg0) {
    return func_800B56D0(D_80128151[arg0-1]);
}

void* func_800B5C10(s32 arg0, s32 arg1, s32* arg2, s32* arg3)
{
    s32 temp_v0;
    s32* sp18;

    temp_v0 = func_800D3524(arg0);
    sp18 = func_800B0D6C(temp_v0, arg1);
    *arg2 = func_800B0D58(temp_v0);
    *arg3 = sp18[1] + func_800B0D60(temp_v0);
    return sp18;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8F430/func_800B5C7C.s")
#else
// NONMATCHING: row pointer is a pointer IV (base hoisted) instead of offset IV + base re-added per row; register numbers
void func_800B5C7C(s32 arg0)
{
    s32 i;
    s32 j;
    s32 val;
    u8* p;

    D_80128180.unk8 = arg0 - 1;
    p = D_801281B0;
    val = 0;
    for (i = 0; i < arg0; i++) {
        for (j = 0; j < 0x20; j++) {
            p[i * 0x20 + j] = val / D_80128180.unk8;
        }
        val += 0xFF;
    }
    osWritebackDCache(D_801281B0, arg0 << 5);
}
#endif

void func_800B5DD4()
{
    func_800B5C7C(0x8);
}

void func_800B5DF4(void) {
}

void func_800B5DFC(void) {
}

void func_800B5E04(void)
{
    if (D_80128180.unk0 != NULL) {
        vector_free(D_80128180.unk0);
        D_80128180.unk0 = NULL;
    }
}

void func_800B5E3C(void) {
    if (D_80128180.unk0 != 0) {
        D_80128180.unk0 = vector_defrag(D_80128180.unk0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8F430/func_800B5E74.s")
#else
// NONMATCHING: jump-table labels (.rodata vs jtbl_80125640/80125660, inner table lw offset 32)
s32 func_800B5E74(u8 arg0) {
    s32 state = D_80128180.unk1C;
    D_80128180.unk1C = 0;
    switch (state) {
    case 2:
        D_80128180.unk24 = arg0;
        D_80128180.unk1C = 3;
        break;
    case 3:
        D_80128180.unk25 = arg0;
        D_80128180.unk1C = 4;
        break;
    case 4:
        D_80128180.unk26 = arg0;
        break;
    case 5:
        D_80128180.unk27 = arg0;
        break;
    case 6:
        D_80128180.unk28 = arg0;
        D_80128180.unk1C = 7;
        break;
    case 7:
        D_80128180.unk28 = D_80128180.unk28 | (arg0 << 8);
        D_80128180.unk1C = 8;
        break;
    case 8:
        D_80128180.unk2A = arg0;
        break;
    case 1:
        switch (arg0) {
        case 0x6C:
            D_80128180.unk1E = 0;
            break;
        case 0x68:
            D_80128180.unk1E = 1;
            break;
        case 0x6A:
            D_80128180.unk20 = 2;
            D_80128180.unk1D = 0;
            break;
        case 0x61:
            D_80128180.unk1C = 5;
            break;
        case 0x63:
            D_80128180.unk1C = 2;
            break;
        case 0x69:
            D_80128180.unk1C = 6;
            break;
        case 0x70:
            break;
        case 0x62:
        case 0x64:
        case 0x65:
        case 0x66:
        case 0x67:
        case 0x6B:
        case 0x6D:
        case 0x6E:
        case 0x6F:
        default:
            return 0;
        }
        break;
    default:
        switch (arg0) {
        case 0xFD:
            D_80128180.unk1C = 1;
            break;
        case 0xFE:
            D_80128180.unk1D = 1;
            break;
        case 0xFF:
            D_80128180.unk1D = 2;
            break;
        default:
            return 0x21;
        }
        break;
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8F430/func_800B5FE4.s")
#else
// NONMATCHING: unused arg2's home store is scheduled first and its a2 reused for the D_80128180 base (original: v1)
s32 func_800B5FE4(arg0, arg1, arg2, arg3) u8 arg0; f32* arg1; s32 arg2; s32 arg3;
{
    s32 c;
    s32 pad;

    if (D_80128180.unk1C == 0) {
        c = func_800D35D0(D_80128180.unk20, arg0);
        if (c != -1) {
            return c;
        }
        if (arg0 == 0x20) {
            if (D_80128180.unk21 != 0) {
                c = func_800D35BC(D_80128180.unk20);
            } else {
                c = func_800D3574(D_80128180.unk20);
            }
            *arg1 += (f32)c * *(f32*)&arg3;
            return -1;
        }
    }
    if (func_800B5E74(arg0)) {
        return -1;
    }
    return -1;
}
#endif

void func_800AF5B0(ImageStruct*, s32*, s32*);

void func_800B60C0(GraphicsBuffers* arg0, f32* arg1, f32* arg2, f32 arg3)
{
    f32 x;
    f32 y;
    s32 w4;
    s32 h4;
    s32 w;
    s32 h;
    ImageStruct* img;
    s32 pts[2];

    img = asset_load(D_80128180.unk28);
    func_800AF5B0(img, &w, &h);
    w4 = w / 4;
    h4 = h / 4;
    if (D_80128180.unk1F == 0) {
        *arg1 -= ((f32)w4 * 0.5f) * arg3;
        D_80128180.unk1F = 1;
    }
    x = *arg1;
    y = *arg2;
    if (D_80128180.unk1E != 0) {
        x += rand_fBounded(-1.0f, 1.0f) * arg3;
        y += rand_fBounded(-1.0f, 1.0f) * arg3;
    }
    y -= ((f32)h4 * 0.5f) * arg3;
    pts[0] = x * 4.0f;
    pts[1] = y * 4.0f;
    func_800E257C(D_80128180.unk27);
    func_800E24F8(D_80128180.unk24, D_80128180.unk25, D_80128180.unk26);
    func_800E2568(w, h);
    func_800E253C(arg3);
    func_800E7988((Gfx**)arg0, 0x80000);
    func_800E2E48(arg0, img, D_80128180.unk2A - 1, pts);
    *arg1 += (f32)w4 * arg3;
    func_800E7A2C((Gfx**)arg0);
    func_800E7988((Gfx**)arg0, 0);
    D_80128180.unk2A = 0;
    D_80128180.unk28 = D_80128180.unk2A;
}

void func_800E7694(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8F430/func_800B62CC.s")
#else
// NONMATCHING: registers, frame size (328 vs 336), scale reloaded from its arg slot instead of kept in $f18, tile-load case order/scheduling, signed-clamp branches in the texture rect s/t folded into plain shifts
void func_800B62CC(GraphicsBuffers *arg0, s32 arg1, f32 *px, f32 *py, f32 scale) {
    s32 idx;
    u8 *g;
    s32 sp144;
    s32 sp140;
    f32 charW;
    f32 x;
    f32 y;
    f32 y0;
    Gfx *gfx;

    idx = func_800B5FE4((u8)arg1, px, py, *(s32 *)&scale);
    if (D_80128180.unk28 != 0 && D_80128180.unk2A != 0) {
        func_800B60C0(arg0, px, py, scale);
        *(s32 *)&D_80128180.unk4 = func_800D3724(D_80128180.unk20);
        return;
    }
    if (idx < 0) {
        return;
    }
    func_800E7828((Gfx **)arg0, D_801281A4);
    gfx = arg0->gfx;
    g = func_800B5C10(D_80128180.unk20, idx, &sp144, &sp140);
    if (D_80128180.unk21) {
        charW = (f32)func_800D35BC(D_80128180.unk20);
    } else {
        charW = (f32)(u32)g[2];
    }
    if (!D_80128180.unk1F) {
        *px -= charW * 0.5f * scale;
        D_80128180.unk1F = 1;
    }
    x = *px;
    y = *py;
    if (D_80128180.unk1E) {
        x += rand_fBounded(-1.0f, 1.0f) * scale;
        y += rand_fBounded(-1.0f, 1.0f) * scale;
    }
    y0 = y;
    x += (charW - (f32)(u32)g[2]) * 0.5f * scale;
    y -= (f32)(u32)g[1] * 0.5f * scale;
    if (sp144 == 0x800) {
        gDPLoadTextureTile(gfx++, OS_K0_TO_PHYSICAL(sp140), G_IM_FMT_RGBA, G_IM_SIZ_32b, g[0], g[1], 0, 0, g[2] - 1, g[3] - 1, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
    } else if (sp144 == 0x200) {
        gDPLoadTextureTile(gfx++, OS_K0_TO_PHYSICAL(sp140), G_IM_FMT_IA, G_IM_SIZ_16b, g[0], g[1], 0, 0, g[2] - 1, g[3] - 1, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
    } else if (sp144 == 0x100) {
        gDPLoadTextureTile(gfx++, OS_K0_TO_PHYSICAL(sp140), G_IM_FMT_IA, G_IM_SIZ_8b, g[0], g[1], 0, 0, g[2] - 1, g[3] - 1, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
    } else if (sp144 == 0x40) {
        gDPLoadTextureTile(gfx++, OS_K0_TO_PHYSICAL(sp140), G_IM_FMT_I, G_IM_SIZ_8b, g[0], g[1], 0, 0, g[2] - 1, g[3] - 1, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
    } else if (sp144 == 0x20) {
        gDPLoadTextureTile_4b(gfx++, OS_K0_TO_PHYSICAL(sp140), G_IM_FMT_I, g[0], g[1], 0, 0, g[2] - 1, g[3] - 1, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
    } else if (sp144 == 0x4) {
        gDPLoadTextureTile(gfx++, OS_K0_TO_PHYSICAL(sp140), G_IM_FMT_CI, G_IM_SIZ_8b, g[0], g[1], 0, 0, g[2] - 1, g[3] - 1, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
    }
    if (D_80128180.unk22 != -0x7FFF) {
        s32 a = (s32)((f32)D_80128180.unk22 - y0 - (f32)D_80128180.unk8);
        s32 b = -a;

        if (b < 0) {
            b = 0;
        }
        if (D_80128180.unk8 < b) {
            b = D_80128180.unk8;
        }
        if (a < 0) {
            a = 0;
        }
        gDPSetTextureImage(gfx++, G_IM_FMT_I, G_IM_SIZ_8b, 32, OS_K0_TO_PHYSICAL(D_801281B0));
        gDPSetTile(gfx++, G_IM_FMT_I, G_IM_SIZ_8b, (g[2] + 8) >> 3, 0x100, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
        gDPLoadSync(gfx++);
        gDPLoadTile(gfx++, G_TX_LOADTILE, 0, b << 2, g[2] << 2, D_80128180.unk8 << 2);
        gDPPipeSync(gfx++);
        gDPSetTile(gfx++, G_IM_FMT_I, G_IM_SIZ_8b, (g[2] + 8) >> 3, 0x100, 1, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
        gDPSetTileSize(gfx++, 1, 0, (b + a) << 2, g[2] << 2, (D_80128180.unk8 + a) << 2);
    }
    {
        s16 lrx = (s16)(s32)(((f32)(u32)g[2] * scale + x) * 4.0f);
        s16 lry = (s16)(s32)(((f32)(u32)g[3] * scale + y) * 4.0f);
        s32 ulxr = (s32)(x * 4.0f);
        s16 ulx = (s16)ulxr;
        s32 ulyr = (s32)(y * 4.0f);
        s16 uly = (s16)ulyr;
        s32 dsdx = (s32)(1024.0f / scale);
        s32 tx = 0;
        s32 ty = 0;

        if (ulx < 0) {
            tx = (ulx * (s16)dsdx) >> 7;
        }
        if (ulyr < 0) {
            ty = (uly * (s16)dsdx) >> 7;
        }
        gSPTextureRectangle(gfx++, (ulx > 0 ? ulx : 0), (uly > 0 ? uly : 0), (lrx > 0 ? lrx : 0), (lry > 0 ? lry : 0), 0, -tx, -ty, dsdx, dsdx);
    }
    *px += charW * scale;
    arg0->gfx = gfx;
    func_800E7694();
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8F430/func_800B7174.s")
#else
// NONMATCHING: register allocation only
typedef struct {
    /* 0x0 */ s16 coordX;
    /* 0x2 */ s16 coordY;
    /* 0x4 */ u32 pad4 : 20;
    /* 0x4 */ u32 bit11 : 1;
    /* 0x4 */ u32 bit10 : 1;
    /* 0x4 */ u32 bit9 : 1;
    /* 0x4 */ u32 pad5 : 9;
    /* 0x8 */ u8 pad8[8];
    /* 0x10 */ u8 color[4];
} UNKBTEXTPARAMS;

void func_800B7174(UNKTEXTSTRUCT* arg0)
{
    u8* base;
    UNKBTEXTPARAMS* p;

    base = (u8*)arg0;
    p = (UNKBTEXTPARAMS*)arg0;
    D_80128180.unk1D = 0;
    D_80128180.unk1C = 0;
    D_80128180.unk1F = 0;
    D_80128180.unk20 = (u32)*(u16*)(base + 0x6) >> 12;
    D_80128180.unk22 = *(s16*)(base + 0x4);
    D_80128180.unk21 = p->bit11;
    D_80128180.unk2A = 0;
    D_80128180.unk1E = p->bit9;
    D_80128180.unk28 = D_80128180.unk2A;
    func_800F2EBC(D_801281A4, p->color);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8F430/func_800B71F4.s")
#else
// NONMATCHING: registers, spill slots and instruction scheduling only
void func_800B71F4(GraphicsBuffers* arg0, UNKTEXTSTRUCT* arg1)
{
    Gfx** gfx;
    s32 mode;
    s32 tex;
    s32 tex2;

    gfx = (Gfx**)arg0;
    mode = 0;
    if ((u32)*(u16*)((u8*)arg1 + 0x6) >> 12 == 1) {
        mode = 0x2000;
    }
    func_800E78C8(gfx, mode);
    if (*(s16*)((u8*)arg1 + 0x4) != -0x7FFF) {
        func_800E7778(gfx, 0x100000);
        func_800E76A4(gfx, 1);
    } else {
        func_800E7778(gfx, 0);
        func_800E76A4(gfx, 0);
    }
    func_800E7828(gfx, (u8*)arg1 + 0x10);
    tex = func_800D3524((u32)*(u16*)((u8*)arg1 + 0x6) >> 12);
    mode = func_800B0D58((unkStruct800B0D58*)tex);
    if (mode & 5) {
        tex2 = func_800B0D60((unkStruct800B0D58*)tex);
        func_800E7928(gfx, 0x8000);
        if (mode & 1) {
            gDPSetTextureImage((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, tex2);
            gDPTileSync((*gfx)++);
            gDPSetTile((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_4b, 0, 0x100, G_TX_LOADTILE,
                0, 0, 0, 0, 0, 0, 0);
            gDPLoadSync((*gfx)++);
            gDPLoadTLUTCmd((*gfx)++, G_TX_LOADTILE, 15);
            gDPPipeSync((*gfx)++);
        } else {
            gDPSetTextureImage((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, tex2);
            gDPTileSync((*gfx)++);
            gDPSetTile((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_4b, 0, 0x100, G_TX_LOADTILE,
                0, 0, 0, 0, 0, 0, 0);
            gDPLoadSync((*gfx)++);
            gDPLoadTLUTCmd((*gfx)++, G_TX_LOADTILE, 255);
            gDPPipeSync((*gfx)++);
        }
    } else {
        func_800E7928(gfx, 0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8F430/func_800B7448.s")
#else
// NONMATCHING: registers, frame size 152 vs 144, rect word order/scheduling, text[i] load CSE'd into a1
typedef struct {
    /* 0x0 */ s16 coordX;
    /* 0x2 */ s16 coordY;
    /* 0x4 */ u32 pad4 : 21;
    /* 0x4 */ u32 bit10 : 1;
    /* 0x4 */ u32 pad5 : 10;
} UNKB7448FLAGS;

void func_800B62CC(GraphicsBuffers*, s32, f32*, f32*, f32);
extern u8 D_8011A620[];

void func_800B7448(GraphicsBuffers* arg0)
{
    UNKTEXTSTRUCT* cur;
    UNKTEXTSTRUCT* end;
    s32 i;
    s32 half;
    f32 shadow;
    f32 px;
    f32 py;
    f32 lrx;
    f32 lry;
    f32 ulx;
    f32 uly;
    Gfx* g;
    Gfx** gfx;

    gfx = (Gfx**)arg0;
    if (D_80128180.unk0 != NULL && vector_size(D_80128180.unk0) > 0) {
        func_800E79E8(gfx);
        func_800E7988(gfx, 0);
        cur = vector_begin(D_80128180.unk0);
        end = vector_end(D_80128180.unk0);
        for (; cur < end; cur++) {
            *(s32*)&D_80128180.unk4 = func_800D3724((u32)*(u16*)((u8*)cur + 6) >> 12);
            if (*(s32*)&D_80128180.unk4 == 0) {
                continue;
            }
            i = 0;
            px = (f32)cur->coordX;
            py = (f32)cur->coordY;
            if (((UNKB7448FLAGS*)cur)->bit10) {
                half = func_800D35BC((u32)*(u16*)((u8*)cur + 6) >> 12);
                shadow = (f32)((string_length(cur->text) - 1) * half);
                func_800E7828(gfx, D_8011A620);
                func_800E7778(gfx, 0);
                func_800E76A4(gfx, 2);
                g = (*gfx)++;
                half = half / 2;
                lrx = px + shadow + (f32)half;
                lry = (f32)half + py + 1.0f;
                lrx = (0.0f < lrx) ? lrx : 0.0f;
                lry = (0.0f < lry) ? lry : 0.0f;
                g->words.w0 = 0xF6000000 | (((u32)lrx & 0x3FF) << 14) | (((u32)lry & 0x3FF) << 2);
                ulx = px - (f32)half;
                ulx = (1.0f < ulx) ? ulx - 1.0f : 0.0f;
                uly = py - (f32)half;
                uly = (1.0f < uly) ? uly - 1.0f : 0.0f;
                g->words.w1 = (((u32)ulx & 0x3FF) << 14) | (((u32)uly & 0x3FF) << 2);
                func_800E7694();
            }
            func_800B71F4(arg0, cur);
            func_800B7174(cur);
            while (cur->text[i] != 0 || D_80128180.unk1D != 0 || D_80128180.unk1C != 0) {
                func_800B62CC(arg0, cur->text[i], &px, &py, cur->unk8);
                if (*(s32*)&D_80128180.unk4 == 0) {
                    break;
                }
                i++;
            }
        }
        func_800E7A4C(gfx);
        vector_clear(D_80128180.unk0);
    }
    func_800B7A98();
}
#endif

void func_800B798C(s32 coordX, s32 coordY, char* text)
{
    UNKTEXTSTRUCT* textStruct;

    if (text != 0)
    {
        if (D_80128180.unk0 == NULL)
        {
            D_80128180.unk0 = vector_new(sizeof(UNKTEXTSTRUCT), 8U);
        }
        textStruct = vector_push_back(&D_80128180);
        textStruct->coordX = coordX;
        textStruct->coordY = coordY;
        textStruct->text = text;
        textStruct->unk6_4 = D_80128180.unk11;
        textStruct->unk6_3 = D_80128180.unk12;
        textStruct->unk6_2 = D_80128180.unk10;
        textStruct->unk6_1 = D_80128180.unk13;
        textStruct->unk4 = D_80128180.unk14;
        textStruct->unk8 = D_80128180.unk18;
        textStruct->unk10 = D_80128180.unkC;
        textStruct->unk11 = D_80128180.unkD;
        textStruct->unk12 = D_80128180.unkE;
        textStruct->unk13 = D_80128180.unkF;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8F430/func_800B7A98.s")
#else
// NONMATCHING: registers only (v0 vs v1 base register)
void func_800B7A98(void)
{
    u8* base;

    base = (u8*)&D_80128180;
    base[0xF] = 0xFF;
    base[0xE] = 0xFF;
    base[0xD] = 0xFF;
    base[0xC] = 0xFF;
    base[0x13] = 0;
    base[0x10] = 0;
    base[0x12] = 0;
    base[0x11] = 0;
    *(s16*)(base + 0x14) = -0x7FFF;
    *(f32*)(base + 0x18) = 1.0f;
}
#endif

void func_800B7ADC(s32 arg0) {
    D_80128180.unkF = arg0;
}

void func_800B7AE8(s32 arg0) {
    if (arg0 != 0) {
        D_80128180.unk10 = 1;
    }
    else {
        D_80128180.unk10 = 0;
    }
    if (arg0 != 0) {
        func_800B7B68(1);
    }
}

void func_800B7B2C(s32 arg0) {
    D_80128180.unk14 = arg0;
}

void func_800B7B38(s32 arg0) {
    D_80128180.unk11 = arg0;
}

void func_800B7B44(s32 arg0)
{
    if (arg0 != 0)
    {
        D_80128180.unk13 = 1;
        return;
    }
    D_80128180.unk13 = 0;
}

void func_800B7B68(s32 arg0)
{
    if (arg0 != 0)
    {
        D_80128180.unk12 = 1;
        return;
    }
    D_80128180.unk12 = 0;
}

//Set Text Colors
void func_800B7B8C(s32 arg0, s32 arg1, s32 arg2) {
    D_80128180.unkC = arg0;
    D_80128180.unkD = arg1;
    D_80128180.unkE = arg2;
}

void func_800B7BA4(f32 arg0) {
    D_80128180.unk18 = arg0;
}

void func_800B7BB0(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_entrypoint_1(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_entrypoint_1(D_801282B0[1]);
    }
    if (D_80127128 != 0) {
        func_800B956C();
    }
}

s32 func_800B7C10(void)
{
    if (D_801282B0[0] == 0) {
        D_801282B0[0] = _fxleaves_entrypoint_4(0x32);
    }
    return D_801282B0[0];
}

s32 func_800B7C54(void) {
    if (D_801282B0[1] == 0) {
        D_801282B0[1] = _fxrain_entrypoint_5(0x1E);
    }
    return D_801282B0[1];
}

s32 func_800B7C98()
{
    return D_801282B0[1];
}

void func_800B7CA4()
{
    func_800B9038();
}

void func_800B7CC4(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_entrypoint_3(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_entrypoint_4(D_801282B0[1]);
    }
    func_800B8FEC();
}

void func_800B7D14(void) {
    D_801282B0[0] = 0;
    D_801282B0[1] = 0;
}

void func_800B7D28(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_entrypoint_5(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_entrypoint_7(D_801282B0[1]);
    }
    func_800B90C8();
}

void func_800B7D78(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_entrypoint_6(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_entrypoint_8(D_801282B0[1]);
    }
    func_800B90E8();
}

void func_800B7DC8(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_entrypoint_0(D_801282B0[0]);
        _fxleaves_entrypoint_6(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_entrypoint_0(D_801282B0[1]);
        _fxrain_entrypoint_8(D_801282B0[1]);
    }
    func_800B8FE0();
    func_800B90E8();
}

void func_800B7E38(void)
{
    if (D_801282B0[0] != 0) {
        _fxleaves_entrypoint_7(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_entrypoint_9(D_801282B0[1]);
    }
    if (D_80127128 != 0) {
        func_800B9170();
    }
}