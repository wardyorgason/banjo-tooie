#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x88];
    /* 0x88 */ u32 unk88;
} Unk8002AB30B;

typedef struct {
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ Unk8002AB30B *unk8;
} Unk8002AB30Arg;

typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0C */ u32 unkC;
} Unk8002AB30Obj;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ u32 unk1C;
} Unk8002AB30Game;

extern Unk8002AB30Game *D_800411F4;
Unk8002AB30Obj *func_80021794(void);
void func_8002B684(Unk8002AB30B *arg0, s32 arg1, Unk8002AB30Obj *arg2);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E42660/func_8002AB30.s")
#else
// NONMATCHING: -O0 original; arg0/arg1/result spilled to sp+0x20..0x1C, frame 0x20 (vs 0x18), empty delay slots,
// dead `b; nop` tails, and the unkC/unk0 stores scheduled in the other order. Same calls in order, same offsets,
// widths (sh 0x8, sw 0xC, sw 0) and constants (0x11, 3).
void func_8002AB30(Unk8002AB30Arg *arg0, u8 arg1) {
    Unk8002AB30B *b;
    Unk8002AB30Obj *obj;

    if (arg0->unk8 == 0) {
        return;
    }
    obj = func_80021794();
    if (obj == 0) {
        return;
    }
    b = arg0->unk8;
    obj->unk4 = D_800411F4->unk1C + b->unk88;
    obj->unk8 = 0x11;
    obj->unkC = arg1;
    obj->unk0 = 0;
    func_8002B684(b, 3, obj);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E42660/func_8002ABE0.s")