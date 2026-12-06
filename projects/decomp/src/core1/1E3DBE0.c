#include "common.h"

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DBE0/func_800260B0.s")
#else
// NONMATCHING: -O0 original: unfilled branch delay slot (bnez+nop vs bnezl) and the f32->s32 conversion scheduled differently
s32 func_800260B0(void *arg0) {
    if (*(void **)((u8 *)arg0 + 0x18) == NULL) {
        return 0;
    }
    return (s32)((f32)*(s32 *)((u8 *)arg0 + 0x24) / *(f32 *)(*(u8 **)((u8 *)arg0 + 0x18) + 8));
}
#endif

void func_800260EC(void) {
}

void func_800260F4(void) {
}
