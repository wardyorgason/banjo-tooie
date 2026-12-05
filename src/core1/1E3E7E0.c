#include "common.h"

typedef struct Unk26CB0Node Unk26CB0Node;

struct Unk26CB0Node {
    /* 0x00 */ Unk26CB0Node *unk0;
    /* 0x04 */ void *unk4;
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
    /* 0x20 */ void *unk20;
};

typedef struct Unk26CB0Game {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ s32 unk1C;
} Unk26CB0Game;

typedef struct Unk26CB0Pool {
    /* 0x00 */ u8 pad0[0x88];
    /* 0x88 */ s32 unk88;
} Unk26CB0Pool;

typedef struct Unk26CB0Ctx {
    /* 0x00 */ u8 pad0[0x08];
    /* 0x08 */ Unk26CB0Pool *unk8;
    /* 0x0C */ u8 padC[0x0E];
    /* 0x1A */ s16 unk1A;
} Unk26CB0Ctx;

extern Unk26CB0Game *D_800411F4;

void *func_80021794(void);
s32 func_80021928(void *);
void func_8002B684(void *, s32, void *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3E7E0/func_80026CB0.s")
#else
// NONMATCHING: -O0 original spills/reloads every argument and local, leaves delay slots unfilled
// (beqz+nop vs beqzl), schedules the three node stores in another order and has a dead `b; nop` tail
void func_80026CB0(void *arg0, void *arg1, f32 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6, f32 arg7, u8 arg8, void *arg9) {
    Unk26CB0Ctx *ctx = arg0;
    Unk26CB0Node *node;

    if (ctx->unk8 != NULL) {
        node = func_80021794();
        if (node == NULL) {
            return;
        }
        node->unk4 = (void *)(D_800411F4->unk1C + ctx->unk8->unk88);
        node->unk0 = NULL;
        node->unk8 = 0xD;
        node->unkA = ctx->unk1A;
        node->unk12 = arg4;
        node->unk10 = arg3;
        node->unk13 = arg5;
        node->unkC = arg2;
        node->unk14 = arg8;
        node->unk15 = arg6;
        node->unk18 = arg7;
        node->unk1C = func_80021928(arg9);
        node->unk20 = arg1;
        func_8002B684(ctx->unk8, 3, node);
    }
}
#endif
