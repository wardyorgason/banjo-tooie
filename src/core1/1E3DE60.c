#include "common.h"

extern void func_80026500(void *, void *, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DE60/func_80026330.s")
#else
// NONMATCHING: original (unoptimised-style core1) spills arg1 and reloads it from 0x2C(sp) for each
// byte extract, and has a dead `b; nop` tail; build keeps arg1 in a register and drops the dead b.
// Same stores, offsets, mask constants and the single call.
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
} Unk80026330Arg;

void func_80026330(void *arg0, s32 arg1) {
    Unk80026330Arg sp18;

    sp18.unk0 = 7;
    sp18.unk8 = 0xFF;
    sp18.unk9 = 0x51;
    sp18.unkB = (arg1 & 0xFF0000) >> 16;
    sp18.unkC = (arg1 & 0xFF00) >> 8;
    sp18.unkD = arg1 & 0xFF;
    func_80026500((u8 *)arg0 + 0x48, &sp18, 0, 0);
}
#endif
