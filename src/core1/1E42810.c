#include "common.h"

extern void func_80026500(void *, void *, s32, s32);

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
    /* 0x0C */ s32 unkC;
} Unk8002ACE0Arg;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E42810/func_8002ACE0.s")
#else
// NONMATCHING: -O0-style original (every argument spilled to its home slot and reloaded as a byte,
// a copy of arg1 made at sp+0x1C, unfilled delay slots, dead `b` before the epilogue) plus an 8-byte
// frame/slot shift; same struct stores (0x20/0x24/0x28..0x2B/0x2C), constants, arg1 pass-through and call.
void func_8002ACE0(void *arg0, s32 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5) {
    Unk8002ACE0Arg sp20;

    sp20.unk0 = 2;
    sp20.unk4 = 0;
    sp20.unk8 = arg2;
    sp20.unk9 = arg3;
    sp20.unkA = arg4;
    sp20.unkB = arg5;
    sp20.unkC = 0;
    func_80026500((u8 *)arg0 + 0x48, &sp20, arg1, 0);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E42810/func_8002AD60.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E42810/func_8002B684.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E42810/func_8002B7C8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E42810/func_8002BAAC.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E42810/func_8002BCBC.s")
#else
// NONMATCHING: -O0-style original (8-byte frame, every intermediate spilled and reloaded, unfilled delay
// slots, dead `b` tails, the early exit tested the other way round); same multu/sra-16/addu arithmetic,
// operands, widths and the single call-free body.
s16 func_8002BCBC(s16 arg0, s32 arg1, s16 arg2, u16 arg3) {
    s32 t;

    arg1 = arg1 >> 3;
    if (arg1 != 0) {
        t = ((s32)((u32)arg3 * (u32)arg1)) >> 16;
        t += (s32)((u32)arg2 * (u32)arg1);
        arg0 = (s16)(arg0 + t);
    }
    return arg0;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E42810/func_8002BD40.s")
