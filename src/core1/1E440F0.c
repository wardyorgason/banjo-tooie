#include "common.h"

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E440F0/func_8002C5C0.s")
#else
// NONMATCHING: -O0 original leaves a dead `b; nop` tail after the zero return and puts `li v0,1` after `jr ra`
s32 func_8002C5C0(u32 *arg0) {
    if (arg0[0] == arg0[1]) {
        return 0;
    }
    return 1;
}
#endif

void func_8002C5F0(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E440F0/func_8002C5F8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E440F0/func_8002CC9C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E440F0/func_8002CE70.s")
