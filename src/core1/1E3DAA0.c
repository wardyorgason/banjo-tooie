#include "common.h"

extern void func_80026500(void *, void *, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DAA0/func_80025F70.s")
#else
// NONMATCHING: original is -O0-style code (every argument spilled to its home slot and reloaded, unfilled
// delay slots, a dead `b` before the epilogue); at -O2 those spills and reloads do not appear. Same loads,
// stores, constants and calls.
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
} Unk80025F70Arg;

void func_80025F70(void *arg0, s32 arg1, s32 arg2) {
    Unk80025F70Arg sp18;

    sp18.unk0 = 2;
    sp18.unk4 = 0;
    sp18.unk8 = 0xB0;
    sp18.unk9 = arg1;
    sp18.unkA = 0x5B;
    sp18.unkB = arg2;
    func_80026500((u8 *)arg0 + 0x48, &sp18, 0, 0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DAA0/func_80025FE0.s")
#else
// NONMATCHING: original is -O0-style code (every argument spilled to its home slot and reloaded, unfilled
// delay slots, a dead `b` before the epilogue); at -O2 those spills and reloads do not appear. Same loads,
// stores, constants and calls.
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
} Unk80025FE0Arg;

void func_80025FE0(void *arg0, s32 arg1, s32 arg2) {
    Unk80025FE0Arg sp18;

    sp18.unk0 = 0x18;
    sp18.unk4 = *(f32 *)&arg1;
    sp18.unk8 = *(f32 *)&arg2;
    func_80026500((u8 *)arg0 + 0x48, &sp18, 0, 0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DAA0/func_8002603C.s")
#else
// NONMATCHING: original is -O0-style code (every argument spilled to its home slot and reloaded, unfilled
// delay slots, a dead `b` before the epilogue); at -O2 those spills and reloads do not appear. Same loads,
// stores, constants and calls.
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
} Unk8002603CArg;

void func_8002603C(void *arg0, s32 arg1, s32 arg2) {
    Unk8002603CArg sp18;

    sp18.unk0 = 2;
    sp18.unk4 = 0;
    sp18.unk8 = 0xB0;
    sp18.unk9 = arg1;
    sp18.unkA = 0x5C;
    sp18.unkB = arg2;
    func_80026500((u8 *)arg0 + 0x48, &sp18, 0, 0);
}
#endif
