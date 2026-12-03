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
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/flicker/vpflicker_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/flicker/vpflicker_entrypoint_3.s")
