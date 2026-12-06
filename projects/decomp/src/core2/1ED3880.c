#include "core2/1ED3880.h"

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED3880/func_800F9F90.s")
#else
// NONMATCHING: loop element loaded into v0 with `move a0,v0` before the call (original loads straight into a0)
void func_800F9F90(s32 arg0, s32 arg1)
{
    s32* p = (s32*)(arg0 + 8);
    s32* end = (s32*)(arg0 + ((*(s32*)(arg1 + 0x2C)) << 3) + 8);

    while (p < end) {
        if (p[1] != 0) {
            p[1] = (s32)defrag((void*)p[1]);
        }
        p += 2;
    }
    defrag((void*)arg0);
}
#endif
