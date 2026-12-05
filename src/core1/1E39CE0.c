#include "common.h"

typedef struct Unk80024A5CNode {
    /* 0x0 */ struct Unk80024A5CNode *unk0;
    /* 0x4 */ struct Unk80024A5CNode *unk4;
    /* 0x8 */ s32 unk8;
    /* 0xC */ s16 unkC;
} Unk80024A5CNode;

void func_800221B0(void *, void *);
void func_80022E20(void *, u8);
void func_80022ECC(void *, u8);
void func_80024D90(void *, f32);
void func_80024DD8(void *);
void func_80022D1C(void *);
void func_80023008(void *, void *);
void func_80024A5C(void *, u8 *);
void func_80024C9C(void *, Unk80024A5CNode *);
void func_80025084(void *, void *, s32);
void func_80026500(void *, void *, s32, s32);
s32 func_8002ABE0(void *, s32 *);
s16 func_80029D54(void *, void *);
s32 func_80029F5C(void *, s32);
void func_80026BE0(void *, s32, s32);
void func_8002A890(void *, s32);
void func_8002A7E0(void *, f32);
f32 func_80028B74(s32);
void func_80020E40(void *, void *);
void func_80020E74(void *);
extern u32 osSetIntMask(u32);

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_800221B0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_8002241C.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80022D1C.s")
#else
// NONMATCHING: core1 jump-table function; -O0 original spills its arg and reloads it, dead b/nop tails, table stays in asm/data
void func_80022D1C(void *arg0) {
    s16 sp18;

    if (*(void **)((u8 *)arg0 + 0x18) == NULL) {
        return;
    }
    func_80025084(*(void **)((u8 *)arg0 + 0x18), &sp18, 1);
    switch (sp18) {
    case 1:
        func_80023008(arg0, &sp18);
        func_80024DD8(arg0);
        break;
    case 3:
        func_80024A5C(arg0, (u8 *)&sp18);
        func_80024DD8(arg0);
        break;
    case 4:
        *(s32 *)((u8 *)arg0 + 0x2C) = 2;
        sp18 = 0x10;
        func_80026500((u8 *)arg0 + 0x48, &sp18, 0x7FFFFFFF, 0);
        break;
    case 18:
    case 19:
    case 20:
        func_80024DD8(arg0);
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80022E20.s")
#else
// NONMATCHING: -O0 original spills its args and reloads them, unfilled delay slots, dead b/nop tail; build keeps them in s-registers
void func_80022E20(void *arg0, u8 arg1) {
    u8 *p;

    p = *(u8 **)((u8 *)arg0 + 0x64);
    while (p != NULL) {
        if ((p[0x35] == arg1) && (p[0x38] != 3)) {
            s16 v = func_80029D54(p, arg0);
            s32 w = func_80029F5C(p, *(s32 *)((u8 *)arg0 + 0x1C));
            func_80026BE0(p + 4, v, w);
        }
        p = *(u8 **)p;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80022ECC.s")
#else
// NONMATCHING: -O0 original spills its args/locals and reloads them, unfilled delay slots, dead b/nop tail; build keeps them in s-registers
void func_80022ECC(void *arg0, u8 arg1) {
    u8 *tbl;
    u8 *p;
    s8 v;
    f32 f;
    s16 idx;

    tbl = *(u8 **)((u8 *)arg0 + 0x60);
    v = *(s8 *)(tbl + arg1 * 56 + 0x12) - 0x40;
    f = *(f32 *)(tbl + arg1 * 56 + 0x14);
    p = *(u8 **)((u8 *)arg0 + 0x64);
    while (p != NULL) {
        if (p[0x35] == arg1) {
            idx = *(u8 *)(tbl + arg1 * 56 + 0x11);
            func_8002A890(p + 4, idx);
            if (idx != 0) {
                s32 a = p[0x36] - *(u8 *)(*(u8 **)(p + 0x20) + 0x14) + v;
                f32 r = func_80028B74(a);
                func_8002A7E0(p + 4, r * 440.0f * f);
            }
        }
        p = *(u8 **)p;
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80023008.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80024A5C.s")
#else
// NONMATCHING: -O0 original spills args/locals and reloads them, unfilled delay slots, dead b/nop tails; build keeps them in s-registers
void func_80024A5C(void *arg0, u8 *arg1) {
    u8 *b;
    s32 v;
    s32 saved;
    Unk80024A5CNode *node;
    Unk80024A5CNode *next;
    Unk80024A5CNode *tail;
    s32 sum;
    s32 tmp;

    b = arg1 + 4;
    sum = 0;
    tail = NULL;
    if ((*(u8 *)(arg1 + 8) == 0xFF) && (*(u8 *)(arg1 + 9) == 0x51)) {
        saved = *(s32 *)((u8 *)arg0 + 0x24);
        v = (*(u8 *)(b + 7) << 16) | (*(u8 *)(b + 8) << 8) | *(u8 *)(b + 9);
        func_80024D90(arg0, (f32)v);
        node = *(Unk80024A5CNode **)((u8 *)arg0 + 0x50);
        if (node != NULL) {
            do {
                sum += node->unk8;
                next = node->unk0;
                if (node->unkC == 0x15) {
                    func_80020E74(node);
                    if (tail != NULL) {
                        func_80020E40(node, tail);
                    } else {
                        node->unk0 = NULL;
                        node->unk4 = NULL;
                        tail = node;
                    }
                    tmp = sum;
                    if (next != NULL) {
                        sum -= node->unk8;
                        next->unk8 += node->unk8;
                    }
                    node->unk8 = tmp;
                }
                node = next;
            } while (node != NULL);
        }
        node = tail;
        if (node != NULL) {
            do {
                next = node->unk0;
                node->unk8 = *(s32 *)((u8 *)arg0 + 0x24) * (node->unk8 / saved);
                func_80024C9C((u8 *)arg0 + 0x48, (u8 *)node);
                node = next;
            } while (node != NULL);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80024C9C.s")
#else
// NONMATCHING: -O0 original spills args/locals and reloads them, unfilled delay slots, dead b/nop tails; build keeps them in registers
void func_80024C9C(void *arg0, Unk80024A5CNode *arg1) {
    Unk80024A5CNode **p;
    Unk80024A5CNode *n;
    u32 mask;

    mask = osSetIntMask(1);
    p = (Unk80024A5CNode **)((u8 *)arg0 + 8);
    for (;;) {
        n = *p;
        if (n == NULL) {
            func_80020E40(arg1, p);
            break;
        }
        if (arg1->unk8 < n->unk8) {
            n->unk8 = n->unk8 - arg1->unk8;
            func_80020E40(arg1, p);
            break;
        }
        arg1->unk8 = arg1->unk8 - n->unk8;
        p = &n->unk0;
    }
    osSetIntMask(mask);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80024D90.s")
#else
// NONMATCHING: -O0 original spills its arg and reloads it, unfilled delay slots, dead b/nop tail; build uses f12 and branch-likely
void func_80024D90(void *arg0, f32 arg1) {
    if (*(void **)((u8 *)arg0 + 0x18) != NULL) {
        *(s32 *)((u8 *)arg0 + 0x24) = (s32)(arg1 * *(f32 *)(*(u8 **)((u8 *)arg0 + 0x18) + 0x8));
    } else {
        *(s32 *)((u8 *)arg0 + 0x24) = 0x1E8;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80024DD8.s")
#else
// NONMATCHING: -O0 original spills its arg and reloads it, unfilled delay slots, dead b/nop tails, 48-byte frame; build uses a 40-byte frame
void func_80024DD8(void *arg0) {
    s32 sp1C;
    s16 sp20;

    if ((*(s32 *)((u8 *)arg0 + 0x2C) == 1) && (*(void **)((u8 *)arg0 + 0x18) != NULL)) {
        if (!func_8002ABE0(*(void **)((u8 *)arg0 + 0x18), &sp1C)) {
            return;
        }
        sp20 = 0;
        func_80026500((u8 *)arg0 + 0x48, &sp20, *(s32 *)((u8 *)arg0 + 0x24) * sp1C, 0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80024E70.s")
#else
// NONMATCHING: -O0 original masks its arg with andi 0xff, stores and reloads it, unfilled delay slot; build spills it and stores after jr
void func_80024E70(void *arg0, u32 arg1) {
    *(u8 *)((u8 *)arg0 + 0x88) = arg1;
}
#endif

void func_80024E80(void) {
}
