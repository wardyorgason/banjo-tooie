#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x88];
    /* 0x88 */ u32 unk88;
} Unk80026FF0B;

typedef struct {
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ Unk80026FF0B *unk8;
} Unk80026FF0Arg;

typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0C */ union {
        u32 unkC;
        f32 unkCf;
    };
} Unk80026FF0Obj;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ u32 unk1C;
} Unk80026FF0Game;

extern Unk80026FF0Game *D_800411F4;
Unk80026FF0Obj *func_80021794(void);
void func_8002B684(Unk80026FF0B *arg0, s32 arg1, Unk80026FF0Obj *arg2);
void func_80021884(Unk80026FF0B *arg0);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3E910/func_80026DE0.s")
#else
// NONMATCHING: -O0 original; arg0/arg1/result spilled to sp+0x20..0x1C, frame 0x20 (vs 0x18), empty delay slots,
// dead `b; nop` tails, and the unkC/unk0 stores scheduled in the other order. Same calls in order, same offsets,
// widths (sh 0x8, sw 0xC, sw 0) and constants (0xC, 3).
void func_80026DE0(Unk80026FF0Arg *arg0, u8 arg1) {
    Unk80026FF0B *b;
    Unk80026FF0Obj *obj;

    if (arg0->unk8 == 0) {
        return;
    }
    obj = func_80021794();
    if (obj == 0) {
        return;
    }
    b = arg0->unk8;
    obj->unk4 = D_800411F4->unk1C + b->unk88;
    obj->unk8 = 0xC;
    obj->unkC = arg1;
    obj->unk0 = 0;
    func_8002B684(b, 3, obj);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3E910/func_80026E90.s")
#else
// NONMATCHING: -O0 original; arg0/arg1/result spilled to sp+0x20..0x1C, frame 0x20 (vs 0x18), empty delay slots,
// dead `b; nop` tails, and the swc1/sw zero stores scheduled in the other order. Same calls in order, same offsets,
// widths (sh 0x8, swc1 0xC, sw 0) and constants (7, 3).
void func_80026E90(Unk80026FF0Arg *arg0, f32 arg1) {
    Unk80026FF0B *b;
    Unk80026FF0Obj *obj;

    if (arg0->unk8 == 0) {
        return;
    }
    obj = func_80021794();
    if (obj == 0) {
        return;
    }
    b = arg0->unk8;
    obj->unk4 = D_800411F4->unk1C + b->unk88;
    obj->unk8 = 7;
    obj->unkCf = arg1;
    obj->unk0 = 0;
    func_8002B684(b, 3, obj);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3E910/func_80026F40.s")
#else
// NONMATCHING: -O0 original; arg0/arg1/result spilled to sp+0x20..0x1C, frame 0x20 (vs 0x18), empty delay slots,
// dead `b; nop` tails, and the unkC/unk0 stores scheduled in the other order. Same calls in order, same offsets,
// widths (sh 0x8, sw 0xC, sw 0) and constants (0x10, 3).
void func_80026F40(Unk80026FF0Arg *arg0, u8 arg1) {
    Unk80026FF0B *b;
    Unk80026FF0Obj *obj;

    if (arg0->unk8 == 0) {
        return;
    }
    obj = func_80021794();
    if (obj == 0) {
        return;
    }
    b = arg0->unk8;
    obj->unk4 = D_800411F4->unk1C + b->unk88;
    obj->unk8 = 0x10;
    obj->unkC = arg1;
    obj->unk0 = 0;
    func_8002B684(b, 3, obj);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3E910/func_80026FF0.s")
#else
// NONMATCHING: -O0 original; arg0 and the result spilled to sp+0x20/0x1C and reloaded per use, frame 0x20
// (vs 0x18), empty delay slots and dead `b; nop` tails, and the three stores ordered unk4/unk8/unk0 where the
// build schedules them after the addu. Same calls in the same order, same offsets, widths and constants.
void func_80026FF0(Unk80026FF0Arg *arg0) {
    Unk80026FF0B *b;
    Unk80026FF0Obj *obj;

    if (arg0->unk8 == 0) {
        return;
    }
    obj = func_80021794();
    if (obj == 0) {
        return;
    }
    b = arg0->unk8;
    obj->unk4 = D_800411F4->unk1C + b->unk88;
    obj->unk8 = 0xF;
    obj->unk0 = 0;
    func_8002B684(b, 3, obj);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3E910/func_80027090.s")
#else
// NONMATCHING: -O0 original; arg0/result spilled to sp+0x20/0x1C and reloaded per use, every delay slot empty,
// dead `b; nop` tails, and stores scheduled differently (unk4 last, before the second call). Same three calls in
// the same order, same offsets and widths (sh 0, sw 0xC, sw 0x8 = 0) and constants (3).
void func_80027090(Unk80026FF0Arg *arg0) {
    Unk80026FF0B *b;
    Unk80026FF0Obj *obj;

    if (arg0->unk8 == 0) {
        return;
    }
    b = arg0->unk8;
    if (b->unk88 != 0) {
        obj = func_80021794();
        if (obj == 0) {
            return;
        }
        obj->unk4 = D_800411F4->unk1C + b->unk88;
        obj->unk8 = 0;
        obj->unkC = b;
        func_8002B684(b, 3, obj);
    } else {
        func_80021884(b);
    }
    arg0->unk8 = 0;
}
#endif