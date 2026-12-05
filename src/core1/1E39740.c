#include "common.h"

typedef struct Unk39740Node Unk39740Node;

struct Unk39740Node {
    /* 0x00 */ Unk39740Node *unk0;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 pad5[3];
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 pad16[2];
    /* 0x18 */ f32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ u16 unk20;
    /* 0x22 */ u16 unk22;
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u8 pad26[2];
    /* 0x28 */ union {
        f32 f;
        struct {
            u8 b0;
            u8 b1;
            u8 pad[2];
        } bytes;
    } unk28;
};

typedef struct Unk39740Pool {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ void *unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ void *unkC;
    /* 0x10 */ s32 (*unk10)(Unk39740Node **, f32 *, u8, u8, u8, u8);
    /* 0x14 */ s32 (*unk14)(Unk39740Node *, f32 *);
    /* 0x18 */ void (*unk18)(Unk39740Node *);
} Unk39740Pool;

extern Unk39740Node *D_8007EA40;
extern Unk39740Node *D_8007EA44;
extern f32 D_80041990;
extern f32 D_80041994;
extern f32 D_80041998;

f32 func_80021C10(u8 arg0);
s32 func_80021C8C(Unk39740Node **arg0, f32 *arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5);
s32 func_80021E1C(Unk39740Node *arg0, f32 *arg1);
void func_80022060(Unk39740Node *arg0);
void func_80022084(void *arg0, s32 arg1);
void *func_80020EE4(s32 arg0, s32 arg1, void *arg2, s32 arg3, s32 arg4);
f32 func_8001395C(f32 arg0);
f32 func_80027170(s32 arg0);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39740/func_80021C10.s")
#else
// NONMATCHING: -O0 original keeps both floats in stack slots and reloads them each use, leaves delay slots
// unfilled (beqz+nop vs beqzl) and has two dead `b; nop` tails; same constants, multiplies, shift and mask
f32 func_80021C10(u8 arg0) {
    f32 base = D_80041990;
    f32 result = 1.0f;

    while (arg0 != 0) {
        if (arg0 & 1) {
            result *= base;
        }
        base *= base;
        arg0 >>= 1;
    }
    return result;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39740/func_80021C8C.s")
#else
// NONMATCHING: -O0 original spills every argument and local, reloads them per use, tests with beqz+nop and
// has dead `b; nop` tails; same calls, offsets, constants and masks
s32 func_80021C8C(Unk39740Node **arg0, f32 *arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5) {
    Unk39740Node *node;
    s32 ret = 0;

    if (arg5 == 0) {
        return 0;
    }
    if (D_8007EA40 != NULL) {
        node = D_8007EA40;
        D_8007EA40 = D_8007EA40->unk0;
        node->unk4 = arg2;
        *arg0 = node;
        ret = arg5 << 14;
        switch (arg2) {
        case 1:
            node->unk24 = 0;
            node->unk22 = 0x103 - arg3;
            node->unk28.bytes.b0 = arg4 >> 1;
            node->unk28.bytes.b1 = 0x7F - node->unk28.bytes.b0;
            *arg1 = (f32)node->unk28.bytes.b1;
            break;
        case 0x80:
            node->unk28.f = func_80021C10(arg4);
            node->unk24 = 0;
            node->unk22 = 0x103 - arg3;
            *arg1 = 1.0f;
            break;
        }
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39740/func_80021E1C.s")
#else
// NONMATCHING: -O0 original spills the arguments and every local, reloads them per use, tests with beqz+nop,
// has a dead `b; nop` tail and keeps the 0x3E80 result in a stack slot; same calls, offsets and constants
s32 func_80021E1C(Unk39740Node *arg0, f32 *arg1) {
    s32 ret = 0x3E80;
    f32 t;

    switch (arg0->unk4) {
    case 1:
        arg0->unk24++;
        if (arg0->unk24 >= arg0->unk22) {
            arg0->unk24 = 0;
        }
        t = (f32)arg0->unk24 / (f32)arg0->unk22;
        t = func_8001395C(t * D_80041994);
        t *= (f32)arg0->unk28.bytes.b0;
        *arg1 = (f32)arg0->unk28.bytes.b1 + t;
        break;
    case 0x80:
        arg0->unk24++;
        if (arg0->unk24 >= arg0->unk22) {
            arg0->unk24 = 0;
        }
        t = (f32)arg0->unk24 / (f32)arg0->unk22;
        t = func_8001395C(t * D_80041998) * arg0->unk28.f;
        *arg1 = func_80027170((s32)t);
        break;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39740/func_80022060.s")
#else
// NONMATCHING: -O0 original reloads D_8007EA40 through its own lui and stores through lui at; same
// relocations, same two stores, no call
void func_80022060(Unk39740Node *arg0) {
    arg0->unk0 = D_8007EA40;
    D_8007EA40 = arg0;
}
#endif

void func_8002207C(void) {
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39740/func_80022084.s")
#else
// NONMATCHING: -O0 original spills every argument/local, reloads D_8007EA44 per use, runs the fill loop one
// node at a time (ours unrolled 4x) and has a dead `b; nop` tail; same call, offsets, scaling (i*0x2C) and stores
void func_80022084(void *arg0, s32 arg1) {
    Unk39740Pool *pool = arg0;
    Unk39740Node *node;
    s32 i;

    D_8007EA44 = func_80020EE4(0, 0, pool->unkC, arg1, 0x2C);
    D_8007EA40 = D_8007EA44;
    D_8007EA40 = D_8007EA44;
    node = D_8007EA44;
    i = 0;
    if (arg1 - 1 > 0) {
        do {
            node->unk0 = (Unk39740Node *)((u8 *)D_8007EA44 + (i + 1) * 0x2C);
            node = node->unk0;
            i++;
        } while (i < arg1 - 1);
    }
    node->unk0 = NULL;
    pool->unk10 = func_80021C8C;
    pool->unk14 = func_80021E1C;
    pool->unk18 = func_80022060;
}
#endif
