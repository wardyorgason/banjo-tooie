#include "common.h"

/* --- prototypes and data used by this overlay --- */
typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s16 unk8[1];
} VpFlicker;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ s32 unk14;
} VpFlickerArg;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ s32 unk1C;
} VpFlickerArg2;

extern void *heap_alloc(s32);
extern f32 rand2_fBounded(f32, f32);

void *vpflicker_entrypoint_0(VpFlickerArg *arg0, u8 *arg1) {
    VpFlicker *v;
    u8 *base;
    u8 *end;
    u8 *p;

    v = heap_alloc(arg0->unk14 * 2 + 8);
    base = arg1 + 0x14;
    end = arg1 + arg0->unk14 * 4 + 0x14;
    v->unk4 = 0;
    v->unk0 = 1.0f;
    p = base;
    if (p < end) {
        do {
            if (*(u16 *)(p + 2) != 0) {
                v->unk8[v->unk4] = (p - base) >> 2;
                v->unk4++;
            }
            p += 4;
        } while (p < end);
    }
    return v;
}

void vpflicker_entrypoint_1(void* arg0) 
{
    heap_free(arg0);
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/flicker/vpflicker_entrypoint_2.s")
#else
// NONMATCHING: float constants from .rodata not R_ labels; add.s operand order; bc1fl vs bc1f; register choice
void vpflicker_entrypoint_2(VpFlicker *arg0, VpFlickerArg2 *arg1) {
    s32 i;
    u8 *p;
    s16 *q;

    arg0->unk0 = arg0->unk0 + rand2_fBounded(-0.04f, 0.04f);
    if (arg0->unk0 > 1.0f) {
        arg0->unk0 = 1.0f;
    }
    if (arg0->unk0 < 0.8f) {
        arg0->unk0 = 0.8f;
    }
    p = (u8 *)arg1 + arg1->unk1C;
    q = arg0->unk8;
    for (i = 0; i < arg0->unk4; i++) {
        p[q[i] * 0x14 + 3] = 1;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/flicker/vpflicker_entrypoint_3.s")
#else
// NONMATCHING: only the FCSR restore (ctc1) is scheduled one instruction later than the original
void vpflicker_entrypoint_3(f32 *arg0, s32 arg1, u8 *arg2, s32 arg3) {
    u8 *end;
    f32 scale;

    scale = *arg0;
    end = arg2 + arg3 * 16;
    while (arg2 < end) {
        arg2[0xC] = (u8)((f32)arg2[0xC] * scale);
        arg2[0xD] = (u8)((f32)arg2[0xD] * scale);
        arg2[0xE] = (u8)((f32)arg2[0xE] * scale);
        arg2 += 16;
    }
}
#endif
