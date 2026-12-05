#include "common.h"

/* --- declarations for the NONMATCHING C below --- */

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ u8 unk24;
    /* 0x25 */ u8 unk25;
    /* 0x26 */ u8 unk26;
    /* 0x27 */ u8 unk27;
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 unk29;
    /* 0x2A */ u8 unk2A;
    /* 0x2B */ u8 unk2B;
    /* 0x2C */ u8 unk2C;
    /* 0x2D */ u8 unk2D;
    /* 0x2E */ u8 unk2E;
    /* 0x2F */ u8 unk2F;
    /* 0x30 */ u8 pad30;
    /* 0x31 */ u8 unk31;
    /* 0x32 */ u8 unk32;
    /* 0x33 */ u8 unk33;
    /* 0x34 */ u8 unk34;
    /* 0x35 */ u8 pad35[3];
} Unk1E411A0_Elem; /* size 0x38 */

typedef struct Unk1E411A0_Node {
    /* 0x00 */ struct Unk1E411A0_Node *unk0;
    /* 0x04 */ u8 pad4[4];
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ u8 padE[2];
    /* 0x10 */ void *unk10;
    /* 0x14 */ void *unk14;
} Unk1E411A0_Node;

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
    /* 0x0C */ s16 unkC;
} Unk1E411A0_Env;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
} Unk1E411A0_Snd;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 pad2[2];
    /* 0x04 */ void *unk4;
} Unk1E411A0_Evt;

typedef struct {
    /* 0x00 */ u8 pad0[0x28];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ u8 pad2C[8];
    /* 0x34 */ u8 unk34;
    /* 0x35 */ u8 unk35;
    /* 0x36 */ u8 unk36;
    /* 0x37 */ u8 unk37;
    /* 0x38 */ u8 unk38;
    /* 0x39 */ u8 unk39;
    /* 0x3A */ u8 unk3A;
    /* 0x3B */ u8 unk3B;
} Unk1E411A0_Voice;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ Unk1E411A0_Voice *unk10;
} Unk1E411A0_VoiceP;

typedef struct Unk1E411A0_Obj {
    /* 0x00 */ struct Unk1E411A0_Obj *unk0;
    /* 0x04 */ u8 *unk4;
    /* 0x08 */ u8 pad8[0xC];
    /* 0x14 */ struct Unk1E411A0_Obj *unk14;
    /* 0x18 */ u8 pad18[4];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ u8 *unk20;
    /* 0x24 */ u8 pad24[4];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ u8 pad2C[8];
    /* 0x34 */ u8 unk34;
    /* 0x35 */ u8 unk35;
    /* 0x36 */ u8 unk36;
    /* 0x37 */ u8 unk37;
    /* 0x38 */ u8 unk38;
    /* 0x39 */ u8 unk39;
    /* 0x3A */ u8 unk3A;
    /* 0x3B */ u8 unk3B;
    /* 0x3C */ u8 pad3C[0x14];
    /* 0x50 */ Unk1E411A0_Node *unk50;
    /* 0x54 */ u8 pad54[0xC];
    /* 0x60 */ Unk1E411A0_Elem *unk60;
    /* 0x64 */ struct Unk1E411A0_Obj *unk64;
    /* 0x68 */ struct Unk1E411A0_Obj *unk68;
    /* 0x6C */ struct Unk1E411A0_Obj *unk6C;
    /* 0x70 */ u8 pad70[8];
    /* 0x78 */ void (*unk78)(void *);
    /* 0x7C */ f32 unk7C;
    /* 0x80 */ f32 unk80;
    /* 0x84 */ u8 pad84[4];
    /* 0x88 */ u8 unk88;
    /* 0x89 */ u8 unk89;
} Unk1E411A0_Obj;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ Unk1E411A0_Obj *unk10;
} Unk1E411A0_ObjP;

typedef struct {
    /* 0x00 */ u8 pad0[0x88];
    /* 0x88 */ u32 unk88;
} Unk1E411A0_B;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ Unk1E411A0_B *unk8;
} Unk1E411A0_Arg;

typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ u8 padA[2];
    /* 0x0C */ union {
        s32 i;
        f32 f;
    } unkC;
    /* 0x10 */ u32 unk10;
} Unk1E411A0_Sound;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
} Unk1E411A0_Pitch;

typedef struct {
    /* 0x00 */ void *unk0;
    /* 0x04 */ Gfx *(*unk4)(void *, Gfx *, s32);
} Unk1E411A0_Fns;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ void *unk20;
    /* 0x24 */ u8 pad24[0x20];
    /* 0x44 */ void *unk44;
} Unk1E411A0_Ent; /* size 0x48 */

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ u32 unk1C;
    /* 0x20 */ u8 pad20[0x10];
    /* 0x30 */ Unk1E411A0_Fns *unk30;
    /* 0x34 */ Unk1E411A0_Ent *unk34;
    /* 0x38 */ u8 pad38[8];
    /* 0x40 */ s32 unk40;
} Unk1E411A0_Game;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ u8 *unk20;
    /* 0x24 */ u8 pad24[0x10];
    /* 0x34 */ s16 unk34;
    /* 0x36 */ u8 pad36[0x2A];
    /* 0x60 */ Unk1E411A0_Elem *unk60;
} Unk1E411A0_ObjS16;

extern Unk1E411A0_Game *D_800411F4;
extern f32 D_80041D30;

Gfx *func_800272B0(void *, Gfx *, s32);
s32 func_80027AF0(void *, s32, void *);
void func_8002A150(Unk1E411A0_Obj *, s32);
void func_8002A318(Unk1E411A0_Obj *, s32, s32);
s32 func_800E9054(s32);
Unk1E411A0_Sound *func_80021794(void);
void func_8002B684(Unk1E411A0_B *, s32, Unk1E411A0_Sound *);
void func_80028C04(s16 *, f32);
void func_80020E74(Unk1E411A0_Node *);
void func_80020E40(Unk1E411A0_Node *, void *);
void func_800E9070(void *, s32);
void func_800E90A4(void *, s32);
void *func_800E9300(s32, s32);
Unk1E411A0_Env *func_800E93AC(s32);
void func_8002C5A0(s32 *, s16);
void func_80026BE0(void *, s16, void *);
void func_80026500(void *, void *, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_80029670.s")
#else
// NONMATCHING: -O0 original; arg0/arg1, prev and node all live in the frame and are reloaded at each use, and the
// equality test is a plain `bne` rather than the build's `bnel`
void func_80029670(Unk1E411A0_Obj *arg0, u8 *arg1)
{
    Unk1E411A0_Obj *prev;
    Unk1E411A0_Obj *node;

    prev = NULL;
    node = arg0->unk64;
    while (node != NULL) {
        if ((u8 *)node + 4 == arg1) {
            if (prev != NULL) {
                prev->unk0 = node->unk0;
            } else {
                arg0->unk64 = node->unk0;
            }
            if (arg0->unk68 == node) {
                arg0->unk68 = prev;
            }
            func_800E90A4(node->unk20, 1);
            node->unk0 = arg0->unk6C;
            arg0->unk6C = node;
            arg0->unk89--;
            break;
        }
        prev = node;
        node = node->unk0;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_8002976C.s")
#else
// NONMATCHING: -O0 original; arg0..arg2, node, next and the voice pointer are all spilled to frame slots and
// reloaded at each use (frame 0x40 vs 0x28), the event struct is built in the frame, and the `b; nop` tails are dead
void func_8002976C(Unk1E411A0_Obj *arg0, Unk1E411A0_VoiceP *arg1, s32 arg2)
{
    Unk1E411A0_Evt evt;
    Unk1E411A0_Voice *v;
    Unk1E411A0_Node *next;
    Unk1E411A0_Node *node;

    node = arg0->unk50;
    v = arg1->unk10;
    if (v->unk38 == 0 && node != NULL) {
        do {
            next = node->unk0;
            if (node->unkC == 6 && node->unk10 == arg1) {
                if (next != NULL) {
                    next->unk8 += node->unk8;
                }
                func_80020E74(node);
                func_80020E40(node, (u8 *)arg0 + 0x48);
            }
            node = next;
        } while (node != NULL);
    }
    v->unk37 = 0;
    v->unk38 = 3;
    v->unk34 = 0;
    v->unk28 = arg0->unk1C + arg2;
    func_8002C5A0((s32 *)arg1, 0);
    func_80026BE0(arg1, 0, (void *)arg2);
    evt.unk0 = 5;
    evt.unk4 = arg1;
    arg2 += 0x7D00;
    func_80026500((u8 *)arg0 + 0x48, &evt, arg2, 0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_800298E4.s")
#else
// NONMATCHING: -O0 original; args, ret, sum, node and next all live in the frame and are reloaded at each use, and the
// build hoists the next/unk8 loads ahead of the unkC test
s32 func_800298E4(Unk1E411A0_Obj *arg0, void *arg1, s32 arg2)
{
    u8 ret;
    s32 sum;
    Unk1E411A0_Node *next;
    Unk1E411A0_Node *node;

    ret = 1;
    sum = 0;
    node = arg0->unk50;
    while (node != NULL) {
        next = node->unk0;
        sum += node->unk8;
        if (node->unkC == 5 && node->unk10 == arg1) {
            if (arg2 < sum) {
                if (next != NULL) {
                    next->unk8 += node->unk8;
                }
                func_80020E74(node);
                func_80020E40(node, (u8 *)arg0 + 0x48);
                break;
            }
            ret = 0;
            break;
        }
        node = next;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_80029A04.s")
#else
// NONMATCHING: -O0 original; every argument and local is spilled to the frame and reloaded (frame 0x20 vs 0x28, the
// build keeps arg0 in s0), the store order differs and the build uses `beqzl`/`bnezl`
Unk1E411A0_Obj *func_80029A04(Unk1E411A0_Obj *arg0, u8 arg1, u8 arg2, u8 arg3, void *arg4)
{
    Unk1E411A0_Obj *node;

    node = arg0->unk6C;
    if (arg0->unk88 < arg0->unk89) {
        return NULL;
    }
    if (node != NULL) {
        arg0->unk6C = node->unk0;
        node->unk0 = NULL;
        if (arg0->unk64 == NULL) {
            arg0->unk64 = node;
        } else {
            arg0->unk68->unk0 = node;
        }
        arg0->unk68 = node;
        node->unk35 = arg3;
        node->unk36 = arg1;
        node->unk37 = arg2;
        node->unk14 = node;
        node->unk28 = 0;
        arg0->unk89++;
        func_800E9070(arg4, 1);
    }
    return node;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_80029B18.s")
#else
// NONMATCHING: -O0 original; the node pointer is kept in the frame and reloaded at each use (and stored back per step)
Unk1E411A0_Obj *func_80029B18(Unk1E411A0_Obj *arg0, u8 arg1, u8 arg2)
{
    Unk1E411A0_Obj *node;

    node = arg0->unk64;
    if (node == NULL) {
        return NULL;
    }
    while (node->unk36 != arg1 || node->unk35 != arg2 || node->unk39 == 3 || node->unk39 == 4) {
        node = node->unk0;
        if (node == NULL) {
            return NULL;
        }
    }
    return node;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_80029BA0.s")
#else
// NONMATCHING: -O0 original; arg0..arg3, prog, low, high, mid and the record pointer all live in frame slots and are
// reloaded at each use (frame 0x30 vs 0x58), the element offset is recomputed for the found-path store, the loop and
// bound test are plain `bnez`/`beqz` with dead `b; nop` tails rather than the build's `bnezl`/`beqzl`, and there is no
// saved s-register
Unk1E411A0_Snd *func_80029BA0(Unk1E411A0_Obj *arg0, u8 arg1, u8 arg2, u8 arg3)
{
    Unk1E411A0_Snd *s;
    u8 *p;
    s32 prog;
    s32 low;
    s32 high;
    s32 mid;

    prog = arg0->unk60[arg3].unk33;
    low = 1;
    high = func_800E9054(prog);
    while (high >= low) {
        mid = (low + high) / 2;
        s = func_800E9300(prog, mid - 1);
        p = (u8 *)s + 0x10;
        if (arg1 >= p[2] && p[3] >= arg1 && arg2 >= p[0] && p[1] >= arg2) {
            arg0->unk60[arg3].unk34 = mid - 1;
            return s;
        }
        if (arg1 < p[2]) {
            high = mid - 1;
        } else if (arg2 >= p[0]) {
            low = mid + 1;
        } else if (p[3] < arg1) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return NULL;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_80029D54.s")
#else
// NONMATCHING: -O0 original; both products live in frame slots and are reloaded for the conditional and the final
// multiply (frame 8 vs 0) and the loads/stores are scheduled in a different order
s16 func_80029D54(Unk1E411A0_Obj *arg0, Unk1E411A0_ObjS16 *arg1)
{
    s32 a;
    s32 b;

    a = (s32)((u32)arg0->unk3A * arg0->unk37 * arg0->unk34) >> 6;
    b = (s32)((u32)arg0->unk20[0xD5] * (u32)arg1->unk34 * arg1->unk60[arg0->unk35].unk5) >> 14;
    if (arg1->unk60[arg0->unk35].unk9 != 0xFF) {
        b = ((u32)b * arg1->unk60[arg0->unk35].unk9 + 1) >> 8;
    }
    return (s16)((u32)a * b >> 15);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_80029E64.s")
#else
// NONMATCHING: -O0 original; the 0x80 bit and both clamp results are spilled to frame slots and reloaded (frame 0x18
// vs none), and every clamp step is a separate `b; nop` tail
u8 func_80029E64(Unk1E411A0_Obj *arg0, Unk1E411A0_Obj *arg1)
{
    s32 bit;
    s32 v;
    s32 r;

    bit = arg1->unk60[arg0->unk35].unk6 & 0x80;
    v = (s32)((f32)((arg1->unk60[arg0->unk35].unk6 & 0x7F) + (s32)(arg1->unk7C * 127.0f)) * arg1->unk80);
    r = (v < 0x80) ? v : 0x7F;
    if (r < 0) {
        r = 0;
    } else {
        r = (v < 0x80) ? v : 0x7F;
    }
    return (u8)(r | bit);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_80029F5C.s")
#else
// NONMATCHING: -O0 original; result kept in a stack slot and reloaded, both branches end in a dead `b; nop` tail
s32 func_80029F5C(Unk1E411A0_Obj *arg0, s32 arg1)
{
    s32 v;

    v = arg0->unk28 - arg1;
    if (v < 0) {
        return 1000;
    }
    return v;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_80029FA0.s")
#else
// NONMATCHING: -O0 original; every value spilled to/reloaded from the frame, redundant dead `b; nop` tails
u8 func_80029FA0(Unk1E411A0_Obj *arg0, Unk1E411A0_Obj *arg1)
{
    s32 v;

    v = (arg1->unk60[arg0->unk35].unk3 + arg0->unk20[0xD4]) - 0x40;
    if (v <= 0) {
        v = 0;
    }
    if (v >= 0x7F) {
        v = 0x7F;
    }
    return v;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_8002A024.s")
#else
// NONMATCHING: -O0 original; both counters live in the frame and reload arg0/arg0->unk36 each iteration
void func_8002A024(Unk1E411A0_Obj *arg0, s32 arg1)
{
    s32 i;
    s32 j;

    j = 0;
    while (func_800E9054(j) == 0) {
        j++;
    }
    for (i = 0; i < arg0->unk36; i++) {
        func_8002A150(arg0, i);
        func_8002A318(arg0, j, i);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_8002A0CC.s")
#else
// NONMATCHING: -O0 original; the loop index lives in the frame and arg0/arg0->unk36 are reloaded each iteration
void func_8002A0CC(Unk1E411A0_Obj *arg0)
{
    s32 i;

    for (i = 0; i < arg0->unk36; i++) {
        arg0->unk60[i].unk33 = 0;
        func_8002A150(arg0, i);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_8002A150.s")
#else
// NONMATCHING: -O0 original; arg0/arg1 stay in the frame and the table base is recomputed and reloaded for every
// single store (and no saved registers)
void func_8002A150(Unk1E411A0_Obj *arg0, s32 arg1)
{
    Unk1E411A0_Elem *e;

    e = &arg0->unk60[arg1];
    e->unk2 = 0;
    e->unk6 = 0;
    e->unk3 = 0x40;
    e->unk5 = 0x7F;
    e->unk4 = 5;
    e->unk8 = 0;
    e->unk0 = 0xC8;
    e->unk14 = 1.0f;
    e->unk10 = 0;
    e->unk9 = 0xFF;
    e->unkA = 0xFF;
    e->unkB = 0;
    e->unk7 = 0;
    e->unk13 = 0;
    e->unk12 = 0;
    e->unk11 = 0;
    e->unk32 = 0;
}
#endif

void func_8002A310(void) {
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_8002A318.s")
#else
// NONMATCHING: -O0 original; arg0..arg2, env and the sound pointer live in the frame and are reloaded for each of
// the 22 byte/short stores (frame 0x20 vs 0x18), and there is no saved register in the original
void func_8002A318(Unk1E411A0_Obj *arg0, s32 arg1, s32 arg2)
{
    Unk1E411A0_Env *env;
    Unk1E411A0_Snd *s;
    Unk1E411A0_Elem *e;

    env = func_800E93AC(arg1);
    e = &arg0->unk60[arg2];
    e->unk33 = arg1;
    e->unk3 = env->unk1;
    e->unk5 = env->unk0;
    e->unk4 = env->unk2;
    e->unk0 = env->unkC;
    if (func_800E9054(arg1) == 0) {
        return;
    }
    s = func_800E9300(arg1, 0);
    e->unk18 = s->unk0;
    e->unk1C = s->unk4;
    e->unk20 = s->unk8;
    e->unk25 = s->unkC;
    e->unk26 = s->unkD;
    e->unk27 = 0;
    e->unk28 = env->unk4;
    e->unk29 = env->unk5;
    e->unk2A = env->unk6;
    e->unk2B = env->unk7;
    e->unk2C = env->unk8;
    e->unk2D = env->unk9;
    e->unk2E = env->unkA;
    e->unk2F = env->unkB;
    e->unk24 = 0;
    e->unk31 = 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_8002A6A4.s")
#else
// NONMATCHING: -O0 original; arg0/arg1 and node live in the frame and are reloaded at each use (frame 0x28 vs 0x18),
// the type is read as `lh` into a frame slot, and the two `b; nop` tails are dead
void func_8002A6A4(Unk1E411A0_Obj *arg0, Unk1E411A0_Obj *arg1)
{
    Unk1E411A0_Node *next;
    Unk1E411A0_Node *node;
    s16 type;

    node = arg0->unk50;
    while (node != NULL) {
        next = node->unk0;
        type = node->unkC;
        if ((type == 0x16 || type == 0x17) && node->unk10 == arg1) {
            arg0->unk78(node->unk14);
            func_80020E74(node);
            if (next != NULL) {
                next->unk8 += node->unk8;
            }
            func_80020E40(node, (u8 *)arg0 + 0x48);
            if (type == 0x16) {
                arg1->unk3B &= 0xFE;
            } else {
                arg1->unk3B &= 0xFD;
            }
            if (arg1->unk3B == 0) {
                return;
            }
        }
        node = next;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_8002A7E0.s")
#else
// NONMATCHING: -O0 original; args and the sound pointer are spilled to the frame and reloaded, frame 0x20 (vs 0x18),
// empty delay slots and a dead `b; nop` tail; the unk0 store comes after the unkC store in the original
void func_8002A7E0(Unk1E411A0_Arg *arg0, f32 arg1)
{
    Unk1E411A0_Sound *obj;

    if (arg0->unk8 == NULL) {
        return;
    }
    obj = func_80021794();
    if (obj == NULL) {
        return;
    }
    obj->unk4 = D_800411F4->unk1C + arg0->unk8->unk88;
    obj->unk8 = 0x13;
    obj->unkC.f = arg1;
    obj->unk0 = 0;
    func_8002B684(arg0->unk8, 3, obj);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_8002A890.s")
#else
// NONMATCHING: -O0 original; args and the sound pointer are spilled to the frame and reloaded, frame 0x20 (vs 0x18),
// empty delay slots and a dead `b; nop` tail; the unk0 store comes after the unkC store in the original
void func_8002A890(Unk1E411A0_Arg *arg0, u8 arg1)
{
    Unk1E411A0_Sound *obj;

    if (arg0->unk8 == NULL) {
        return;
    }
    obj = func_80021794();
    if (obj == NULL) {
        return;
    }
    obj->unk4 = D_800411F4->unk1C + arg0->unk8->unk88;
    obj->unk8 = 0x12;
    obj->unkC.i = arg1;
    obj->unk0 = 0;
    func_8002B684(arg0->unk8, 3, obj);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_8002A940.s")
#else
// NONMATCHING: -O0 original; the table pointer is spilled and reloaded, D_800411F4 reloaded twice, dead `b; nop` tails
void *func_8002A940(s16 arg0)
{
    if (D_800411F4->unk30->unk4 == func_800272B0) {
        return D_800411F4->unk34[arg0].unk20;
    }
    return NULL;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_8002A9B8.s")
#else
// NONMATCHING: -O0 original; the table pointer is spilled and reloaded, D_800411F4 reloaded twice, dead `b; nop` tails
void *func_8002A9B8(s16 arg0)
{
    if (D_800411F4->unk30->unk4 == func_800272B0) {
        return D_800411F4->unk34[arg0].unk44;
    }
    return NULL;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_8002AA30.s")
#else
// NONMATCHING: -O0 original; argument spills/reloads in the frame and the unfilled jal delay slot / dead `b; nop` tail
void func_8002AA30(void *arg0, s16 arg1, void *arg2)
{
    func_80027AF0(arg0, arg1, arg2);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E411A0/func_8002AA74.s")
#else
// NONMATCHING: -O0 original; args spilled to the frame and reloaded, D_800411F4's unk40 converted to float in the
// frame, empty delay slots and dead `b; nop` tails
void func_8002AA74(Unk1E411A0_Pitch *arg0, s16 arg1, s32 *arg2)
{
    f32 f;

    if (arg1 == 8) {
        f = (f32)*arg2;
        arg0->unk2 = (s16)(f * D_80041D30);
    } else if (arg1 == 9) {
        arg0->unk0 = *arg2;
    }
    func_80028C04(&arg0->unk0, (f32)D_800411F4->unk40);
}
#endif
