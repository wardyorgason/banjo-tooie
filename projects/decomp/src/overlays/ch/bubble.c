#include "common.h"

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bubble/chbubble_entrypoint_0.s")
#else
// NONMATCHING: stack layout (frame 280 vs 264), register numbers, &gfx CSE'd into a spilled a0
typedef struct {
    Gfx* gfx;
    Mtx* mtx;
    Vtx* vtx;
} BubbleGfxCtx;

extern f32 ml_vec3f_distance_sq(f32*, f32*);
extern void ml_vec3f_copy(f32*, f32*);
extern void func_800E3980(f32*);
extern void* func_800E401C(void);
extern void mlMtxSet(void*);
extern void mlMtxApply(void*);
extern void func_800191F8(f32, f32, f32);
extern int func_800E4140(s32, s32);
extern void* asset_load(s32);
extern s32 func_80014F00(void);
extern void func_800AF614(s32, void*, s32, s32, s32, s32, s32, s32*, s32*);

#define BUBBLE_RAW(a, b) \
    { Gfx* _g = gfx++; _g->words.w0 = (a); _g->words.w1 = (b); }

s32 chbubble_entrypoint_0(s32 arg0, f32* arg1, f32* arg2, f32 arg3, f32 arg4)
{
    BubbleGfxCtx* ctx;
    Vtx* vtx;
    f32 spF8[3];
    f32 spEC[3];
    f32 spE4[2];
    s32 x;
    s32 y;
    s32 w;
    s32 spD0;
    s32 spCC;
    Gfx* gfx;
    s32 h;
    s32 fb;
    s32 a0;
    s32 i;
    s32 j;

    ctx = (BubbleGfxCtx*)arg0;
    gfx = ctx->gfx;
    vtx = ctx->vtx;
    func_800E3980(spF8);
    if (0.0f < arg4) {
        if (arg4 * arg4 < ml_vec3f_distance_sq(arg1, spF8)) {
            return 0;
        }
    }
    ml_vec3f_copy(spEC, arg1);
    mlMtxSet(func_800E401C());
    func_800191F8(spEC[0], spEC[1], spEC[2]);
    mlMtxApply(ctx->mtx);
    gSPMatrix(gfx++, OS_K0_TO_PHYSICAL(ctx->mtx++), G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    w = (s32)(arg2[0] * 200.0f * arg3);
    h = (s32)(arg2[1] * 200.0f * arg3);
    func_800E4140((s32)arg1, (s32)spE4);
    x = (s32)(arg2[0] * 25.0f + spE4[0]);
    y = (s32)(arg2[1] * 25.0f + spE4[1]);
    if (x < 0) {
        x = 0;
    } else if (x > 0x110) {
        x = 0x110;
    }
    if (y < 0) {
        y = 0;
    } else if (y > 0xC4) {
        y = 0xC4;
    }
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, 0x3F0005);
    gSPSetGeometryMode(gfx++, 0x200005);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTextureLOD(gfx++, G_TL_TILE);
    gDPSetCycleType(gfx++, G_CYC_2CYCLE);
    BUBBLE_RAW(0xFC2219FF, 0xFFFFFE38);
    BUBBLE_RAW(0xE200001C, 0x0C184A50);
    func_800AF614((s32)&gfx, asset_load(0x9CC), 0, 0, 0, 0, 0, &spD0, &spCC);
    fb = func_80014F00();
    gDPSetTextureImage(gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 304,
        OS_K0_TO_PHYSICAL(fb + y * 608 + ((x & 0xFFFC) << 1)));
    BUBBLE_RAW(0xF5101280, 0x07080200);
    gDPLoadSync(gfx++);
    BUBBLE_RAW(0xF4000000, 0x0708C07C);
    gDPPipeSync(gfx++);
    BUBBLE_RAW(0xF5101280, 0x01080200);
    a0 = 3 - (x % 4);
    gDPSetTileSize(gfx++, 1, a0 << 2, 0, (a0 + 0x1F) << 2, 0x7C);
    gSPVertex(gfx++, vtx, 8, 0);
    gSP2Triangles(gfx++, 0, 1, 3, 0, 0, 3, 2, 0);
    func_800AF614((s32)&gfx, asset_load(0x9CB), 0, 0, 0, 2, 2, &spD0, &spCC);
    gDPPipeSync(gfx++);
    BUBBLE_RAW(0xFC109804, 0x3FFDFFF8);
    gDPSetPrimColor(gfx++, 0, 0, 0x50, 0xF0, 0xFF, 0xFF);
    gSP2Triangles(gfx++, 7, 4, 5, 0, 6, 4, 7, 0);
    gDPPipeSync(gfx++);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    for (i = 0; i < 2; i++) {
        for (j = 0; j != 2; j++) {
            vtx->v.ob[0] = (w >> 1) - j * w;
            vtx->v.ob[1] = (h >> 1) - i * h;
            vtx->v.ob[2] = 0;
            vtx->v.tc[0] = (0x1F - j * 0x1F) << 6;
            vtx->v.tc[1] = (i * 0x1F) << 6;
            *(u32*)vtx->v.cn = 0xB4F0FFA0;
            vtx++;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j != 2; j++) {
            vtx->v.ob[0] = (w >> 1) - j * w;
            vtx->v.ob[1] = (h >> 1) - i * h;
            vtx->v.ob[2] = 0;
            vtx->v.tc[0] = ((j ^ 1) * (spD0 - 1)) << 6;
            vtx->v.tc[1] = ((spCC - 1) * i) << 6;
            *(u32*)vtx->v.cn = 0xFFFFFFFF;
            vtx++;
        }
    }
    ctx->vtx = vtx;
    ctx->gfx = gfx;
    return 1;
}
#endif
