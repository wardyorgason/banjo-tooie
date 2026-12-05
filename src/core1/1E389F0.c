#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct80020EC0;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E389F0/func_80020EC0.s")
#else
// NONMATCHING: original keeps the 0(a0) value in memory (lw t6,0(a0); sw t6,4(a0)) where IDO -O2 elides the reload; jr delay slot unfilled there
void func_80020EC0(Struct80020EC0 *arg0, s32 arg1, s32 arg2) {
    arg0->unk0 = arg1;
    arg0->unk8 = arg2;
    arg0->unk4 = arg0->unk0;
    arg0->unkC = 0;
}
#endif

void func_80020EDC(void) {
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E389F0/func_80020EE4.s")
#else
// NONMATCHING: original is -O0 (args and locals spilled and reloaded, dead tail block, unfilled delay slots); same operations/offsets/no calls
s32 func_80020EE4(s32 arg0, s32 arg1, Struct80020EC0 *arg2, s32 arg3, s32 arg4) {
    s32 ret;
    s32 size;

    ret = 0;
    size = (arg3 * arg4 + 0xF) & ~0xF;
    if ((u32)(arg2->unk0 + arg2->unk8) >= (u32)(arg2->unk4 + size)) {
        ret = arg2->unk4;
        arg2->unk4 = arg2->unk4 + size;
    }
    return ret;
}
#endif
