#include "common.h"

typedef struct {
    f32 unk0;
    s16 unk4;
    u16 unk6;
    f32 unk8;
    s32 unkC;
    s16 unk10[1];
} VpScroll0;

typedef struct {
    char pad[0x14];
    s32 unk14;
} VpScroll0Arg;

extern void *heap_alloc(s32);

void *vpscroll_entrypoint_0(VpScroll0Arg *arg0, s32 *arg1) {
    VpScroll0 *v;
    u8 *base;
    u8 *end;
    u8 *p;

    v = heap_alloc(arg0->unk14 * 2 + 0x10);
    end = (u8 *)(arg0->unk14 * 4 + (u8 *)arg1) + 0x14;
    v->unkC = 0;
    v->unk4 = 0;
    v->unk0 = 0.0f;
    v->unk8 = (f32)(*arg1 % 100);
    base = (u8 *)arg1 + 0x14;
    p = base;
    if (p < end) {
        do {
            if (*(u16 *)(p + 2) != 0) {
                v->unk10[v->unkC] = (p - base) >> 2;
                v->unkC++;
            }
            p += 4;
        } while (p < end);
    }
    return v;
}

void vpscroll_entrypoint_1(void* arg0) 
{
    heap_free(arg0);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/scroll/vpscroll_entrypoint_2.s")

void vpscroll_entrypoint_3(u8 *arg0, s32 arg1, u8 *arg2, s32 arg3) {
    s16 v;
    u8 *end;

    v = *(s16 *)(arg0 + 4);
    end = arg2 + (arg3 << 4);
    while (arg2 < end) {
        *(s16 *)(arg2 + 0xA) = *(s16 *)(arg2 + 0xA) + v;
        arg2 += 0x10;
    }
}

