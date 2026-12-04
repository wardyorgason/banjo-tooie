#include "common.h"

extern void *D_800411F4;
extern void func_80028DF0(void *, void *, s32, void *);

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ u8 *unk34;
} Unk80027220Game;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3ED50/func_80027220.s")
#else
// NONMATCHING: original (unoptimised-style core1) spills all three args and reloads arg1/arg2 from the
// home slots; build keeps them in a-registers (frame 0x20 vs 0x18, one saved temp) and drops the dead
// `b; nop` tail. Same offsets, scaling (idx*9*8 = idx*72), both D_800411F4 reloads and the single call.
s32 func_80027220(s16 idx, void *arg1, void *arg2) {
    Unk80027220Game *g = D_800411F4;

    func_80028DF0(g->unk34 + idx * 72 + 0x24, arg1, idx, arg2);
    g = D_800411F4;
    return *(s32 *)(g->unk34 + idx * 72 + 0x24);
}
#endif
