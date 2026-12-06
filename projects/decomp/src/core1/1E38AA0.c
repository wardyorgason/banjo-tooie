#include "common.h"

void func_80020E74(void *);
void func_80020E40(void *, void *);
s32 func_800218C4(s32);

typedef struct Unk800411F4Node {
    /* 0x00 */ struct Unk800411F4Node *unk0;
    /* 0x04 */ u8 pad4[4];
    /* 0x08 */ s32 (*unk8)(void *);
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ s32 unk10;
} Unk800411F4Node;

typedef struct Unk1E38AA0Sub {
    /* 0x00 */ u8 pad0[2];
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u8 pad4[0x28];
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
} Unk1E38AA0Sub;

typedef struct Unk1E38AA0Chan {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ void **unk1C;
    /* 0x20 */ void *unk20;
    /* 0x24 */ u8 pad24[0x20];
    /* 0x44 */ Unk1E38AA0Sub *unk44;
} Unk1E38AA0Chan;

typedef struct Unk1E38AA0Pkt {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ Gfx *(*unk4)(void *, Gfx *, s32);
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
} Unk1E38AA0Pkt;

typedef struct Unk1E38AA0Entry {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ s32 unk8;
} Unk1E38AA0Entry;

typedef struct Unk1E38AA0Node {
    /* 0x00 */ void *unk0;
    /* 0x04 */ u8 pad4[0x20];
} Unk1E38AA0Node;

typedef void *(*Unk1E38AA0Fn)(void *);

typedef struct Unk1E38AA0Cfg {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ Unk1E38AA0Fn unk10;
    /* 0x14 */ void *unk14;
    /* 0x18 */ s32 unk18;
} Unk1E38AA0Cfg;

typedef struct Unk800411F4 {
    /* 0x00 */ Unk800411F4Node *unk0;
    /* 0x04 */ void *unk4;
    /* 0x08 */ void *unk8;
    /* 0x0C */ void *unkC;
    /* 0x10 */ void *unk10;
    /* 0x14 */ Unk800411F4Node *unk14;
    /* 0x18 */ void *unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ Unk1E38AA0Fn unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ Unk800411F4Node *unk2C;
    /* 0x30 */ Unk1E38AA0Pkt *unk30;
    /* 0x34 */ Unk1E38AA0Chan *unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ s32 unk4C;
} Unk800411F4;

extern Unk800411F4 *D_800411F4;
extern f32 D_80041980;
extern u8 D_8007EA30;
extern u8 D_8007EA31;
extern u8 D_8007EA32;
extern u8 D_8007EA33[];
extern u8 D_8007EA34[];
extern u8 D_8007EA35[];

void func_80021820(void);
s32 func_80021960(Unk800411F4Node **);
u32 *func_800295D0(u8 *, u32 *);
void func_80021A00(u8);
void func_80021AD0(s32, s32);
void *func_80020EE4(s32, s32, void *, s32, s32);
s32 func_80027220(s32, void *, void *);
Gfx *func_800272B0(void *, Gfx *, s32);
void func_800293B4(void *, void *(*)(void *), s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80020F70.s")
#else
// NONMATCHING: -O0 original: every argument and local is homed to the frame (arg0 sp+0x40, pool sp+0x2C,
// loop counters sp+0x3C/0x38, elem sp+0x34, list sp+0x30, nodes sp+0x28, node sp+0x24) and reloaded at
// each use, D_800411F4 is reloaded with its own lui per access, no saved s-registers, empty delay slots,
// and a dead `b; nop` before the epilogue. jal list identical (func_80020EE4, func_80020EE4,
// func_80027220, func_80020EE4 x3 per channel, func_80020EE4, func_80020E40, func_800293B4,
// func_80020EE4); every store is at the same offset and width on the same side of each call, including
// the 16-bit `sh zero, 2(chan->unk44)`.
void func_80020F70(void *arg0) {
    Unk1E38AA0Cfg *cfg;
    Unk1E38AA0Chan *chan;
    Unk1E38AA0Entry *elem;
    Unk1E38AA0Node *node;
    void *pool;
    void *list;
    void *nodes;
    s32 i;
    s32 j;

    cfg = arg0;
    pool = cfg->unk14;
    D_800411F4->unk0 = NULL;
    D_800411F4->unk38 = cfg->unk4;
    D_800411F4->unk20 = 0;
    D_800411F4->unk1C = 0;
    D_800411F4->unk40 = cfg->unk18;
    D_800411F4->unk44 = 0xB8;
    D_800411F4->unk24 = cfg->unk10;
    D_800411F4->unk48 = 0;
    D_800411F4->unk4C = 1;
    if (cfg->unkC >= 2) {
        D_800411F4->unk3C = 1;
    } else if (cfg->unkC <= 0) {
        D_800411F4->unk3C = 1;
    } else {
        D_800411F4->unk3C = cfg->unkC;
    }
    D_800411F4->unk34 = func_80020EE4(0, 0, pool, D_800411F4->unk3C, 0x48);
    for (i = 0; i < D_800411F4->unk3C; i++) {
        chan = D_800411F4->unk34;
        chan[i].unk14 = 0;
        chan[i].unk18 = cfg->unk4;
        chan[i].unk1C = func_80020EE4(0, 0, pool, cfg->unk4, 4);
        if (((u8 *)cfg)[i + 0x1C] != 0) {
            chan[i].unk20 = (void *)func_80027220(i, cfg, pool);
        } else {
            chan[i].unk20 = NULL;
        }
        chan[i].unk44 = func_80020EE4(0, 0, pool, 1, 0x38);
        chan[i].unk44->unk2 = 0;
        chan[i].unk44->unk2C = func_80020EE4(0, 0, pool, 1, 8);
        chan[i].unk44->unk30 = func_80020EE4(0, 0, pool, 1, 8);
    }
    D_800411F4->unk30 = func_80020EE4(0, 0, pool, 1, 0x14);
    D_800411F4->unk30->unk4 = func_800272B0;
    D_800411F4->unk4 = NULL;
    D_800411F4->unk8 = NULL;
    D_800411F4->unk14 = NULL;
    D_800411F4->unk18 = NULL;
    D_800411F4->unkC = NULL;
    D_800411F4->unk10 = NULL;
    list = func_80020EE4(0, 0, pool, cfg->unk4, 0xC0);
    for (i = 0; i < cfg->unk4; i++) {
        elem = (Unk1E38AA0Entry *)((u8 *)list + i * 0xC0);
        func_80020E40(elem, (u8 *)D_800411F4 + 4);
        elem->unk8 = 0;
        func_800293B4(elem, D_800411F4->unk24, (s32)pool);
        for (j = 0; j < D_800411F4->unk3C; j++) {
            chan = D_800411F4->unk34;
            chan[j].unk1C[chan[j].unk14] = elem;
            chan[j].unk14++;
        }
    }
    nodes = func_80020EE4(0, 0, pool, cfg->unk8, 0x24);
    D_800411F4->unk2C = NULL;
    for (i = 0; i < cfg->unk8; i++) {
        node = (Unk1E38AA0Node *)((u8 *)nodes + i * 0x24);
        node->unk0 = D_800411F4->unk2C;
        D_800411F4->unk2C = (Unk800411F4Node *)node;
    }
    D_800411F4->unk28 = (s32)pool;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021574.s")
#else
// NONMATCHING: -O0 original stores every argument and local to its stack home and reloads it at each
// use (arg1 sp+0x44, out sp+0x2C, arg3 sp+0x4C, ptr sp+0x38/0x34, n sp+0x30), reloads D_800411F4
// with its own lui per access, has no saved s-registers, empty delay slots, n*4 as two sll 1 and a
// dead `b; nop` tail. jal list identical (func_80021960, indirect node->unk8, func_800218C4,
// func_80021960, func_800295D0, func_80021820); all stores at the same offsets on the same side of
// each call.
s32 func_80021574(void *arg0, s32 *arg1, u32 arg2, s32 arg3) {
    Unk800411F4Node *node;
    u8 *ptr;
    u32 outv;
    s32 n;
    s32 r;

    ptr = (u8 *)arg0;
    outv = arg2;
    if (D_800411F4->unk0 == NULL) {
        *arg1 = 0;
        return (s32)arg0;
    }
    D_800411F4->unk1C = func_80021960(&node);
    while (D_800411F4->unk1C - D_800411F4->unk20 < arg3) {
        D_800411F4->unk1C &= ~0xF;
        r = node->unk8(node);
        node->unk10 += func_800218C4(r);
        D_800411F4->unk1C = func_80021960(&node);
    }
    D_800411F4->unk1C &= ~0xF;
    while (arg3 > 0) {
        n = (D_800411F4->unk44 < arg3) ? D_800411F4->unk44 : arg3;
        D_800411F4->unk48 = (s32)outv;
        ptr = (u8 *)func_800295D0((u8 *)D_800411F4->unk20, (u32 *)ptr);
        arg3 -= n;
        outv += n * 4;
        D_800411F4->unk20 += n;
    }
    *arg1 = (s32)(ptr - (u8 *)arg0) >> 3;
    func_80021820();
    return (s32)ptr;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021794.s")
#else
// NONMATCHING: -O0 original spills the popped node to sp+4, reloads D_800411F4 with its own lui per
// access, and has a dead `b; nop` tail. Same offsets (0x2C, 0x0), widths (lw/sw) and no calls.
void *func_80021794(void) {
    Unk800411F4Node *ret;

    ret = NULL;
    if (D_800411F4->unk2C != NULL) {
        ret = D_800411F4->unk2C;
        D_800411F4->unk2C = D_800411F4->unk2C->unk0;
        ret->unk0 = NULL;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_800217F4.s")
#else
// NONMATCHING: original (unoptimised-style core1) reloads D_800411F4 with its own lui per load and leaves the jr delay slot empty
void func_800217F4(Unk800411F4Node *arg0)
{
    arg0->unk0 = D_800411F4->unk2C;
    D_800411F4->unk2C = arg0;
}
#endif

void func_80021818(void) {
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021820.s")
#else
// NONMATCHING: -O0 original spills the loop node to sp+0x1C and reloads it for each call, reloads
// D_800411F4 with its own lui per access, and has a dead `b; nop` tail. Same offsets (0x14, 0x4),
// same two calls in the same order, loop re-reads unk14 each pass.
void func_80021820(void) {
    Unk800411F4Node *node;

    node = D_800411F4->unk14;
    if (node != NULL) {
        do {
            func_80020E74(node);
            func_80020E40(node, (u8 *)D_800411F4 + 0x4);
            node = D_800411F4->unk14;
        } while (node != NULL);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021884.s")
#else
// NONMATCHING: -O0 original spills/reloads the argument for each call and has a dead `b; nop` tail
void func_80021884(void *arg0) {
    func_80020E74(arg0);
    func_80020E40(arg0, (u8 *)D_800411F4 + 0x14);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_800218C4.s")
#else
// NONMATCHING: -O0 original stores the sum to sp+4 and reloads it before trunc.w.s, keeps the frame,
// and has a dead `b; nop` tail. Same operations in order (cvt.s.w x2, mul.s, div.s by D_80041980,
// add.s 0.5f, trunc.w.s), same constant 0.5f, no calls.
s32 func_800218C4(s32 arg0) {
    return (s32)((f32)arg0 * (f32)D_800411F4->unk40 / D_80041980 + 0.5f);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021928.s")
#else
// NONMATCHING: -O0 original spills/reloads the argument, applies the mask in the branch delay slot and has a dead tail
s32 func_80021928(s32 arg0) {
    return func_800218C4(arg0) & ~0xF;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021960.s")
#else
// NONMATCHING: -O0 original keeps the running minimum and the loop node in stack slots, reloads
// D_800411F4 with its own lui for every access, recomputes the difference into a temp for the store
// and has a dead `b; nop` tail. Same offsets (0x0, 0x10, 0x20), widths (lw/sw), comparison (slt
// signed) and loop.
s32 func_80021960(Unk800411F4Node **arg0) {
    Unk800411F4Node *node;
    s32 best;

    best = 0x7FFFFFFF;
    *arg0 = NULL;
    node = D_800411F4->unk0;
    while (node != NULL) {
        if (node->unk10 - D_800411F4->unk20 < best) {
            *arg0 = node;
            best = node->unk10 - D_800411F4->unk20;
        }
        node = node->unk0;
    }
    return (*arg0)->unk10;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021A00.s")
#else
// NONMATCHING: -O0 original spills the u8 arg to its home slot and reads it back with lbu, uses
// `lui at; sb` for each of the three globals, fills no delay slots, has a dead `b; nop` tail and a
// 0x28 frame. Same stores (0, then 1 for one case), same case values (1, 3, 4), same loop
// (i = 0; do func_80021AD0(i, 0); i++; while (i <= 0)) and one call.
void func_80021A00(u8 arg0) {
    s32 i;

    D_8007EA30 = 0;
    D_8007EA31 = 0;
    D_8007EA32 = 0;
    switch (arg0) {
    case 1:
        D_8007EA31 = 1;
        break;
    case 3:
        D_8007EA32 = 1;
        break;
    case 4:
        D_8007EA30 = 1;
        break;
    }
    i = 0;
    do {
        func_80021AD0(i, 0);
        i++;
    } while (i <= 0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021AD0.s")
#else
// NONMATCHING: -O0 original uses `lui at; addu at,at,a0; sb` for each indexed store, keeps a copy of
// arg1 in a2, spills nothing else and has a dead `b; nop` tail. Same offsets (0x30, 0x31, 0x33,
// 0x34, 0x35), widths (lbu/sb), case values (2, 3, 4, 5), branch senses and store order (both
// zero-stores before the switch, the arg1 store after it).
void func_80021AD0(s32 arg0, s32 arg1) {
    if (arg1 == 0) {
        arg1 = D_8007EA35[arg0];
    }
    D_8007EA33[arg0] = 0;
    D_8007EA34[arg0] = 0;
    if (arg1 == 2) {
        if (D_8007EA30 != 0) {
            D_8007EA34[arg0] = 1;
        }
    } else if (arg1 == 3) {
        if (D_8007EA30 != 0) {
            D_8007EA33[arg0] = 1;
        }
    } else if (arg1 == 4) {
        if (D_8007EA31 == 0) {
            D_8007EA33[arg0] = 1;
        }
    } else if (arg1 == 5) {
        if (D_8007EA31 == 0) {
            D_8007EA33[arg0] = 1;
            D_8007EA34[arg0] = 1;
        }
    }
    D_8007EA35[arg0] = arg1;
}
#endif
