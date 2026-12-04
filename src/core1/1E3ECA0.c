#include "common.h"

extern f32 D_80041CD0;
extern f32 D_80041CD4;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3ECA0/func_80027170.s")
#else
// NONMATCHING: original (unoptimised-style core1) keeps result/base in stack slots (frame 8) and reloads
// them each iteration, tests the sign with bltz (build: bgez to the same bodies), and has an extra dead
// `b; nop` tail after the loop; build keeps both in f-registers. Same constants, masks, shifts, one call-free body.
f32 func_80027170(s32 arg0) {
    f32 result = 1.0f;
    f32 base;

    if (arg0 < 0) {
        base = D_80041CD4;
        arg0 = -arg0;
    } else {
        base = D_80041CD0;
    }
    while (arg0 != 0) {
        if (arg0 & 1) {
            result *= base;
        }
        base *= base;
        arg0 >>= 1;
    }
    return result;
}
#endif

extern void *D_800411F4;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3ECA0/func_80027200.s")
#else
// NONMATCHING: original schedules the store before jr ra; the build puts it in the delay slot (same work)
void func_80027200(void)
{
	*(s32 *)D_800411F4 = 0;
}
#endif

void func_80027214(void) {
}
