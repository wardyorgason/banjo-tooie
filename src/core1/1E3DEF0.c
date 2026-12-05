#include "common.h"

/* list node; unk8 is a size in a node but a pointer in a list head */
typedef struct Unk1E3DEF0 {
    /* 0x00 */ struct Unk1E3DEF0 *unk0;
    /* 0x04 */ struct Unk1E3DEF0 *unk4;
    union {
        /* 0x08 */ s32 unk8;
        /* 0x08 */ struct Unk1E3DEF0 *unk8p;
    } unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
} Unk1E3DEF0;

/* 16-byte payload placed at node+0xC */
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x04 */ void *unk4;
    /* 0x08 */ void *unk8;
    /* 0x0C */ s32 unkC;
} Unk1E3DEF0Msg;

extern void *D_800411F4;
extern void func_80020E74(void *);
extern void func_80020E40(void *, void *);
extern u32 osSetIntMask(u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DEF0/func_800263C0.s")
#else
// NONMATCHING: -O0 original stores the head fields in the order 0x10,0x8,0xC,0x0,0x4 and reloads the
// arg and the loop index from their stack homes at each use, uses blez for the bound check (build: bgtz)
// and has a dead `b; nop` tail. Same offsets, scaling (idx*7*4 = idx*28) and call.
void func_800263C0(Unk1E3DEF0 *arg0, void *arg1, s32 arg2) {
    s32 i;

    arg0->unk10 = 0;
    arg0->unk8.unk8 = 0;
    arg0->unkC = 0;
    arg0->unk0 = NULL;
    arg0->unk4 = NULL;
    for (i = 0; i < arg2; i++) {
        func_80020E40((u8 *)arg1 + i * 0x1C, arg0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DEF0/func_8002645C.s")
#else
// NONMATCHING: -O0 original spills both args and all locals and reloads them at each use, reloads the
// node's unk8 after the last call instead of reusing it, and has dead `b; nop` tails. Same offsets,
// constants (0x10, -1), store widths (sh to arg1->unk0) and call order.
s32 func_8002645C(Unk1E3DEF0 *arg0, Unk1E3DEF0Msg *arg1) {
    Unk1E3DEF0 *node;
    u32 mask;
    s32 result;

    mask = osSetIntMask(1);
    node = arg0->unk8.unk8p;
    if (node != NULL) {
        func_80020E74(node);
        bcopy((u8 *)node + 0xC, arg1, 0x10);
        func_80020E40(node, arg0);
        result = node->unk8.unk8;
    } else {
        arg1->unk0 = -1;
        result = 0;
    }
    osSetIntMask(mask);
    return result;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DEF0/func_80026500.s")
#else
// NONMATCHING: -O0 original stores every arg and local to its stack home and reloads them at each use,
// decrements arg2 in its own home slot, keeps the current head in its own stack local, and has a dead
// `b; nop` tail. Same offsets, constants (0x10, 0x7FFFFFFF), comparisons (slt), call order.
void func_80026500(void *arg0p, void *arg1, s32 arg2, s32 arg3) {
    Unk1E3DEF0 *node;
    Unk1E3DEF0 *head;
    Unk1E3DEF0 *cur;
    s32 negative;
    u32 mask;

    negative = 0;
    mask = osSetIntMask(1);
    node = *(Unk1E3DEF0 **)((u8 *)arg0p + 0x0);
    if (node == NULL) {
        osSetIntMask(mask);
        return;
    }
    if (node->unk0 == NULL && arg3 == 0) {
        osSetIntMask(mask);
        return;
    }
    func_80020E74(node);
    bcopy(arg1, (u8 *)node + 0xC, 0x10);
    if (arg2 == 0x7FFFFFFF) {
        negative = -1;
    }
    head = (Unk1E3DEF0 *)((u8 *)arg0p + 0x8);
    for (;;) {
        cur = head->unk0;
        if (cur == NULL) {
            if (negative != 0) {
                node->unk8.unk8 = 0;
            } else {
                node->unk8.unk8 = arg2;
            }
            func_80020E40(node, head);
            break;
        }
        if (arg2 < cur->unk8.unk8) {
            node->unk8.unk8 = arg2;
            cur->unk8.unk8 -= arg2;
            func_80020E40(node, head);
            break;
        }
        arg2 -= cur->unk8.unk8;
        head = cur;
    }
    osSetIntMask(mask);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DEF0/func_800266B0.s")
#else
// NONMATCHING: -O0 original stores every arg and local to its stack home and reloads them at each use
// (the s16 arg is reloaded with lh from the high half of its home slot), keeps the next pointer in a
// separate local, and has a dead `b; nop` tail. Same offsets (0xC, 0x8), widths (lh), adds and calls.
void func_800266B0(Unk1E3DEF0 *arg0, s16 arg1) {
    Unk1E3DEF0 *node;
    u32 mask;

    mask = osSetIntMask(1);
    node = arg0->unk8.unk8p;
    while (node != NULL) {
        Unk1E3DEF0 *next = node->unk0;

        if (*(s16 *)((u8 *)node + 0xC) == arg1) {
            if (next != NULL) {
                next->unk8.unk8 += node->unk8.unk8;
            }
            func_80020E74(node);
            func_80020E40(node, arg0);
        }
        node = next;
    }
    osSetIntMask(mask);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DEF0/func_80026780.s")
#else
// NONMATCHING: -O0 original spills the arg and the saved mask to the stack and reloads them, reloads
// D_800411F4 with its own lui for each access, and has a dead `b; nop` tail. Same offsets (0x20, 0x0),
// arguments to osSetIntMask (1, saved mask) and call order.
void func_80026780(Unk1E3DEF0 *arg0) {
    u32 mask;

    mask = osSetIntMask(1);
    arg0->unk10 = *(s32 *)((u8 *)D_800411F4 + 0x20);
    arg0->unk0 = *(Unk1E3DEF0 **)D_800411F4;
    *(Unk1E3DEF0 **)D_800411F4 = arg0;
    osSetIntMask(mask);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DEF0/func_800267F0.s")
#else
// NONMATCHING: -O0 original spills the arg and the saved mask to the stack and reloads them, reloads
// D_800411F4 with its own lui for each access, and has a dead `b; nop` tail. Same offsets (0x20, 0x0),
// arguments to osSetIntMask (1, saved mask) and call order.
void func_800267F0(Unk1E3DEF0 *arg0) {
    u32 mask;

    mask = osSetIntMask(1);
    arg0->unk10 = *(s32 *)((u8 *)D_800411F4 + 0x20);
    arg0->unk0 = *(Unk1E3DEF0 **)D_800411F4;
    *(Unk1E3DEF0 **)D_800411F4 = arg0;
    osSetIntMask(mask);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DEF0/func_80026860.s")
#else
// NONMATCHING: -O0 original spills the arg and the saved mask to the stack and reloads them, reloads
// D_800411F4 with its own lui for each access, and has a dead `b; nop` tail. Same offsets (0x20, 0x0),
// arguments to osSetIntMask (1, saved mask) and call order.
void func_80026860(Unk1E3DEF0 *arg0) {
    u32 mask;

    mask = osSetIntMask(1);
    arg0->unk10 = *(s32 *)((u8 *)D_800411F4 + 0x20);
    arg0->unk0 = *(Unk1E3DEF0 **)D_800411F4;
    *(Unk1E3DEF0 **)D_800411F4 = arg0;
    osSetIntMask(mask);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DEF0/func_800268D0.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DEF0/func_80026AA4.s")
#else
// NONMATCHING: -O0 original stores every arg and local to its stack home and reloads them at each use
// (arg1 goes back to its own home slot when a better node is found), keeps a second copy of the node
// in its own local, and has dead `b; nop` tails. Same offsets (0x14, 0x4, 0xC, 0x8, 0x88, 0x16),
// widths (lh) and comparisons.
s32 func_80026AA4(Unk1E3DEF0 *arg0, s16 arg1) {
    s32 set;
    Unk1E3DEF0 *node;

    set = 0;
    node = *(Unk1E3DEF0 **)((u8 *)D_800411F4 + 0x14);
    if (node != NULL) {
        arg0->unk0 = node;
        func_80020E74(node);
        func_80020E40(node, (u8 *)D_800411F4 + 0xC);
        return set;
    }
    node = *(Unk1E3DEF0 **)((u8 *)D_800411F4 + 0x4);
    if (node != NULL) {
        arg0->unk0 = node;
        func_80020E74(node);
        func_80020E40(node, (u8 *)D_800411F4 + 0xC);
        return set;
    }
    node = *(Unk1E3DEF0 **)((u8 *)D_800411F4 + 0xC);
    if (node == NULL) {
        return set;
    }
    while (node != NULL) {
        if (arg1 >= *(s16 *)((u8 *)node->unk8.unk8p + 0x16)) {
            if (*(s32 *)((u8 *)node + 0x88) == 0) {
                arg0->unk0 = node;
                arg1 = *(s16 *)((u8 *)node->unk8.unk8p + 0x16);
                set = 1;
            }
        }
        node = node->unk0;
    }
    return set;
}
#endif
