#include "common.h"

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E440D0/func_8002C5A0.s")
#else
// NONMATCHING: extra home store of a1 (sw a1,4(sp)) instead of sll/sra of a1; same sh
void func_8002C5A0(s32 *arg0, s16 arg1) {
    ((s16 *)arg0)[0xB] = arg1;
}
#endif

void func_8002C5B4(void) {
}
