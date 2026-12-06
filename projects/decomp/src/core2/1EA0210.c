#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Ds2Entry;

typedef struct {
    Ds2Entry entries[8];
    Ds2Entry *unk80;
    s32 unk84;
} Ds2Table;

extern Ds2Table D_8012AA40;
extern s32 D_8012AAC4;

void ml_vec3f_copy(f32 *dst, f32 *src);
s32 func_800C696C(f32 *a0, f32 a1, f32 a2, s32 a3, f32 *out);
void func_800C6A28(s32 a0, s32 a1, s32 a2, s32 a3);
s32 func_800C6A7C(s32 a0, s32 a1, s32 a2, s32 a3);

f32 func_800C6920(s32 a0, f32 a1, f32 a2, s32 a3)
{
    f32 out;

    if (!func_800C696C((f32 *)a0, a1, a2, a3, &out)) {
        out = 100.0f;
    }
    return out;
}

s32 func_800C696C(f32 *a0, f32 a1, f32 a2, s32 a3, f32 *out)
{
    f32 v1[3];
    f32 v2[3];
    f32 v3[3];

    ml_vec3f_copy(v1, a0);
    v1[1] += a1;
    ml_vec3f_copy(v2, a0);
    v2[1] += a2;
    if (func_800C6A7C((s32)v1, (s32)v2, (s32)v3, a3)) {
        *out = v2[1];
        return 1;
    }
    return 0;
}

s32 func_800C69FC()
{
    return D_8012AAC4;
}

void func_800C6A08(s32 a0, s32 a1, s32 a2)
{
    func_800C6A28(a0, a1, a2, 0);
}

void func_800C6A28(s32 a0, s32 a1, s32 a2, s32 a3)
{
    D_8012AA40.unk80->unk0 = a0;
    D_8012AA40.unk80->unk4 = a1;
    D_8012AA40.unk80->unk8 = a2;
    D_8012AA40.unk80->unkC = a3;
    D_8012AA40.unk80++;
}

void func_800C6A60(void) {
}

void func_800C6A68(void)
{
    D_8012AA40.unk80 = D_8012AA40.entries;
    D_8012AA40.unk84 = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA0210/func_800C6A7C.s")
#else
// NONMATCHING: register allocation only (original keeps ret in s7 and a0-a3 in s3-s6; this gives ret s3, args s4-s7)
s32 func_800C6A7C(s32 a0, s32 a1, s32 a2, s32 a3)
{
    Ds2Entry *p;
    s32 res;
    s32 ret;

    ret = 0;
    D_8012AA40.unk84 = 0;
    for (p = D_8012AA40.entries; p < D_8012AA40.unk80; p++) {
        if (p->unk0 == 0) {
            continue;
        }
        res = ((s32 (*)(s32, s32, s32, s32))p->unk0)(a0, a1, a2, a3);
        if (res != 0) {
            if (p->unkC != 0) {
                D_8012AA40.unk84 = ((s32 (*)(void))p->unkC)();
            } else {
                D_8012AA40.unk84 = 0;
            }
        }
        if (res != 0) {
            ret = res;
            continue;
        }
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA0210/func_800C6B78.s")
#else
// NONMATCHING: register allocation only (original: a0/a1/a3 in s3/s4/s5 and ret in s8; this: args in s6/s7/s8, ret in s5)
s32 func_800C6B78(f32 *a0, f32 *a1, f32 a2, s32 a3, s32 a4, s32 a5)
{
    Ds2Entry *p;
    s32 res;
    s32 ret;

    ret = 0;
    D_8012AA40.unk84 = 0;
    for (p = D_8012AA40.entries; p < D_8012AA40.unk80; p++) {
        if (p->unk4 == 0) {
            continue;
        }
        res = ((s32 (*)(f32 *, f32 *, f32, s32, s32, s32))p->unk4)(a0, a1, a2, a3, a4, a5);
        if (res != 0) {
            if (p->unkC != 0) {
                D_8012AA40.unk84 = ((s32 (*)(void))p->unkC)();
            } else {
                D_8012AA40.unk84 = 0;
            }
        }
        if (res != 0) {
            ret = res;
            continue;
        }
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA0210/func_800C6C94.s")
#else
// NONMATCHING: register allocation only (original: a0/a2/a3 in s3/s4/s5 and ret in s6; this: ret in s3, args in s4/s5/s6)
s32 func_800C6C94(f32 *a0, f32 a1, f32 *a2, s32 a3)
{
    Ds2Entry *p;
    s32 res;
    s32 ret;

    ret = 0;
    D_8012AA40.unk84 = 0;
    for (p = D_8012AA40.entries; p < D_8012AA40.unk80; p++) {
        if (p->unk8 == 0) {
            continue;
        }
        res = ((s32 (*)(f32 *, f32, f32 *, s32))p->unk8)(a0, a1, a2, a3);
        if (res != 0) {
            if (p->unkC != 0) {
                D_8012AA40.unk84 = ((s32 (*)(void))p->unkC)();
            } else {
                D_8012AA40.unk84 = 0;
            }
        }
        if (res != 0) {
            ret = res;
            continue;
        }
    }
    return ret;
}
#endif
