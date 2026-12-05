#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x88];
    /* 0x88 */ u32 unk88;
} Unk80026BE0B;

typedef struct {
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ Unk80026BE0B *unk8;
} Unk80026BE0Arg;

typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u32 unk10;
} Unk80026BE0Obj;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ u32 unk1C;
} Unk80026BE0Game;

extern Unk80026BE0Game *D_800411F4;
Unk80026BE0Obj *func_80021794(void);
void func_8002B684(Unk80026BE0B *arg0, s32 arg1, Unk80026BE0Obj *arg2);
u32 func_80021928(void *arg0);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3E710/func_80026BE0.s")
#else
// NONMATCHING: -O0 original; arg0..arg2 and the result spilled to sp+0x20..0x1C, frame 0x20 (vs 0x18), empty delay
// slots, dead `b; nop` tails, and the loads/stores scheduled differently (unk4/unk8/unkC/unk10 before the call,
// unk0 just before func_8002B684 where the build hoists it after). Same three calls in the same order, same
// offsets, widths (sh 0x8, sw 0xC, sw 0x10, sw 0) and constants (0xB, 3).
void func_80026BE0(Unk80026BE0Arg *arg0, s16 arg1, void *arg2) {
    Unk80026BE0B *b;
    Unk80026BE0Obj *obj;

    if (arg0->unk8 == 0) {
        return;
    }
    obj = func_80021794();
    if (obj == 0) {
        return;
    }
    b = arg0->unk8;
    obj->unk4 = D_800411F4->unk1C + b->unk88;
    obj->unk8 = 0xB;
    obj->unkC = arg1;
    obj->unk10 = func_80021928(arg2);
    obj->unk0 = 0;
    func_8002B684(b, 3, obj);
}
#endif