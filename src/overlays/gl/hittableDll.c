#include "common.h"
#include "core2/1ECE0B0.h"

typedef struct {
    u16 a : 4;
    u16 b : 2;
    u16 c : 3;
    u16 d : 2;
    u16 e : 3;
    u16 f : 2;
} HittableBits;

typedef struct {
    u16 unk0;
    HittableBits unk2;
    HittableBits unk4[32];
} HittableEntry;

extern HittableEntry D_80800530_glhittableDll[];

s16 *func_800D8F40(void);
void func_800EB2DC(Unk80132ED0 *, Unk80132ED0 *, s32);
s32 func_800F52B8(s32);
s32 glhittableDll_entrypoint_4(Unk80132ED0 *, Unk80132ED0 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/hittableDll/glhittableDll_entrypoint_0.s")
#else
// NONMATCHING: identical ops/offsets/constants/extents; IDO here folds the j==0 index (lhu 0(a0) vs sll+addu on zero) and swaps register roles (a0 vs v1)
void glhittableDll_entrypoint_0(void)
{
    s16 *out;
    s32 i;
    s32 j;
    s32 found;

    out = func_800D8F40();
    for (i = 0; i != 0x398; i++) {
        out[i] = -1;
        found = 0;
        j = 0;
        do {
            if (D_80800530_glhittableDll[j].unk0 == i) {
                out[i] = j;
                found = 1;
            }
            j++;
        } while (j < 0x99 && !found);
    }
}
#endif

s32 glhittableDll_entrypoint_1(Unk80132ED0 *arg0, Unk80132ED0 *arg1)
{
    s32 r;

    r = glhittableDll_entrypoint_4(arg0, arg1);
    if (r == -1) {
        return 0;
    }
    if (r == -2) {
        return 1;
    }
    func_800EB2DC(arg1, arg0, r);
    func_800EB2DC(arg0, arg1, r);
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/hittableDll/glhittableDll_entrypoint_2.s")
#else
// NONMATCHING: result computed in v1 in the original (v0 here) so the second sltu needs no trailing move v0,v1; otherwise same addiu/sltu/beqz ops
s32 glhittableDll_entrypoint_2(s32 arg0)
{
    return ((u32)(arg0 + 1) != 0) && ((u32)(arg0 + 2) != 0);
}
#endif

s32 glhittableDll_entrypoint_3(Unk80132ED0 *arg0, Unk80132ED0 *arg1, s32 arg2)
{
    if (arg2 == -1) {
        return 0;
    }
    if (arg2 == -2) {
        return 1;
    }
    func_800EB2DC(arg1, arg0, arg2);
    func_800EB2DC(arg0, arg1, arg2);
    return 1;
}

typedef struct {
    s32 (*fn)(Unk80132ED0 *, Unk80132ED0 *);
    s32 val;
} HittableCheck;

extern HittableCheck D_80802DD4_glhittableDll[];

s32 glhittableDll_entrypoint_4(Unk80132ED0 *arg0, Unk80132ED0 *arg1)
{
    s32 pad;
    s32 idx;
    s32 i;
    HittableEntry *e;
    s32 bits;

    idx = func_800D8F40()[arg1->unk24_22];
    if (idx == -1) {
        return -1;
    }
    e = &D_80800530_glhittableDll[idx];
    for (i = 0; i != 32; i++) {
        bits = *(u16 *)&e->unk4[i] | *(u16 *)&e->unk2;
        if (bits) {
            if (D_80802DD4_glhittableDll[i].fn(arg0, arg1) == D_80802DD4_glhittableDll[i].val) {
                return (idx << 16) | (u16)i;
            }
        }
    }
    return -2;
}

s32 glhittableDll_entrypoint_5(s32 arg0)
{
    HittableEntry *e = &D_80800530_glhittableDll[(u16)(arg0 >> 16)];

    return e->unk4[(u16)arg0].a | e->unk2.a;
}

s32 glhittableDll_entrypoint_6(s32 arg0)
{
    HittableEntry *e = &D_80800530_glhittableDll[(u16)(arg0 >> 16)];

    return e->unk4[(u16)arg0].b | e->unk2.b;
}

s32 glhittableDll_entrypoint_7(s32 arg0)
{
    HittableEntry *e = &D_80800530_glhittableDll[(u16)(arg0 >> 16)];

    return e->unk4[(u16)arg0].c | e->unk2.c;
}

s32 glhittableDll_entrypoint_8(s32 arg0)
{
    HittableEntry *e = &D_80800530_glhittableDll[(u16)(arg0 >> 16)];

    return e->unk4[(u16)arg0].d | e->unk2.d;
}

s32 glhittableDll_entrypoint_9(s32 arg0)
{
    HittableEntry *e = &D_80800530_glhittableDll[(u16)(arg0 >> 16)];

    return e->unk4[(u16)arg0].e | e->unk2.e;
}

s32 glhittableDll_entrypoint_10(s32 arg0)
{
    HittableEntry *e = &D_80800530_glhittableDll[(u16)(arg0 >> 16)];

    return e->unk4[(u16)arg0].f | e->unk2.f;
}

s32 func_80800444_glhittableDll(Unk80132ED0 *arg0)
{
    s32 t;

    if (arg0 != NULL) {
        if (arg0->unk24_22 == 0) {
            t = arg0->unk18_5;
            if (func_800F52B8(t) == 6) {
                return -1;
            }
            if (character_includedInTransformMask(t, 0x42000)) {
                return -1;
            }
        }
        return arg0->unk24_22;
    }
    return -1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/hittableDll/func_808004D8_glhittableDll.s")
#else
// NONMATCHING: same loads/offsets/shift/jal; original branches on the shifted value with bnez + a separate lhu/srl into a0, here beqzl and one lhu (schedule + register choice)
s32 func_808004D8_glhittableDll(Unk80132ED0 *arg0)
{
    Unk80132ED0 *a;
    u16 v;

    a = arg0;
    if (a == NULL) {
        return 6;
    }
    if (a->unk24_22 != 0) {
        return 0;
    }
    v = *(u16 *)((u8 *)a + 0x1A);
    return func_800F52B8((u32)v >> 5);
}
#endif
