#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3ECA0/func_80027170.s")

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
