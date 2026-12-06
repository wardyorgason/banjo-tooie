#include "common.h"

extern void func_80026500(void *, void *, s32, s32);
extern void func_8002CC9C(void *, s32, s32);
void *func_8002D030(void *, s16 *, s32, void *);
s32 func_8002D328(void *, s32, s32);
void func_800217F4(void *);
void func_80021884(void *);

typedef struct {
    /* 0x00 */ void *unk0;
    /* 0x04 */ void *unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ union {
        s32 w;
        f32 f;
        void *p;
        struct {
            s16 lo;
            s16 hi;
        } h;
    } unkC;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 pad16[2];
    /* 0x18 */ f32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
} Unk8002AD60Cmd;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u8 pad4[8];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 pad16[2];
    /* 0x18 */ f32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
} Unk8002AD60Snd;

typedef struct {
    /* 0x00 */ u8 pad0[0x44];
    /* 0x44 */ f32 unk44;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ void *unk54;
    /* 0x58 */ s16 unk58;
    /* 0x5A */ s16 unk5A;
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ s16 unk5E;
    /* 0x60 */ s16 unk60;
    /* 0x62 */ s16 unk62;
    /* 0x64 */ u16 unk64;
    /* 0x66 */ s16 unk66;
    /* 0x68 */ s16 unk68;
    /* 0x6A */ u16 unk6A;
    /* 0x6C */ s16 unk6C;
    /* 0x6E */ s16 unk6E;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ s32 unk74;
    /* 0x78 */ s32 unk78;
    /* 0x7C */ Unk8002AD60Cmd *unk7C;
    /* 0x80 */ void *unk80;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ u8 pad88[4];
    /* 0x8C */ u8 unk8C;
    /* 0x8D */ u8 pad8D[3];
    /* 0x90 */ s16 unk90;
    /* 0x92 */ s16 unk92;
    /* 0x94 */ u8 pad94[0x24];
    /* 0xB8 */ u32 unkB8;
} Unk8002AD60Seq;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ void *unk34;
} Unk8002AD60Game;

extern Unk8002AD60Game *D_800411F4;
extern s16 D_80041290[];
extern s16 D_8004138E[];
extern u8 D_8007EA30;
extern u8 D_8007EA31;
extern u8 D_8007EA32;
extern f32 D_80041D84;
extern f32 D_80041D90;

typedef struct {
    /* 0x00 */ u8 pad0[0x8C];
    /* 0x8C */ u8 unk8C;
} Unk8002BD40Inner;

typedef struct {
    /* 0x00 */ u8 pad0[0x08];
    /* 0x08 */ Unk8002BD40Inner *unk8;
    /* 0x0C */ u8 pad0C[0x0C];
    /* 0x18 */ s16 unk18;
} Unk8002BD40Snd;

typedef struct {
    /* 0x00 */ u8 pad0[0x08];
    /* 0x08 */ Unk8002BD40Snd *unk8;
} Unk8002BD40Node;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ u32 unk14;
    /* 0x18 */ u8 pad18[0x04];
    /* 0x1C */ Unk8002BD40Node **unk1C;
} Unk8002BD40Ent;

Gfx *func_8002B7C8(Unk8002AD60Seq *, s16 *, s16 *, s32, void *);
s16 func_8002BAAC(f32, f32, s32, s16 *);
s16 func_8002BCBC(s16, s32, s16, u16);
s32 func_8002B684(Unk8002AD60Seq *, s32, void *);
Gfx *func_8002BD40(void *, Gfx *, s32, s32 *);
void *func_8002AD60(Unk8002AD60Seq *, void *, void *);
void *func_8002D030(void *, s16 *, s32, void *);
u32 osVirtualToPhysical(void *);
f32 sqrtf(f32);

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
    /* 0x0C */ s32 unkC;
} Unk8002ACE0Arg;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E42810/func_8002ACE0.s")
#else
// NONMATCHING: -O0-style original (every argument spilled to its home slot and reloaded as a byte,
// a copy of arg1 made at sp+0x1C, unfilled delay slots, dead `b` before the epilogue) plus an 8-byte
// frame/slot shift; same struct stores (0x20/0x24/0x28..0x2B/0x2C), constants, arg1 pass-through and call.
void func_8002ACE0(void *arg0, s32 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5) {
    Unk8002ACE0Arg sp20;

    sp20.unk0 = 2;
    sp20.unk4 = 0;
    sp20.unk8 = arg2;
    sp20.unk9 = arg3;
    sp20.unkA = arg4;
    sp20.unkB = arg5;
    sp20.unkC = 0;
    func_80026500((u8 *)arg0 + 0x48, &sp20, arg1, 0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E42810/func_8002AD60.s")
#else
// NONMATCHING: core1 jump-table function (jtbl_80041D40 stays in asm/data); -O0 original spills every argument
// and local to the frame and reloads it at each use, empty delay slots and dead `b` tails throughout. Same case
// values, bodies in .text order, offsets, widths and constants, and the same calls in the same order.
void *func_8002AD60(Unk8002AD60Seq *arg0, void *arg1, void *arg2) {
    s32 remain;
    s16 off;
    s16 pos;
    void *prev;
    void *start;
    void *cursor;
    Unk8002AD60Cmd *cmd;
    Unk8002AD60Cmd *cur;
    s32 bytes;
    u32 t;

    remain = 0xB8;
    pos = 0;
    off = 0;
    prev = arg1;
    cursor = arg2;
    while (arg0->unk7C != NULL) {
        start = prev;
        prev = arg0->unk7C->unk4;
        bytes = (((s32)((u8 *)prev - (u8 *)start) + 0xB7) / 0xB8) * 0xB8;
        if (bytes == 0) {
            prev = start;
        }
        if (remain < bytes) {
            break;
        }
        cmd = arg0->unk7C;
        switch ((u16)cmd->unk8) {
            case 0xD:
                if (cmd->unkA != 0) {
                    arg0->unk48 = 1;
                }
                func_8002CC9C(arg0, 5, cmd->unk20);
                arg0->unk84 = 1;
                arg0->unk78 = 1;
                arg0->unk70 = 0;
                arg0->unk74 = ((cmd->unk1C + 0xB7) / 0xB8) * 0xB8;
                arg0->unk5A = (s16)((cmd->unk10 * 2) / 2);
                arg0->unk58 = cmd->unk12;
                arg0->unk60 = (s16)(((s32)D_80041290[cmd->unk13 & 0x7F] & 0xFFFE) | ((s32)cmd->unk13 >> 7));
                if (D_8007EA30 == 0) {
                    arg0->unk60 = (s16)(arg0->unk60 & 0xFFFE);
                }
                arg0->unk62 = (s16)((s32)D_8004138E[-(s32)(cmd->unk13 & 0x7F)] & 0xFFFE);
                if (D_8007EA32 != 0) {
                    arg0->unk58 = (s16)((arg0->unk58 >> 1) + 0x20);
                } else if (D_8007EA31 != 0) {
                    arg0->unk58 = 0x40;
                }
                if (cmd->unk1C != 0) {
                    arg0->unk5C = 1;
                    arg0->unk5E = 1;
                } else {
                    arg0->unk5C = (s16)(((s32)((u32)(s32)D_80041290[arg0->unk58] * (u32)(s32)arg0->unk5A)) >> 15);
                    arg0->unk5E = (s16)(((s32)((u32)(s32)D_8004138E[-(s32)arg0->unk58] * (u32)(s32)arg0->unk5A)) >> 15);
                }
                arg0->unk44 = cmd->unkC.f;
                arg0->unk92 = cmd->unk15;
                arg0->unk90 = (s16)(s32)cmd->unk18;
                arg0->unkB8 = 1;
                arg0->unk8C = cmd->unk14;
                break;
            case 0xB:
            case 0xC:
            case 0x10:
                cursor = (Gfx *)func_8002B7C8(arg0, &pos, &off, bytes, cursor);
                cmd = arg0->unk7C;
                if (arg0->unk70 < arg0->unk74) {
                    arg0->unk5C = func_8002BCBC(arg0->unk5C, arg0->unk70, arg0->unk66, arg0->unk64);
                    arg0->unk5E = func_8002BCBC(arg0->unk5E, arg0->unk70, arg0->unk6C, arg0->unk6A);
                } else {
                    arg0->unk68 = (s16)(((s32)((u32)(s32)D_80041290[arg0->unk58] * (u32)(s32)arg0->unk5A)) >> 15);
                    arg0->unk6E = (s16)(((s32)((u32)(s32)D_8004138E[-(s32)arg0->unk58] * (u32)(s32)arg0->unk5A)) >> 15);
                    arg0->unk70 = arg0->unk74;
                    arg0->unk5C = arg0->unk68;
                    arg0->unk5E = arg0->unk6E;
                }
                if (arg0->unk5C == 0) {
                    arg0->unk5C = 1;
                }
                if (arg0->unk5E == 0) {
                    arg0->unk5E = 1;
                }
                if (cmd->unk8 == 0xC) {
                    if (D_8007EA32 != 0) {
                        arg0->unk58 = (s16)((cmd->unkC.h.hi >> 1) + 0x20);
                    } else if (D_8007EA31 != 0) {
                        arg0->unk58 = 0x40;
                    } else {
                        arg0->unk58 = (s16)cmd->unkC.w;
                    }
                }
                if (cmd->unk8 == 0xB) {
                    arg0->unk70 = 0;
                    arg0->unk5A = (s16)((cmd->unkC.w * 2) / 2);
                    arg0->unk74 = ((*(s32 *)&cmd->unk10 + 0xB7) / 0xB8) * 0xB8;
                }
                if (cmd->unk8 == 0x10) {
                    if ((((arg0->unk60 ^ arg0->unk62) & 1) != ((cmd->unkC.w + 1) >> 7)) && (D_8007EA30 != 0)) {
                        if (arg0->unk58 < 0x41) {
                            arg0->unk62 = (s16)(arg0->unk62 ^ 1);
                        } else {
                            arg0->unk60 = (s16)(arg0->unk60 ^ 1);
                        }
                    }
                    t = (u32)(arg0->unk60 & 1);
                    arg0->unk60 = (s16)(((s32)D_80041290[cmd->unkC.w & 0x7F] & 0xFFFE) | t);
                    t = (u32)(arg0->unk62 & 1);
                    arg0->unk62 = (s16)(((s32)D_8004138E[-(s32)(cmd->unkC.w & 0x7F)] & 0xFFFE) | t);
                }
                arg0->unk78 = 1;
                break;
            case 0xE:
                if (cmd->unkA != 0) {
                    arg0->unk48 = 1;
                }
                func_8002CC9C(arg0, 5, cmd->unkC.w);
                arg0->unk84 = 1;
                break;
            case 0xF:
                cursor = (Gfx *)func_8002B7C8(arg0, &pos, &off, bytes, cursor);
                func_8002B684(arg0, 4, NULL);
                break;
            case 0x0:
                *(s32 *)((u8 *)cmd->unkC.p + 0x88) = 0;
                func_80021884(cmd->unkC.p);
                break;
            case 0x7:
                cursor = (Gfx *)func_8002B7C8(arg0, &pos, &off, bytes, cursor);
                arg0->unk44 = cmd->unkC.f;
                break;
            case 0x8:
                cursor = (Gfx *)func_8002B7C8(arg0, &pos, &off, bytes, cursor);
                arg0->unk48 = 1;
                break;
            case 0x5:
                cursor = (Gfx *)func_8002B7C8(arg0, &pos, &off, bytes, cursor);
                func_8002CC9C(arg0, 5, cmd->unkC.w);
                break;
            default:
                cursor = (Gfx *)func_8002B7C8(arg0, &pos, &off, bytes, cursor);
                func_8002B684(arg0, cmd->unk8, cmd->unkC.p);
                break;
        }
        off = (s16)(off + bytes * 2);
        remain -= bytes;
        cur = arg0->unk7C;
        arg0->unk7C = cur->unk0;
        if (arg0->unk7C == NULL) {
            arg0->unk80 = NULL;
        }
        func_800217F4(cur);
    }
    cursor = (Gfx *)func_8002B7C8(arg0, &pos, &off, remain, cursor);
    if (arg0->unk74 < arg0->unk70) {
        arg0->unk70 = arg0->unk74;
    }
    return cursor;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E42810/func_8002B684.s")
#else
// NONMATCHING: -O0 original; args homed to the frame and reloaded at each use, empty delay slots, dead `b` tails,
// case tests as a beq chain on a register copy; same offsets (0x7C/0x80/0x84/0x78/0x5A/0x74/0x4C/0x50/0x48),
// widths (sw/sh/swc1), constants (1, 4) and both calls to func_8002D328.
s32 func_8002B684(Unk8002AD60Seq *arg0, s32 arg1, void *arg2) {
    switch (arg1) {
        case 3:
            if (arg0->unk80 != NULL) {
                *(s32 *)arg0->unk80 = (s32)arg2;
            } else {
                arg0->unk7C = arg2;
            }
            arg0->unk80 = arg2;
            break;
        case 4:
            arg0->unk78 = 1;
            arg0->unk84 = 0;
            arg0->unk5A = 1;
            arg0->unk74 = 0;
            arg0->unk4C = 0.0f;
            arg0->unk50 = 1;
            arg0->unk48 = 0;
            func_8002D328(arg0, 4, (s32)arg2);
            break;
        case 9:
            arg0->unk84 = 1;
            break;
        default:
            func_8002D328(arg0, arg1, (s32)arg2);
            break;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E42810/func_8002B7C8.s")
#else
// NONMATCHING: -O0 original; every argument and local copied to a frame slot and reloaded at each use, pointer
// incremented in the frame, empty delay slots, dead `b` tails; same offsets and widths, same constants
// (0x09060000/0x09040000/0x09000000/0x03010000/0x03000000, 0x170, 0xB8), same andi 0xFFFF truncations, and the
// same five calls in the same order (func_8002D030, func_8002BAAC twice, osVirtualToPhysical twice), each cmd[0]
// store still before and each cmd[1] store still after its call.
Gfx *func_8002B7C8(Unk8002AD60Seq *arg0, s16 *arg1, s16 *arg2, s32 arg3, void *arg4) {
    Gfx *p;
    u32 *cmd;

    p = arg4;
    if (arg0->unk84 != 1 || arg3 == 0) {
        return p;
    }
    p = func_8002D030(arg0, arg1, arg3, arg4);
    if (arg0->unk78 != 0) {
        arg0->unk78 = 0;
        arg0->unk68 = (s16)(((s32)((u32)(s32)D_80041290[arg0->unk58] * (u32)(s32)arg0->unk5A)) >> 15);
        arg0->unk66 = func_8002BAAC((f32)arg0->unk5C, (f32)arg0->unk68, arg0->unk74, &arg0->unk64);
        arg0->unk6E = (s16)(((s32)((u32)(s32)D_8004138E[-(s32)arg0->unk58] * (u32)(s32)arg0->unk5A)) >> 15);
        arg0->unk6C = func_8002BAAC((f32)arg0->unk5E, (f32)arg0->unk6E, arg0->unk74, &arg0->unk6A);
        cmd = (u32 *)p;
        p = (Gfx *)((u8 *)p + 8);
        cmd[0] = ((u32)arg0->unk5C & 0xFFFF) | 0x09060000;
        cmd[1] = (((u32)arg0->unk60 & 0xFFFF) << 16) | ((u32)arg0->unk62 & 0xFFFF);
        cmd = (u32 *)p;
        p = (Gfx *)((u8 *)p + 8);
        cmd[0] = ((u32)arg0->unk6E & 0xFFFF) | 0x09040000;
        cmd[1] = (((u32)arg0->unk6C & 0xFFFF) << 16) | ((u32)arg0->unk6A & 0xFFFF);
        cmd = (u32 *)p;
        p = (Gfx *)((u8 *)p + 8);
        cmd[0] = ((u32)arg0->unk68 & 0xFFFF) | 0x09000000;
        cmd[1] = (((u32)arg0->unk66 & 0xFFFF) << 16) | ((u32)arg0->unk64 & 0xFFFF);
        cmd = (u32 *)p;
        p = (Gfx *)((u8 *)p + 8);
        cmd[0] = ((u32)arg0->unk5E & 0xFFFF) | 0x03010000;
        cmd[1] = osVirtualToPhysical(arg0->unk54);
    } else {
        cmd = (u32 *)p;
        p = (Gfx *)((u8 *)p + 8);
        cmd[0] = 0x03000000;
        cmd[1] = osVirtualToPhysical(arg0->unk54);
    }
    *arg1 = (s16)(*arg1 + 0x170);
    arg0->unk70 = arg0->unk70 + 0xB8;
    return p;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E42810/func_8002BAAC.s")
#else
// NONMATCHING: -O0 original; every argument and float temporary lives in a frame slot and is reloaded at each use,
// the int results pass through 16-bit stack slots (mine uses sll/sra), empty delay slots, dead `b` tails; same
// constants (1.0f, 2.0f, D_80041D84 = 65535.0f), same stores (sh -1 / sh 0 to arg3, sh of the truncated product),
// same comparisons and the same IDO fp->int cast fixup.
s16 func_8002BAAC(f32 arg0, f32 arg1, s32 arg2, s16 *arg3) {
    f32 step;
    f32 v;
    s32 n;
    s32 m;

    if (arg2 == 0) {
        if (arg0 <= arg1) {
            *arg3 = -1;
            return 0x7FFF;
        }
        *arg3 = 0;
        return -0x8000;
    }
    step = 1.0f / (f32)arg2;
    if (arg1 < 1.0f) {
        arg1 = 1.0f;
    }
    if (arg0 <= 0.0f) {
        arg0 = 1.0f;
    }
    v = (arg1 - arg0) * step * 8.0f;
    n = (s16)(s32)v;
    v = v - (f32)n;
    n = (s16)(n - 1);
    v = v + 1.0f;
    m = (s16)(s32)v;
    n = (s16)(n + m);
    v = v - (f32)m;
    *arg3 = (s16)(s32)(D_80041D84 * v);
    return n;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E42810/func_8002BCBC.s")
#else
// NONMATCHING: -O0-style original (8-byte frame, every intermediate spilled and reloaded, unfilled delay
// slots, dead `b` tails, the early exit tested the other way round); same multu/sra-16/addu arithmetic,
// operands, widths and the single call-free body.
s16 func_8002BCBC(s16 arg0, s32 arg1, s16 arg2, u16 arg3) {
    s32 t;

    arg1 = arg1 >> 3;
    if (arg1 != 0) {
        t = ((s32)((u32)arg3 * (u32)arg1)) >> 16;
        t += (s32)((u32)arg2 * (u32)arg1);
        arg0 = (s16)(arg0 + t);
    }
    return arg0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E42810/func_8002BD40.s")
#else
// NONMATCHING: -O0 original; the gfx cursor and loop index live in frame slots and are reloaded at every use,
// empty delay slots, dead `b` tails, and the second loop tests the sentinel with an extra `lw` before it, so
// its two condition branches have swapped polarity (same result). Same offsets (ent 0x14 count, 0x1C list;
// snd 0x18, 0x8 then 0x8C), widths (lbu 0x8C, lh 0x18, sw 0x0/0x4, swc1-free), constants (0x20007C0, 0x2E0,
// 0x4E0, 0x650, 0x40, 0x3E, 7) and the same calls in the same order (func_8002AD60, sqrtf, func_8002AD60).
Gfx *func_8002BD40(void *arg0, Gfx *arg1, s32 arg2, s32 *arg3) {
    Unk8002BD40Ent *ent;
    Unk8002BD40Node **list;
    Unk8002BD40Node *node;
    Unk8002BD40Snd *snd;
    Gfx *gfx;
    u32 *cmd;
    s32 count;
    s32 i;
    s32 max;
    s32 n;
    s32 scale;

    ent = (Unk8002BD40Ent *)((u8 *)D_800411F4->unk34 + arg2 * 0x48);
    list = ent->unk1C;
    count = 0;
    max = 1;
    cmd = (u32 *)arg1;
    gfx = arg1 + 1;
    cmd[0] = 0x20007C0;
    cmd[1] = 0x2E0;
    *arg3 = 0;
    for (i = 0; i < ent->unk14; i++) {
        node = list[i];
        snd = node->unk8;
        if (snd != NULL && snd->unk18 == arg2 && snd->unk8 != NULL && snd->unk8->unk8C >= 0x40) {
            gfx = (Gfx *)func_8002AD60((Unk8002AD60Seq *)node, arg0, gfx);
            (*arg3)++;
            count++;
            if ((u32)max < (u32)node->unk8->unk8->unk8C) {
                max = node->unk8->unk8->unk8C;
            }
        }
    }
    if (count != 0) {
        n = max - 0x3E;
        if ((u32)n < 7) {
            /* the original does 65536.0f / (f32)n and truncates; over the reachable n = 1..6 integer division
               gives exactly the same results (65536, 32768, 21845, 16384, 13107, 10922) and needs no rodata */
            scale = 0x10000 / n;
        } else {
            scale = (s32)(D_80041D90 / sqrtf((f32)n));
        }
        cmd = (u32 *)gfx;
        gfx++;
        cmd[0] = 0x4E0;
        cmd[1] = (((u32)scale & 0xFFFF) << 16) | ((u32)n & 0xFFFF);
        cmd = (u32 *)gfx;
        gfx++;
        cmd[0] = 0x650;
        cmd[1] = (((u32)scale & 0xFFFF) << 16) | ((u32)n & 0xFFFF);
    }
    for (i = 0; i < ent->unk14; i++) {
        node = list[i];
        snd = node->unk8;
        /* emit the entries the first pass skipped: quiet sounds of this actor, and (actor 0) entries with no sound */
        if (!(snd != NULL && snd->unk18 == arg2 && (snd->unk8 == NULL || snd->unk8->unk8C < 0x40))) {
            if (snd != NULL || arg2 != 0) {
                continue;
            }
        }
        cmd = (u32 *)gfx;
        gfx = (Gfx *)func_8002AD60((Unk8002AD60Seq *)node, arg0, gfx);
        if (gfx != (Gfx *)cmd) {
            (*arg3)++;
        }
    }
    return gfx;
}
#endif
