#include "common.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
} GlPackVtxOut;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 padF;
} GlPackVtxIn;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
} GlPackVtxColor;

s32 func_800B2344(s32);
u8 *func_800B2190(s32);
void _dbpalette_entrypoint_0(s32, s32, s32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/packvtx/glpackvtx_entrypoint_0.s")
#else
// NONMATCHING: register allocation, stack slots/frame size (-104 vs -96) and scheduling only
u32 glpackvtx_entrypoint_0(s32 arg0, s32 arg1, GlPackVtxColor *arg2) {
    GlPackVtxOut *base;
    GlPackVtxOut *end;
    GlPackVtxOut *p;
    GlPackVtxIn *vtx;
    s32 count;
    s32 pal[3];
    s32 c0;
    s16 tv;

    count = func_800B2344(arg0);
    base = heap_alloc(count * 0xA);
    end = (GlPackVtxOut *)((u8 *)base + count * 0xA);
    p = base;
    vtx = (GlPackVtxIn *)func_800B2190(arg0);
    if (p < end) {
        do {
            if (arg1 != 0) {
                _dbpalette_entrypoint_0(arg1, vtx->unk6 & 0x1FF, pal);
                p->unk6 = (u8)((pal[0] * vtx->unkC) >> 8);
                p->unk7 = (u8)((pal[1] * vtx->unkD) >> 8);
                p->unk8 = (u8)((pal[2] * vtx->unkE) >> 8);
            } else {
                p->unk6 = vtx->unkC;
                p->unk7 = vtx->unkD;
                p->unk8 = vtx->unkE;
            }
            vtx++;
            if (arg2 != NULL && ((c0 = arg2->unk0) != 0xFF || arg2->unk4 != 0xFF
                || arg2->unk8 != 0xFF)) {
                p->unk6 = (u8)((c0 * p->unk6) >> 8);
                p->unk7 = (u8)((arg2->unk4 * p->unk7) >> 8);
                p->unk8 = (u8)((arg2->unk8 * p->unk8) >> 8);
            }
            p->unk4 = 0;
            tv = ((s16 *)p)[2];
            p = (GlPackVtxOut *)((u8 *)p + 0xA);
            ((s16 *)p)[-4] = tv;
            ((s16 *)p)[-5] = tv;
        } while (p < end);
    }
    return (u32)base;
}
#endif

void glpackvtx_entrypoint_1(void *arg0) {
    heap_free(arg0);
}
