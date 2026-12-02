#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E93280/func_800B9990.s")

extern void func_800E7FCC(s32 *);
extern void func_800B9A24(s32, s32, s32, s32, s32, s32, s32);

void func_800B99CC(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp28[4];

    func_800E7FCC(sp28);
    func_800B9A24(arg0, arg1, arg2, sp28[0], sp28[1], sp28[2], sp28[3]);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E93280/func_800B9A24.s")
