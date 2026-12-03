#include "common.h"

extern void func_80020AD0(s32 arg0);

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_8001EB10.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_8001ED68.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_8001EE34.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_800200B8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020128.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_800201A4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020298.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_8002039C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_800205D0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020738.s")

void func_80020758(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020760.s")

void func_80020788(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020790.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020A60.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020AD0.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020B90.s")
#else
// NONMATCHING: original (unoptimised-style core1) has a dead `b .L80020BA8; nop` before the epilogue
void func_80020B90(void) {
    func_80020AD0(1);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020BB8.s")
#else
// NONMATCHING: original (unoptimised-style core1) has a dead `b .L80020BD0; nop` before the epilogue
void func_80020BB8(void) {
    func_80020AD0(0x11);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020BE0.s")
#else
// NONMATCHING: original (unoptimised-style core1) has a dead `b .L80020BF8; nop` before the epilogue
void func_80020BE0(void) {
    func_80020AD0(3);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020C08.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020C74.s")
#else
// NONMATCHING: original (unoptimised-style core1) schedules `andi a0,a0,0xff` after the global load; temp registers differ
extern u16 *D_8007EA24;

u16 func_80020C74(s32 arg0) {
    arg0 &= 0xFF;
    return D_8007EA24[arg0];
}
#endif

void func_80020C90(void) {
}

void func_80020C98(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020CA0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020D80.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020DEC.s")
