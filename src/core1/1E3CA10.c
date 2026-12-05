#include "common.h"

typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ s32 unk8[32];
} Struct1E3CA10_0;

typedef struct {
    /* 0x000 */ Struct1E3CA10_0 *unk0;
    /* 0x004 */ u32 unk4;
    /* 0x008 */ f32 unk8;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ u8 *unk18[32];
    /* 0x098 */ u8 *unk98[32];
    /* 0x118 */ u8 unk118[32];
    /* 0x138 */ u8 unk138[32];
    /* 0x158 */ s32 unk158[32];
} Struct1E3CA10;

typedef struct {
    /* 0x000 */ u32 unk0;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ s32 unk8;
    /* 0x00C */ u8 *unkC[32];
    /* 0x08C */ u8 *unk8C[32];
    /* 0x10C */ u8 unk10C[32];
    /* 0x12C */ u8 unk12C[32];
    /* 0x14C */ s32 unk14C[32];
} Struct1E3CA10_2;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 pad2[2];
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
    /* 0x0C */ s32 unkC;
} Struct1E3CA10_3;

void func_80024EE0(void *arg0, void *arg1);
void func_80025084(Struct1E3CA10 *arg0, Struct1E3CA10_3 *arg1, s32 arg2);
s32 func_80025224(Struct1E3CA10 *arg0, s32 arg1, Struct1E3CA10_3 *arg2, s32 arg3);
s32 func_80025668(void *arg0);
void func_80025680(Struct1E3CA10 *arg0, Struct1E3CA10_2 *arg1);
void func_80025750(Struct1E3CA10 *arg0, Struct1E3CA10_2 *arg1);
void func_80025820(Struct1E3CA10 *arg0, Struct1E3CA10_2 *arg1, u32 arg2);
void func_8002597C(Struct1E3CA10 *arg0, Struct1E3CA10_2 *arg1, s32 arg2, s32 arg3);
u8 func_80025BF0(Struct1E3CA10 *arg0, s32 arg1);
s32 func_80025DE4(Struct1E3CA10 *arg0, s32 arg1);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3CA10/func_80024EE0.s")
#else
// NONMATCHING: -O0 original; arg0, arg1 and i live in frame slots and are reloaded at each use, no saved s-registers,
// loop exit is `sltu`/`bnez; nop` with a dead `b; nop` tail; -O2 keeps them in a0/s0-s5, uses a walk pointer and
// branch-likely (beqzl) and hoists the 0x4F80 int->float correction constant out of the loop
void func_80024EE0(void *arg0_, void *arg1_)
{
    Struct1E3CA10 *arg0;
    u8 *arg1;
    s32 i;

    arg0 = arg0_;
    arg1 = arg1_;
    arg0->unk0 = (Struct1E3CA10_0 *)arg1;
    arg0->unk4 = 0;
    arg0->unk10 = 0;
    arg0->unkC = 0;
    arg0->unk14 = 1;
    for (i = 0; i < arg0->unk0->unk4; i++) {
        arg0->unk138[i] = 0;
        arg0->unk98[i] = NULL;
        arg0->unk118[i] = 0;
        if (arg0->unk0->unk8[i] != 0) {
            arg0->unk4 |= 1 << i;
            arg0->unk18[i] = arg1 + arg0->unk0->unk8[i];
            arg0->unk158[i] = func_80025DE4(arg0, i);
        } else {
            arg0->unk18[i] = NULL;
        }
    }
    arg0->unk8 = 1.0f / (f32)arg0->unk0->unk0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3CA10/func_80025084.s")
#else
// NONMATCHING: -O0 original; arg0..arg2, best, cur, bestidx and i all live in frame slots and are reloaded at each
// use, every table index is recomputed from scratch, and the loops are `do {} while` with dead `b; nop` tails
void func_80025084(Struct1E3CA10 *arg0, Struct1E3CA10_3 *arg1, s32 arg2)
{
    s32 best;
    s32 cur;
    s32 bestidx;
    s32 i;

    best = -1;
    cur = arg0->unk10;
    i = 0;
    while (i < arg0->unk0->unk4) {
        if ((arg0->unk4 >> i) & 1) {
            if (arg0->unk14 != 0) {
                arg0->unk158[i] -= cur;
            }
            if ((u32)arg0->unk158[i] < (u32)best) {
                best = arg0->unk158[i];
                bestidx = i;
            }
        }
        i++;
    }
    func_80025224(arg0, bestidx, arg1, arg2);
    arg1->unk4 = best;
    arg0->unkC += best;
    arg0->unk10 = best;
    if (arg1->unk0 != 0x12) {
        arg0->unk158[bestidx] += func_80025DE4(arg0, bestidx);
    }
    arg0->unk14 = 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3CA10/func_80025224.s")
#else
// NONMATCHING: -O0 original; arg0..arg3 and every local byte live in frame slots and are reloaded before each use
// (b at 0x2B, c and the 0x2E halves at 0x23, the 0x2D cursor at 0x24 and the accumulated value at 0x2C), no saved
// s-registers, and the 0x2D pointer walk is done with stack slots; -O2 keeps them in s0-s2/a-registers and does the
// walk with `lbu` offsets. Same call list (8x func_80025BF0 then func_80025DE4), stores, offsets and masks
s32 func_80025224(Struct1E3CA10 *arg0, s32 arg1, Struct1E3CA10_3 *arg2, s32 arg3)
{
    u8 b;
    u8 c;
    u8 *p;
    u8 d;
    u8 cnt;
    s32 v;

    b = func_80025BF0(arg0, arg1);
    if (b == 0xFF) {
        c = func_80025BF0(arg0, arg1);
        if (c == 0x51) {
            arg2->unk0 = 3;
            arg2->unk8 = b;
            arg2->unk9 = c;
            *(u8 *)((u8 *)arg2 + 0xB) = func_80025BF0(arg0, arg1);
            *(u8 *)((u8 *)arg2 + 0xC) = func_80025BF0(arg0, arg1);
            *(u8 *)((u8 *)arg2 + 0xD) = func_80025BF0(arg0, arg1);
            arg0->unk138[arg1] = 0;
            return 1;
        }
        if (c == 0x2F) {
            arg0->unk4 ^= 1 << arg1;
            if (arg0->unk4 != 0) {
                arg2->unk0 = 0x12;
            } else {
                arg2->unk0 = 4;
            }
            return 1;
        }
        if (c == 0x2E) {
            b = func_80025BF0(arg0, arg1);
            arg2->unkC = b << 8;
            b = func_80025BF0(arg0, arg1);
            arg2->unkC += b;
            arg0->unk138[arg1] = 0;
            arg2->unk0 = 0x13;
            return 1;
        }
        if (c == 0x2D) {
            p = arg0->unk18[arg1];
            d = *p;
            p++;
            cnt = *p;
            if (cnt == 0 || arg3 == 0) {
                *p = d;
                arg0->unk18[arg1] = p + 5;
            } else {
                if (cnt != 0xFF) {
                    *p = cnt - 1;
                }
                p++;
                v = *p++ << 24;
                v += *p++ << 16;
                v += *p++ << 8;
                v += *p++;
                arg0->unk18[arg1] = p - v;
            }
            arg0->unk138[arg1] = 0;
            arg2->unk0 = 0x14;
            return 1;
        }
        return 1;
    }

    arg2->unk0 = 1;
    if (b & 0x80) {
        arg2->unk8 = b & 0xF0;
        arg2->unk9 = arg1;
        arg2->unkA = func_80025BF0(arg0, arg1);
        arg0->unk138[arg1] = arg2->unk8;
    } else {
        arg2->unk8 = arg0->unk138[arg1];
        arg2->unkA = b;
        arg2->unk9 = arg1;
    }
    if ((arg2->unk8 & 0xF0) != 0xC0 && (arg2->unk8 & 0xF0) != 0xD0) {
        *(u8 *)((u8 *)arg2 + 0xB) = func_80025BF0(arg0, arg1);
        if ((arg2->unk8 & 0xF0) == 0x90) {
            arg2->unkC = func_80025DE4(arg0, arg1);
        }
    } else {
        *(u8 *)((u8 *)arg2 + 0xB) = 0;
    }
    return 1;
}
#endif

s32 func_80025668(void *arg0) {
    return *(s32 *)((u8 *)arg0 + 0xC);
}

void func_80025670(void) {
}

void func_80025678(void) {
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3CA10/func_80025680.s")
#else
// NONMATCHING: -O0 original keeps i in a stack slot and reloads it (frame 8); ours keeps it in a register and -O2 partially unrolls the loop
void func_80025680(Struct1E3CA10 *arg0, Struct1E3CA10_2 *arg1)
{
    u32 i;
    u32 count;

    arg0->unk4 = arg1->unk0;
    arg0->unkC = arg1->unk4;
    arg0->unk10 = arg1->unk8;

    count = arg0->unk0->unk4;
    if (count != 0) {
        for (i = 0; i < count; i++) {
            arg0->unk18[i] = arg1->unkC[i];
            arg0->unk98[i] = arg1->unk8C[i];
            arg0->unk118[i] = arg1->unk10C[i];
            arg0->unk138[i] = arg1->unk12C[i];
            arg0->unk158[i] = arg1->unk14C[i];
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3CA10/func_80025750.s")
#else
// NONMATCHING: -O0 original keeps i in a stack slot and reloads it (frame 8); ours keeps it in a register and -O2 partially unrolls the loop
void func_80025750(Struct1E3CA10 *arg0, Struct1E3CA10_2 *arg1)
{
    u32 i;
    u32 count;

    arg1->unk0 = arg0->unk4;
    arg1->unk4 = arg0->unkC;
    arg1->unk8 = arg0->unk10;

    count = arg0->unk0->unk4;
    if (count != 0) {
        for (i = 0; i < count; i++) {
            arg1->unkC[i] = arg0->unk18[i];
            arg1->unk8C[i] = arg0->unk98[i];
            arg1->unk10C[i] = arg0->unk118[i];
            arg1->unk12C[i] = arg0->unk138[i];
            arg1->unk14C[i] = arg0->unk158[i];
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3CA10/func_80025820.s")
#else
// NONMATCHING: -O0 original; the whole Struct1E3CA10 working copy lives in the frame (0x208 vs 0x228), arg0..arg2, i
// and the event struct are spilled and reloaded, indices are recomputed per field, the exit test is `bne`/`b; nop`
// instead of `beq`/`sltu`/`bnezl`, and the build keeps the copy and arg1 in s-registers
void func_80025820(Struct1E3CA10 *arg0, Struct1E3CA10_2 *arg1, u32 arg2)
{
    Struct1E3CA10 local;
    Struct1E3CA10_3 evt;
    u32 i;

    func_80024EE0(&local, arg0->unk0);
    do {
        arg1->unk0 = local.unk4;
        arg1->unk4 = local.unkC;
        arg1->unk8 = local.unk10;
        for (i = 0; i < arg0->unk0->unk4; i++) {
            arg1->unkC[i] = local.unk18[i];
            arg1->unk8C[i] = local.unk98[i];
            arg1->unk10C[i] = local.unk118[i];
            arg1->unk12C[i] = local.unk138[i];
            arg1->unk14C[i] = local.unk158[i];
        }
        func_80025084(&local, &evt, 0);
    } while (evt.unk0 != 4 && (u32)local.unkC < arg2);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3CA10/func_8002597C.s")
#else
// NONMATCHING: -O0 original; args, i and the slot counter live in frame slots and are reloaded, the local and rec
// records sit at fixed frame offsets (0x1F0 / 0x1C, frame 0x3D8 vs 0x418), no saved s-registers; -O2 keeps them in
// s0-s8, partially unrolls the zero-fill and 12-byte copy loops, indexes with `multu 460` instead of
// `idx*7<<2 + idx <<2 - idx <<2` and uses branch-likely (same calls, stores, offsets, 0x13/4/0x1CC strides)
void func_8002597C(Struct1E3CA10 *arg0, Struct1E3CA10_2 *arg1, s32 arg2, s32 arg3)
{
    Struct1E3CA10 local;
    Struct1E3CA10_2 rec;
    Struct1E3CA10_3 evt;
    s32 i;
    s32 slot;
    s32 idx;

    func_80024EE0(&local, arg0->unk0);
    for (i = 0; i < arg2; i++) {
        arg1[i].unk4 = 0;
    }
    slot = arg2;
    for (;;) {
        rec.unk0 = local.unk4;
        rec.unk4 = local.unkC;
        rec.unk8 = local.unk10;
        for (i = 0; i < arg0->unk0->unk4; i++) {
            rec.unkC[i] = local.unk18[i];
            rec.unk8C[i] = local.unk98[i];
            rec.unk10C[i] = local.unk118[i];
            rec.unk12C[i] = local.unk138[i];
            rec.unk14C[i] = local.unk158[i];
        }
        func_80025084(&local, &evt, 0);
        if (evt.unk0 == 0x13) {
            idx = evt.unkC >> 8;
            if ((u32)idx >= (u32)arg3 && (u32)idx < (u32)(arg3 + arg2)) {
                if (arg1[idx - arg3].unk4 == 0) {
                    arg1[idx - arg3] = rec;
                    slot--;
                    if (slot <= 0) {
                        break;
                    }
                }
            }
        }
        if (evt.unk0 == 4) {
            break;
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3CA10/func_80025BF0.s")
#else
// NONMATCHING: -O0 original; every intermediate byte lives in a stack slot (0xF/0xB/0xC/0xD/0xE/0x4), each table
// index is recomputed from arg0+arg1, no saved s-registers; -O2 keeps them in v0/v1/a-pointers and uses
// branch-likely, and merges the two `addu a0,a1` pointer computations (same loads, stores, offsets, 0xFE tests)
u8 func_80025BF0(Struct1E3CA10 *arg0, s32 arg1)
{
    u8 result;
    u8 a;
    u8 b;
    u8 c;
    u32 tmp;

    if (arg0->unk118[arg1] != 0) {
        result = *arg0->unk98[arg1];
        arg0->unk98[arg1]++;
        arg0->unk118[arg1]--;
    } else {
        result = *arg0->unk18[arg1];
        arg0->unk18[arg1]++;
        if (result == 0xFE) {
            a = *arg0->unk18[arg1];
            arg0->unk18[arg1]++;
            if (a != 0xFE) {
                b = *arg0->unk18[arg1];
                arg0->unk18[arg1]++;
                c = *arg0->unk18[arg1];
                arg0->unk18[arg1]++;
                tmp = (a << 8) + b;
                arg0->unk98[arg1] = arg0->unk18[arg1] - tmp - 4;
                arg0->unk118[arg1] = c;
                result = *arg0->unk98[arg1];
                arg0->unk98[arg1]++;
                arg0->unk118[arg1]--;
            }
        }
    }
    return result;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3CA10/func_80025DE4.s")
#else
// NONMATCHING: -O0 original spills args and locals to home/stack slots and reloads them, no saved s-registers; ours keeps them in s0-s2 (frame 40 vs 32)
s32 func_80025DE4(Struct1E3CA10 *arg0, s32 arg1)
{
    s32 val = func_80025BF0(arg0, arg1);
    s32 tmp;

    if (val & 0x80) {
        val &= 0x7F;
        do {
            tmp = func_80025BF0(arg0, arg1);
            val = (val << 7) + (tmp & 0x7F);
        } while (tmp & 0x80);
    }

    return val;
}
#endif
