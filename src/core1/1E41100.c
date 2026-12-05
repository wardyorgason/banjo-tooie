#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x48];
    /* 0x48 */ s32 unk48;
} Unk800295D0Game;

extern Unk800295D0Game *D_800411F4;
u32 *func_8002C230(u8 *arg0, u32 *arg1);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E41100/func_800295D0.s")
#else
// NONMATCHING: -O0 original; every argument/result spilled to sp+0x28..0x1C and reloaded per use, frame 0x28
// (vs 0x18), lui of both command words hoisted before the stores, and a dead `b; nop` tail before the return.
// Same single call (func_8002C230), same stores at 0/4 of each command word, same constants and offsets.
u32 *func_800295D0(u8 *arg0, u32 *arg1) {
    u32 *ptr;
    u32 *cmd;

    ptr = func_8002C230(arg0, arg1);

    cmd = ptr;
    ptr = cmd + 2;
    cmd[0] = 0x0D000000;

    cmd = ptr;
    ptr = cmd + 2;
    cmd[0] = 0x062E0000;
    cmd[1] = D_800411F4->unk48;

    return ptr;
}
#endif
