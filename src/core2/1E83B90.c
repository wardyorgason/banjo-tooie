#include "common.h"

typedef struct Unk8012798C {
    /* 0x0 */ struct Unk8012798C *unk0;
    /* 0x4 */ struct Unk8012798C *unk4;
    /* 0x8 */ s32 unk8;
    /* 0xC */ s32 unkC;
} Unk8012798C;

extern void *heap_alloc(s32 size);
extern void heap_free(void *mem);
extern void *defrag(void *mem);
extern s32 func_8001211C(void);
extern void ml_vec3f_copy(f32 dst[3], f32 src[3]);
extern void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
extern f32 D_80127938[];
extern f32 D_80127968[];
extern f32 D_80125610;
extern f32 ml_vec3f_magnitude_sq(f32 *);
extern f32 ml_vec3f_distance_sq(f32 *, f32 *);
extern void ml_vec3f_cross_product(f32 *, f32 *, f32 *);
extern f32 sqrtf(f32);
extern void ml_vec3s_to_vec3f(f32 *, s16 *);
extern void func_80019CD4(void);
extern void func_8001980C(f32 *, f32 *, f32, f32 *);
extern void func_800193C4(f32 *, f32 *);
extern void func_80019750(f32 *, f32 *, f32, f32 *);
extern void func_80019224(f32 *, f32 *);
extern s32 func_800AB0BC(void *, void *, f32 *, f32 *, f32 *, s32);
extern s32 func_800AC978(void *, void *, f32 *, f32, f32 *, s32);
extern void ml_vec3f_assign_value(f32 *, f32, f32, f32);
extern f32 D_8012795C[];
extern void ml_vec3f_normalizeMagnitude(f32 *);
extern s32 func_800AC638(void *, void *, f32 *, f32 *, f32, f32 *, s32, s32);
extern Unk8012798C *D_8012798C;

void func_800AA2A0(s16 *arg0, s32 *arg1, f32 *arg2) {
    s32 i;

    if (arg0[9] == 0) {
        arg1[2] = 0;
        arg1[1] = 0;
        arg1[0] = 0;
        return;
    }
    for (i = 0; i < 3; i++) {
        if (arg2[i] >= 0.0f) {
            arg1[i] = (s32)arg2[i] / arg0[9];
        } else {
            arg1[i] = (s32)arg2[i] / arg0[9] - 1;
        }
        if (arg1[i] < arg0[i]) {
            arg1[i] = arg0[i];
        }
        if (arg0[i + 3] < arg1[i]) {
            arg1[i] = arg0[i + 3];
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800AA3B4.s")
#else
// NONMATCHING: saved-register assignment and instruction scheduling only
void func_800AA3B4(u16 *arg0, u8 *arg1) {
    u8 *src;
    f32 *dst;
    f32 *tbl;

    if (arg0 != NULL) {
        tbl = D_80127938;
        dst = D_80127938;
        arg1 += 0x18;
        do {
            src = arg1 + (*arg0 << 4);
            ml_vec3s_to_vec3f(dst, (s16 *)src);
            arg0++;
            dst += 3;
            tbl[9] = (f32)(u32)src[0xC];
            tbl[10] = (f32)(u32)src[0xD];
            tbl[11] = (f32)(u32)src[0xE];
            tbl[12] = (f32)(u32)src[0xF];
            tbl += 4;
        } while (tbl != D_80127968);
    }
}
#endif

typedef struct {
    /* 0x00 */ s16 lo[3];
    /* 0x06 */ s16 hi[3];
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ s16 div;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 data[1];
} UnkAA7FC;

typedef struct {
    /* 0x000 */ s32 *entries[100];
    /* 0x190 */ s32 **cursor;
} UnkAA7FCList;

extern UnkAA7FCList D_801277A0;
extern s32 D_80127930;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800AA4D4.s")
#else
// NONMATCHING: frame 8 bytes smaller (A/B locals 8 lower), t1/t2 register swap, lui scheduling
void func_800AA4D4(UnkAA7FC *arg0, f32 *arg1, f32 *arg2, UnkAA7FCList **arg3, s32 ***arg4) {
    s32 B[3];
    s32 A[3];
    s32 k;
    s32 x;
    s32 y;
    s32 z;

    if (arg0->div == 0) {
        D_801277A0.cursor = D_801277A0.entries;
        *D_801277A0.cursor++ = (s32 *)((u8 *)arg0 + 0x18);
        *arg3 = &D_801277A0;
        *arg4 = D_801277A0.cursor;
        return;
    }
    for (k = 0; k < 3; k++) {
        if (arg1[k] >= 0.0f) {
            B[k] = (s32)arg1[k] / arg0->div;
        } else {
            B[k] = (s32)arg1[k] / arg0->div - 1;
        }
        if (arg2[k] >= 0.0f) {
            A[k] = (s32)arg2[k] / arg0->div;
        } else {
            A[k] = (s32)arg2[k] / arg0->div - 1;
        }
        if (B[k] < arg0->lo[k]) {
            B[k] = arg0->lo[k];
        }
        if (arg0->hi[k] < B[k]) {
            B[k] = arg0->hi[k];
        }
        if (A[k] < arg0->lo[k]) {
            A[k] = arg0->lo[k];
        }
        if (arg0->hi[k] < A[k]) {
            A[k] = arg0->hi[k];
        }
        B[k] = B[k] - arg0->lo[k];
        A[k] = A[k] - arg0->lo[k];
    }
    D_801277A0.cursor = D_801277A0.entries;
    for (z = B[2]; z <= A[2]; z++) {
        for (y = B[1]; y <= A[1]; y++) {
            for (x = B[0]; x <= A[0]; x++) {
                if ((u32)D_801277A0.cursor < (u32)&D_80127930) {
                    *D_801277A0.cursor++ = (s32 *)(arg0->unkE * z * 4 + (u8 *)arg0 + x * 4 + y * arg0->unkC * 4 + 0x18);
                }
            }
        }
    }
    *arg3 = &D_801277A0;
    *arg4 = D_801277A0.cursor;
}
#endif


#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800AA7FC.s")
#else
// NONMATCHING: frame 8 bytes smaller (A/B locals 8 lower), t1/t2 register swap, lui scheduling
void func_800AA7FC(UnkAA7FC *arg0, s32 *arg1, s32 *arg2, UnkAA7FCList **arg3, s32 ***arg4) {
    s32 B[3];
    s32 A[3];
    s32 k;
    s32 x;
    s32 y;
    s32 z;

    if (arg0->div == 0) {
        D_801277A0.cursor = D_801277A0.entries;
        *D_801277A0.cursor++ = (s32 *)((u8 *)arg0 + 0x18);
        *arg3 = &D_801277A0;
        *arg4 = D_801277A0.cursor;
        return;
    }
    for (k = 0; k < 3; k++) {
        if (arg1[k] >= 0) {
            B[k] = arg1[k] / arg0->div;
        } else {
            B[k] = arg1[k] / arg0->div - 1;
        }
        if (arg2[k] >= 0) {
            A[k] = arg2[k] / arg0->div;
        } else {
            A[k] = arg2[k] / arg0->div - 1;
        }
        if (B[k] < arg0->lo[k]) {
            B[k] = arg0->lo[k];
        }
        if (arg0->hi[k] < B[k]) {
            B[k] = arg0->hi[k];
        }
        if (A[k] < arg0->lo[k]) {
            A[k] = arg0->lo[k];
        }
        if (arg0->hi[k] < A[k]) {
            A[k] = arg0->hi[k];
        }
        B[k] = B[k] - arg0->lo[k];
        A[k] = A[k] - arg0->lo[k];
    }
    D_801277A0.cursor = D_801277A0.entries;
    for (z = B[2]; z <= A[2]; z++) {
        for (y = B[1]; y <= A[1]; y++) {
            for (x = B[0]; x <= A[0]; x++) {
                if ((u32)D_801277A0.cursor < (u32)&D_80127930) {
                    *D_801277A0.cursor++ = (s32 *)(arg0->unkE * z * 4 + (u8 *)arg0 + x * 4 + y * arg0->unkC * 4 + 0x18);
                }
            }
        }
    }
    *arg3 = &D_801277A0;
    *arg4 = D_801277A0.cursor;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800AAAE0.s")
#else
// NONMATCHING: the 3-iteration loop is unrolled differently (ours 5x, original once with addiu a1,a1,16); register numbers and sb offsets 0/1/2/-1 vs 0/1/2/3 only
void func_800AAAE0(u8 *arg0) {
    f32 *src;

    src = D_80127938;
    do {
        arg0[0] = (u8)(u32)src[9];
        arg0[1] = (u8)(u32)src[10];
        arg0[2] = (u8)(u32)src[11];
        arg0[3] = (u8)(u32)src[12];
        src += 4;
        arg0 += 4;
    } while (src != D_80127968);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800AAD28.s")
#else
// NONMATCHING: instruction scheduling only (%lo addiu order for the two symbols)
void func_800AAD28(f32 *arg0) {
    f32 *src;
    f32 *dst;

    src = D_80127938;
    dst = arg0;
    do {
        ml_vec3f_copy(dst, src);
        src += 3;
        dst += 3;
    } while (src != D_8012795C);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800AAD80.s")
#else
// NONMATCHING: register allocation only (loop pointer $v0 vs $a2)
typedef struct UnkAD80 {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 unk8;
} UnkAD80;

s32 func_800AAD80(u8 *arg0) {
    UnkAD80 *p;
    UnkAD80 *end;
    s32 count;

    count = 0;
    p = (UnkAD80 *)(arg0 + (*(u16 *)(arg0 + 0x10) << 2) + 0x18);
    end = (UnkAD80 *)((u8 *)p + *(u16 *)(arg0 + 0x14) * 0xC);
    while (p < end) {
        if (p->unk8 & 0x20020) {
            count++;
        }
        p++;
    }
    return count;
}
#endif

u16 func_800AADE4(void *arg0) {
    return *(u16 *)((u8 *)arg0 + 0x14);
}

s32 func_800AADEC(f32 *arg0, f32 *arg1, f32 *arg2, f32 arg3) {
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];
    f32 mag;
    f32 inv;

    ml_getdiff_vec3f(sp3C, arg1, arg0);
    mag = ml_vec3f_magnitude_sq(sp3C);
    if (mag < D_80125610) {
        return ml_vec3f_distance_sq(arg0, arg2) < arg3;
    }
    inv = 1.0f / sqrtf(mag);
    sp3C[0] = sp3C[0] * inv;
    sp3C[1] = sp3C[1] * inv;
    sp3C[2] = sp3C[2] * inv;
    ml_getdiff_vec3f(sp30, arg2, arg0);
    ml_vec3f_cross_product(sp24, sp30, sp3C);
    return ml_vec3f_magnitude_sq(sp24) < arg3;
}

s32 func_800AAEF4(f32 *arg0, f32 arg1, f32 *arg2, f32 *arg3) {
    f32 sp3C[3];
    f32 sp34[2];
    f32 r;
    f32 d;

    r = arg1 * arg1;
    if (!func_800AADEC(arg2, arg3, arg0, r)) {
        return 0;
    }
    ml_vec3f_assign_value(sp3C, (arg2[0] + arg3[0]) * 0.5f, (arg2[1] + arg3[1]) * 0.5f, (arg2[2] + arg3[2]) * 0.5f);
    sp34[0] = ml_vec3f_distance_sq(sp3C, arg0);
    d = ml_vec3f_distance_sq(sp3C, arg2);
    if (d + r + (r + r) * d <= sp34[0]) {
        return 0;
    }
    return 1;
}

void func_800AAFEC(f32 *arg0, f32 *arg1, s32 *arg2, s32 *arg3, f32 *arg4) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (arg0[i] < arg1[i]) {
            arg2[i] = arg0[i];
            arg3[i] = arg1[i];
        } else {
            arg2[i] = arg1[i];
            arg3[i] = arg0[i];
        }
        arg2[i] = arg2[i] - 1;
        arg3[i] = arg3[i] + 1;
    }
    ml_getdiff_vec3f(arg4, arg1, arg0);
}

typedef struct {
    /* 0x0 */ u16 idx[3];
    /* 0x6 */ u16 pad6;
    /* 0x8 */ u32 flags;
} UnkAB0BCTri;

typedef struct {
    /* 0x0 */ u16 start;
    /* 0x2 */ u16 count;
} UnkAB0BCCell;

extern f32 D_80125614;
extern f32 D_80125618;
extern f32 mlAbsF(f32);
extern f32 ml_vec3f_dot_product(f32 *, f32 *);
extern void func_800AA3B4(u16 *, u8 *);
extern void func_800AA7FC(UnkAA7FC *, s32 *, s32 *, UnkAA7FCList **, s32 ***);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800AB0BC.s")
#else
// NONMATCHING: register allocation ($f24 eps spilled), stack slot offsets, constant reloads on the continue paths, scheduling
s32 func_800AB0BC(void *arg0, void *arg1, f32 *arg2, f32 *arg3, f32 *arg4, s32 arg5) {
    UnkAA7FCList *list;
    UnkAB0BCCell **end;
    UnkAB0BCCell **it;
    UnkAB0BCTri *tri;
    UnkAB0BCTri *triEnd;
    UnkAB0BCCell *cell;
    u16 *r;
    s32 lo[3];
    s32 hi[3];
    f32 dir[3];
    f32 v[3][3];
    f32 e1[3];
    f32 e2[3];
    f32 n[3];
    f32 hit[3];
    f32 d0[3];
    f32 d1[3];
    f32 a[3];
    f32 b[3];
    f32 rad;
    f32 da;
    f32 db;
    f32 fn;
    f32 den;
    f32 t;
    f32 s;
    f32 f14;
    f32 f1;
    f32 big;
    f32 eps;
    u8 *verts;
    s16 *p0;
    s16 *p1;
    s16 *p2;
    s32 x0;
    s32 x1;
    s32 x2;
    s32 i;
    s32 k;
    s32 k2;

    r = NULL;
    rad = (f32)(u32) * (u16 *)((u8 *)arg1 + 0x14);
    func_800AAFEC(arg2, arg3, lo, hi, dir);
    for (i = 0; i < 3; i++) {
        if ((f32)hi[i] <= -rad || rad <= (f32)lo[i]) {
            return 0;
        }
    }
    func_800AA7FC((UnkAA7FC *)arg0, lo, hi, &list, (s32 ***)&end);
    big = D_80125614;
    eps = D_80125618;
    for (it = (UnkAB0BCCell **)list; it < end; it++) {
        cell = *it;
        tri = (UnkAB0BCTri *)((u8 *)arg0 + cell->start * 12 + ((UnkAA7FC *)arg0)->unk10 * 4 + 0x18);
        triEnd = tri + cell->count;
        for (; tri < triEnd; tri++) {
            if (tri->flags & arg5) {
                continue;
            }
            verts = (u8 *)arg1 + 0x18;
            p0 = (s16 *)(verts + (tri->idx[0] << 4));
            p1 = (s16 *)(verts + (tri->idx[1] << 4));
            p2 = (s16 *)(verts + (tri->idx[2] << 4));
            x0 = p0[0];
            x1 = p1[0];
            x2 = p2[0];
            if (x0 < lo[0] && x1 < lo[0] && x2 < lo[0]) {
                continue;
            }
            if (hi[0] < x0 && hi[0] < x1 && hi[0] < x2) {
                continue;
            }
            v[0][0] = x0;
            v[1][0] = x1;
            v[2][0] = x2;
            x0 = p0[1];
            x1 = p1[1];
            x2 = p2[1];
            if (x0 < lo[1] && x1 < lo[1] && x2 < lo[1]) {
                continue;
            }
            if (hi[1] < x0 && hi[1] < x1 && hi[1] < x2) {
                continue;
            }
            v[0][1] = x0;
            v[1][1] = x1;
            v[2][1] = x2;
            x0 = p0[2];
            x1 = p1[2];
            x2 = p2[2];
            if (x0 < lo[2] && x1 < lo[2] && x2 < lo[2]) {
                continue;
            }
            if (hi[2] < x0 && hi[2] < x1 && hi[2] < x2) {
                continue;
            }
            v[0][2] = x0;
            v[1][2] = x1;
            v[2][2] = x2;
            ml_getdiff_vec3f(e1, v[1], v[0]);
            ml_getdiff_vec3f(e2, v[2], v[0]);
            ml_vec3f_cross_product(n, e1, e2);
            if (big < mlAbsF(n[0]) || big < mlAbsF(n[1]) || big < mlAbsF(n[2])) {
                n[0] = n[0] * eps;
                n[1] = n[1] * eps;
                n[2] = n[2] * eps;
            }
            ml_getdiff_vec3f(d0, arg2, v[0]);
            ml_getdiff_vec3f(d1, arg3, v[0]);
            da = ml_vec3f_dot_product(d0, n);
            db = ml_vec3f_dot_product(d1, n);
            if (0.0f <= da && 0.0f <= db) {
                continue;
            }
            if (da <= 0.0f && db <= 0.0f) {
                continue;
            }
            if (tri->flags & 0x10000) {
                if (da < 0.0f) {
                    n[0] = -n[0];
                    n[1] = -n[1];
                    n[2] = -n[2];
                }
            }
            fn = -ml_vec3f_dot_product(v[0], n);
            da = ml_vec3f_dot_product(n, dir);
            if (0.0f <= da) {
                continue;
            }
            t = -(ml_vec3f_dot_product(n, arg2) + fn) / da;
            if (t <= 0.0f) {
                continue;
            }
            if (1.0f <= t) {
                continue;
            }
            ml_vec3f_assign_value(hit, dir[0] * t + arg2[0], dir[1] * t + arg2[1], dir[2] * t + arg2[2]);
            f1 = mlAbsF(n[0]);
            i = 1;
            if (mlAbsF(n[1]) < f1) {
                i = 0;
            }
            f1 = mlAbsF(n[2]);
            if (mlAbsF(n[i]) < f1) {
                i = 2;
            }
            k = (i + 1) % 3;
            k2 = (i + 2) % 3;
            ml_vec3f_assign_value(a, hit[k] - v[0][k], e1[k], e2[k]);
            ml_vec3f_assign_value(b, hit[k2] - v[0][k2], e1[k2], e2[k2]);
            f14 = 1.0f / (a[1] * b[2] - a[2] * b[1]);
            s = (a[0] * b[2] - a[2] * b[0]) * f14;
            if (s < 0.0f || 1.0f < s) {
                continue;
            }
            t = (a[1] * b[0] - a[0] * b[1]) * f14;
            if (t < 0.0f || 1.0f < t || 1.0f < s + t) {
                continue;
            }
            ml_vec3f_copy(arg3, hit);
            r = (u16 *)tri;
            ml_vec3f_copy(arg4, n);
            func_800AAFEC(arg2, arg3, lo, hi, dir);
        }
    }
    if (r != NULL) {
        ml_vec3f_normalizeMagnitude(arg4);
    }
    func_800AA3B4(r, (u8 *)arg1);
    return (s32)r;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800AB868.s")
#else
// NONMATCHING: stack frame size (locals sit 8 bytes lower); otherwise identical
s32 func_800AB868(void *arg0, void *arg1, f32 *arg2, f32 *arg3, f32 arg4, f32 *arg5, f32 *arg6, f32 *arg7, s32 arg8) {
    f32 sp44[3];
    f32 sp38[3];
    s32 ret;
    f32 *p;

    func_80019CD4();
    func_8001980C(arg2, arg3, arg4, NULL);
    func_800193C4(sp44, arg5);
    func_800193C4(sp38, arg6);
    ret = func_800AB0BC(arg0, arg1, sp44, sp38, arg7, arg8);
    if (ret == 0) {
        return 0;
    }
    func_80019CD4();
    func_80019750(arg2, arg3, arg4, NULL);
    func_800193C4(arg6, sp38);
    p = D_80127938;
    do {
        func_80019224(p, p);
        p += 3;
    } while (p != D_8012795C);
    func_80019CD4();
    func_80019750(NULL, arg3, 1.0f, NULL);
    func_80019224(arg7, arg7);
    return ret;
}
#endif

void func_800AB980(void) {
    D_8012798C = heap_alloc(0x484);
    D_8012798C->unk0 = NULL;
    D_8012798C->unk4 = NULL;
    D_8012798C->unkC = 0xF;
    D_8012798C->unk8 = 0x40000000;
}

void func_800AB9D0(void) {
    Unk8012798C *p;
    Unk8012798C *next;

    p = D_8012798C;
    if (p != NULL) {
        do {
            next = p->unk4;
            heap_free(p);
            p = next;
        } while (p != NULL);
    }
    D_8012798C = NULL;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800ABA20.s")
#else
// NONMATCHING: folded `prev` local ($s1 spill and delay slot missing)
void func_800ABA20(void) {
    Unk8012798C *p;
    Unk8012798C *prev;
    Unk8012798C *q;

    p = D_8012798C;
    while (p != NULL) {
        prev = p;
        q = defrag(p);
        if (q != prev) {
            if (q->unk0 != NULL) {
                q->unk0->unk4 = q;
            } else {
                D_8012798C = q;
            }
            if (q->unk4 != NULL) {
                q->unk4->unk0 = q;
            }
        }
        p = q->unk4;
    }
}
#endif

void func_800ABA9C(void) {
    Unk8012798C *p;
    Unk8012798C *next;
    s32 t;

    t = func_8001211C() - 0x28;
    for (p = D_8012798C->unk4; p != NULL && t < p->unk8; p = p->unk4) {
    }
    if (p != NULL) {
        p->unk0->unk4 = NULL;
        while (p != NULL) {
            next = p->unk4;
            heap_free(p);
            p = next;
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800ABB34.s")
#else
// NONMATCHING: register allocation and delay-slot/scheduling only
void func_800ABB34(s32 *arg0, Unk8012798C **arg1) {
    Unk8012798C *v1;
    s32 t;

    t = *arg0 + 0x4C;
    *arg0 = t;
    v1 = *arg1;
    if ((t - (s32)v1 - 0x10) / 0x4C < v1->unkC) {
        return;
    }
    if (v1->unk4 == NULL) {
        (*arg1)->unk4 = heap_alloc(0xEE8);
        (*arg1)->unk4->unk0 = *arg1;
        (*arg1)->unk4->unk4 = NULL;
        (*arg1)->unk4->unkC = 0x32;
    }
    *arg1 = v1->unk4;
    (*arg1)->unk8 = func_8001211C();
    *arg0 = (s32)*arg1 + 0x10;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800ABC0C.s")
#else
// NONMATCHING: register allocation only (IDO picks $v0 for the incremented pointer)
void func_800ABC0C(s32 *arg0, Unk8012798C **arg1) {
    Unk8012798C *v0;
    Unk8012798C *next;
    s32 t;

    t = *arg0 + 0x4C;
    *arg0 = t;
    v0 = *arg1;
    if ((t - (s32)v0 - 0x10) / 0x4C >= v0->unkC) {
        next = v0->unk4;
        *arg1 = next;
        *arg0 = (s32)next + 0x10;
    }
}
#endif

void func_800ABC58(f32 *arg0, f32 *arg1, f32 arg2, f32 *arg3, f32 *arg4) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (arg0[i] < arg1[i]) {
            arg3[i] = arg0[i];
            arg4[i] = arg1[i];
        } else {
            arg3[i] = arg1[i];
            arg4[i] = arg0[i];
        }
        arg3[i] = arg3[i] - arg2;
        arg4[i] = arg4[i] + arg2;
    }
}

typedef struct {
    /* 0x00 */ f32 e1[3];
    /* 0x0C */ f32 e2[3];
    /* 0x18 */ f32 n[3];
    /* 0x24 */ void *tri;
    /* 0x28 */ f32 v[3][3];
} UnkABCE0Node;

typedef struct {
    /* 0x0 */ u16 idx[3];
    /* 0x6 */ u16 pad6;
    /* 0x8 */ u32 flags;
} UnkABCE0Tri;

typedef struct {
    /* 0x0 */ u16 start;
    /* 0x2 */ u16 count;
} UnkABCE0Cell;

extern f32 ml_vec3f_dot_product(f32 *, f32 *);
extern void func_800ABB34(s32 *, Unk8012798C **);
extern void func_800AA4D4(UnkAA7FC *, f32 *, f32 *, UnkAA7FCList **, s32 ***);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800ABCE0.s")
#else
// NONMATCHING: register allocation, frame 8 bytes larger, vertex loop exit bne vs slti
s32 func_800ABCE0(UnkAA7FC *arg0, u8 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 arg5, s32 arg6, void **arg7) {
    UnkAA7FCList *list;
    UnkABCE0Cell **it;
    UnkABCE0Cell **end;
    f32 spC0[3];
    f32 spAC[3];
    f32 spA0[3];
    f32 sp80[3];
    f32 sp74[3];
    Unk8012798C *prev;
    UnkABCE0Node *node;
    UnkABCE0Tri *tri;
    UnkABCE0Tri *triEnd;
    UnkABCE0Cell *cell;
    u16 *ip;
    u8 *verts;
    s32 off;
    f32 scale;
    f32 f;
    s32 i;
    s32 j;
    s32 k;

    func_800ABC58(arg2, arg3, arg5, spAC, spA0);
    scale = *(u16 *)(arg1 + 0x14);
    for (i = 0; i < 3; i++) {
        if (spA0[i] <= -scale || scale <= spAC[i]) {
            return 0;
        }
    }
    func_800AA4D4(arg0, spAC, spA0, &list, (s32 ***)&end);
    node = (UnkABCE0Node *)(D_8012798C + 1);
    prev = D_8012798C;
    it = (UnkABCE0Cell **)list;
    if (it < end) {
        do {
            cell = *it;
            tri = (UnkABCE0Tri *)((u8 *)arg0 + cell->start * 12 + arg0->unk10 * 4 + 0x18);
            triEnd = tri + cell->count;
            for (; tri < triEnd; tri++) {
                if (tri->flags & arg6) {
                    continue;
                }
                verts = arg1 + 0x18;
                ip = tri->idx;
                off = 0;
                do {
                    ml_vec3s_to_vec3f((f32 *)((u8 *)node + 0x28 + off), (s16 *)(verts + (*ip << 4)));
                    off += 12;
                    ip++;
                } while (off < 0x24);
                ml_vec3f_copy(sp80, node->v[0]);
                ml_vec3f_copy(sp74, node->v[0]);
                for (k = 1; k < 3; k++) {
                    for (j = 0; j < 3; j++) {
                        f = node->v[k][j];
                        if (f < sp80[j]) {
                            sp80[j] = f;
                        }
                        if (sp74[j] < f) {
                            sp74[j] = f;
                        }
                    }
                }
                if (spA0[0] < sp80[0] || sp74[0] < spAC[0] || spA0[1] < sp80[1] || sp74[1] < spAC[1] || spA0[2] < sp80[2] || sp74[2] < spAC[2]) {
                    continue;
                }
                ml_getdiff_vec3f(node->e1, node->v[1], node->v[0]);
                ml_getdiff_vec3f(node->e2, node->v[2], node->v[0]);
                ml_vec3f_cross_product(node->n, node->e1, node->e2);
                ml_vec3f_normalizeMagnitude(node->n);
                if (tri->flags & 0x10000) {
                    ml_getdiff_vec3f(spC0, arg2, node->v[0]);
                    if (ml_vec3f_dot_product(spC0, node->n) < 0.0f) {
                        node->n[0] = -node->n[0];
                        node->n[1] = -node->n[1];
                        node->n[2] = -node->n[2];
                    }
                }
                if (0.0f < ml_vec3f_dot_product(node->n, arg4)) {
                    continue;
                }
                node->tri = tri;
                func_800ABB34((s32 *)&node, &prev);
            }
            it++;
        } while (it < end);
    }
    *arg7 = node;
    return (void *)node != (void *)(D_8012798C + 1);
}
#endif

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ void *unk24;
} Unk800AC100Ret;

extern f32 mlAbsF(f32);
extern void ml_vec3f_add(f32 *, f32 *);
extern void ml_vec3f_clear(f32 *);

typedef struct {
    /* 0x00 */ f32 e1[3];
    /* 0x0C */ f32 e2[3];
    /* 0x18 */ f32 n[3];
    /* 0x24 */ void *tri;
    /* 0x28 */ f32 v[3][3];
} UnkAC100Node;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800AC100.s")
#else
// NONMATCHING: register allocation ($f30/$s5 vs $f28/$s6), stack slot offsets, instruction scheduling, multu-by-12 vs shift/sub
Unk800AC100Ret *func_800AC100(Unk800AC100Ret *arg0, f32 *arg1, f32 arg2, f32 *arg3) {
    Unk8012798C *cur;
    UnkAC100Node *node;
    f32 v[3];
    f32 b[3];
    f32 a[3];
    f32 d[3][3];
    f32 w[3][3];
    Unk800AC100Ret *hit;
    f32 lim;
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f14;
    f32 s;
    f32 t;
    f32 r2;
    f32 *p;
    f32 *q;
    f32 *r;
    s32 i;
    s32 k;
    s32 k2;
    s32 off;

    hit = NULL;
    ml_vec3f_clear(arg3);
    cur = D_8012798C;
    node = (UnkAC100Node *)((u8 *)D_8012798C + 0x10);
    lim = arg2 - 0.5f;
    while (node != (UnkAC100Node *)arg0) {
        ml_getdiff_vec3f(d[0], arg1, node->v[0]);
        f0 = ml_vec3f_dot_product(d[0], node->n);
        if (lim <= mlAbsF(f0)) {
            goto next;
        }
        v[0] = arg1[0] - node->n[0] * f0;
        v[1] = arg1[1] - node->n[1] * f0;
        v[2] = arg1[2] - node->n[2] * f0;
        f1 = mlAbsF(node->n[0]);
        i = 1;
        if (mlAbsF(node->n[1]) < f1) {
            i = 0;
        }
        f1 = mlAbsF(node->n[2]);
        if (mlAbsF(node->n[i]) < f1) {
            i = 2;
        }
        k = (i + 1) % 3;
        k2 = (i + 2) % 3;
        ml_vec3f_assign_value(a, v[k] - node->v[0][k], node->e1[k], node->e2[k]);
        ml_vec3f_assign_value(b, v[k2] - node->v[0][k2], node->e1[k2], node->e2[k2]);
        f14 = a[1] * b[2] - a[2] * b[1];
        if (f14 == 0.0f) {
            goto next;
        }
        f0 = 1.0f / f14;
        s = (a[0] * b[2] - a[2] * b[0]) * f0;
        if (0.0f <= s && s <= 1.0f) {
            t = (a[1] * b[0] - a[0] * b[1]) * f0;
            if (0.0f <= t && t <= 1.0f && s + t <= 1.0f) {
                hit = (Unk800AC100Ret *)node;
                ml_vec3f_add(arg3, node->n);
                goto next;
            }
        }
        r2 = arg2 * arg2;
        p = d[0];
        off = 0;
        do {
            ml_getdiff_vec3f(p, arg1, (f32 *)((u8 *)node + off + 0x28));
            if (ml_vec3f_magnitude_sq(p) < r2) {
                hit = (Unk800AC100Ret *)node;
                ml_vec3f_add(arg3, node->n);
                break;
            }
            p += 3;
            off += 12;
        } while (p < d[0] + 9);
        if (p < d[0] + 9) {
            goto next;
        }
        q = w[0];
        r = d[0];
        off = 0;
        i = 0;
        do {
            k = (i + 1) % 3;
            ml_getdiff_vec3f(q, node->v[k], (f32 *)((u8 *)node + off + 0x28));
            f1 = ml_vec3f_magnitude_sq(q);
            ml_vec3f_normalizeMagnitude(q);
            f2 = ml_vec3f_dot_product(q, r);
            if (0.0f <= f2 && f2 * f2 <= f1) {
                v[0] = r[0] - q[0] * f2;
                v[1] = r[1] - q[1] * f2;
                v[2] = r[2] - q[2] * f2;
                if (ml_vec3f_magnitude_sq(v) < r2) {
                    hit = (Unk800AC100Ret *)node;
                    ml_vec3f_add(arg3, node->n);
                    break;
                }
            }
            i++;
            q += 3;
            r += 3;
            off += 12;
        } while (i != 3);
    next:
        func_800ABC0C((s32 *)&node, &cur);
    }
    return hit;
}
#endif

extern Unk800AC100Ret *func_800AC100(Unk800AC100Ret *, f32 *, f32, f32 *);
extern void func_800AA3B4(u16 *, u8 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800AC638.s")
#else
// NONMATCHING: stack slots of local vectors, fp scheduling in loop
s32 func_800AC638(void *arg0, void *arg1, f32 *arg2, f32 *arg3, f32 arg4, f32 *arg5, s32 arg6, s32 arg7) {
    Unk800AC100Ret *spBC;
    f32 spB0[3];
    f32 sp94[3];
    f32 sp88[3];
    f32 sp74[3];
    Unk800AC100Ret *r;
    f32 lo;
    f32 hi;
    f32 t;
    s32 i;

    ml_getdiff_vec3f(sp74, arg3, arg2);
    if (func_800ABCE0(arg0, arg1, arg2, arg3, sp74, arg4 + 0.5f, arg7, (void **)&spBC) == 0) {
        return 0;
    }
    r = func_800AC100(spBC, arg3, arg4, sp88);
    if (r == NULL) {
        return 0;
    }
    ml_vec3f_copy(arg5, sp88);
    ml_getdiff_vec3f(spB0, arg3, arg2);
    ml_vec3f_copy(arg3, arg2);
    lo = 0.0f;
    hi = 1.0f;
    for (i = 0; i < arg6; i++) {
        Unk800AC100Ret *q;
        t = (lo + hi) * 0.5f;
        sp94[0] = spB0[0] * t + arg2[0];
        sp94[1] = spB0[1] * t + arg2[1];
        sp94[2] = spB0[2] * t + arg2[2];
        q = func_800AC100(spBC, sp94, arg4, sp88);
        if (q != NULL) {
            hi = t;
            r = q;
            ml_vec3f_copy(arg5, sp88);
        } else {
            lo = t;
            ml_vec3f_copy(arg3, sp94);
        }
    }
    if (r == NULL) {
        return 0;
    }
    ml_vec3f_normalizeMagnitude(arg5);
    func_800AA3B4(r->unk24, arg1);
    return (s32)r->unk24;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800AC848.s")
#else
// NONMATCHING: frame 8 bytes larger, addiu order of s0/s1 lo
s32 func_800AC848(void *arg0, void *arg1, f32 *arg2, f32 *arg3, f32 arg4, f32 *arg5, f32 *arg6, f32 arg7, f32 *arg8, s32 arg9, s32 arg10) {
    f32 sp4C[3];
    f32 sp40[3];
    s32 ret;
    f32 *p;

    func_80019CD4();
    func_8001980C(arg2, arg3, arg4, 0);
    func_80019224(sp4C, arg5);
    func_80019224(sp40, arg6);
    ret = func_800AC638(arg0, arg1, sp4C, sp40, arg7 / arg4, arg8, arg9, arg10);
    if (ret == 0) {
        return 0;
    }
    func_80019CD4();
    func_80019750(arg2, arg3, arg4, 0);
    func_80019224(arg6, sp40);
    p = D_80127938;
    do {
        func_80019224(p, p);
        p += 3;
    } while (p != D_8012795C);
    func_80019CD4();
    func_80019750(0, arg3, 1.0f, 0);
    func_80019224(arg8, arg8);
    return ret;
}
#endif

extern void ml_vec3f_getNormalized(f32 *, f32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800AC978.s")
#else
// NONMATCHING: arg3 radius kept in $f30 and arg2 spilled instead of s7, frame 456 vs 448, register allocation and scheduling
s32 func_800AC978(void *arg0, void *arg1, f32 *arg2, f32 arg3, f32 *arg4, s32 arg5) {
    UnkAA7FCList *list;
    UnkABCE0Cell **end;
    UnkABCE0Cell **it;
    UnkABCE0Tri *tri;
    UnkABCE0Tri *triEnd;
    UnkABCE0Cell *cell;
    UnkABCE0Tri *r;
    u16 *ip;
    f32 lo[3];
    f32 hi[3];
    f32 vmin[3];
    f32 vmax[3];
    f32 v[3][3];
    f32 vv[3];
    f32 a[3];
    f32 b[3];
    f32 n[3];
    f32 acc[3];
    f32 eq[9];
    f32 d[3][3];
    f32 *p;
    f32 *p2;
    f32 *q;
    f32 *rr;
    u8 *verts;
    f32 scale;
    f32 lim;
    f32 r2;
    f32 f;
    f32 f1;
    f32 f2;
    f32 f14;
    f32 s;
    f32 t;
    s32 i;
    s32 j;
    s32 k;

    f = arg3 + 0.5f;
    for (i = 0; i < 3; i++) {
        lo[i] = arg2[i] - f;
        hi[i] = arg2[i] + f;
    }
    scale = (f32)(u32) * (u16 *)((u8 *)arg1 + 0x14);
    for (i = 0; i < 3; i++) {
        if (hi[i] <= -scale || scale <= lo[i]) {
            return 0;
        }
    }
    r = NULL;
    ml_vec3f_clear(acc);
    func_800AA4D4((UnkAA7FC *)arg0, lo, hi, &list, (s32 ***)&end);
    for (it = (UnkABCE0Cell **)list; it < end; it++) {
        cell = *it;
        tri = (UnkABCE0Tri *)((u8 *)arg0 + cell->start * 12 + ((UnkAA7FC *)arg0)->unk10 * 4 + 0x18);
        triEnd = tri + cell->count;
        for (; tri < triEnd; tri++) {
            if (tri->flags & arg5) {
                continue;
            }
            verts = (u8 *)arg1 + 0x18;
            ip = tri->idx;
            p = v[0];
            do {
                ml_vec3s_to_vec3f(p, (s16 *)(verts + (*ip << 4)));
                p += 3;
                ip++;
            } while (p < v[0] + 9);
            ml_vec3f_copy(vmin, v[0]);
            ml_vec3f_copy(vmax, v[0]);
            for (k = 1; k < 3; k++) {
                for (j = 0; j < 3; j++) {
                    f = v[k][j];
                    if (f < vmin[j]) {
                        vmin[j] = f;
                    }
                    if (vmax[j] < f) {
                        vmax[j] = f;
                    }
                }
            }
            if (hi[0] < vmin[0] || vmax[0] < lo[0] || hi[1] < vmin[1] || vmax[1] < lo[1] || hi[2] < vmin[2] || vmax[2] < lo[2]) {
                continue;
            }
            ml_getdiff_vec3f(eq, v[1], v[0]);
            ml_getdiff_vec3f(eq + 3, v[2], v[0]);
            ml_vec3f_cross_product(n, eq, eq + 3);
            ml_vec3f_normalizeMagnitude(n);
            if (n[0] == 0.0f && n[1] == 0.0f && n[2] == 0.0f) {
                continue;
            }
            lim = arg3 - 0.5f;
            ml_getdiff_vec3f(d[0], arg2, v[0]);
            if (tri->flags & 0x10000) {
                if (ml_vec3f_dot_product(d[0], n) < 0.0f) {
                    n[0] = -n[0];
                    n[1] = -n[1];
                    n[2] = -n[2];
                }
            }
            f = ml_vec3f_dot_product(d[0], n);
            if (lim <= mlAbsF(f)) {
                continue;
            }
            vv[0] = arg2[0] - n[0] * f;
            vv[1] = arg2[1] - n[1] * f;
            vv[2] = arg2[2] - n[2] * f;
            f1 = mlAbsF(n[0]);
            i = 1;
            if (mlAbsF(n[1]) < f1) {
                i = 0;
            }
            f1 = mlAbsF(n[2]);
            if (mlAbsF(n[i]) < f1) {
                i = 2;
            }
            k = (i + 1) % 3;
            ml_vec3f_assign_value(a, vv[k] - v[0][k], eq[k], eq[3 + k]);
            k = (i + 2) % 3;
            ml_vec3f_assign_value(b, vv[k] - v[0][k], eq[k], eq[3 + k]);
            f14 = 1.0f / (a[1] * b[2] - a[2] * b[1]);
            s = (a[0] * b[2] - a[2] * b[0]) * f14;
            if (0.0f <= s && s <= 1.0f) {
                t = (a[1] * b[0] - a[0] * b[1]) * f14;
                if (0.0f <= t && t <= 1.0f && s + t <= 1.0f) {
                    r = tri;
                    ml_vec3f_add(acc, n);
                    continue;
                }
            }
            r2 = arg3 * arg3;
            p = d[0];
            p2 = v[0];
            do {
                ml_getdiff_vec3f(p, arg2, p2);
                if (ml_vec3f_magnitude_sq(p) < r2) {
                    r = tri;
                    ml_vec3f_add(acc, n);
                    break;
                }
                p += 3;
                p2 += 3;
            } while (p < d[0] + 9);
            if (p < d[0] + 9) {
                continue;
            }
            q = eq;
            rr = d[0];
            i = 0;
            do {
                k = (i + 1) % 3;
                ml_getdiff_vec3f(q, v[k], v[i]);
                f1 = ml_vec3f_magnitude_sq(q);
                ml_vec3f_normalizeMagnitude(q);
                f2 = ml_vec3f_dot_product(q, rr);
                if (0.0f <= f2 && f2 * f2 <= f1) {
                    vv[0] = rr[0] - q[0] * f2;
                    vv[1] = rr[1] - q[1] * f2;
                    vv[2] = rr[2] - q[2] * f2;
                    if (ml_vec3f_magnitude_sq(vv) < r2) {
                        r = tri;
                        ml_vec3f_add(acc, n);
                        break;
                    }
                }
                i++;
                q += 3;
                rr += 3;
            } while (i != 3);
        }
    }
    if (r != NULL) {
        ml_vec3f_getNormalized(arg4, acc);
    }
    func_800AA3B4((u16 *)r, (u8 *)arg1);
    return (s32)r;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800AD1AC.s")
#else
// NONMATCHING: stack frame size / local slot offsets only
s32 func_800AD1AC(void *arg0, void *arg1, f32 *arg2, f32 *arg3, f32 arg4, f32 *arg5, f32 arg6, f32 *arg7, s32 arg8) {
    f32 sp3C[3];
    s32 ret;
    f32 *p;

    func_80019CD4();
    func_8001980C(arg2, arg3, arg4, NULL);
    func_80019224(sp3C, arg5);
    ret = func_800AC978(arg0, arg1, sp3C, arg6 / arg4, arg7, arg8);
    if (ret == 0) {
        return 0;
    }
    func_80019CD4();
    func_80019750(arg2, arg3, arg4, NULL);
    func_80019224(arg5, sp3C);
    p = D_80127938;
    do {
        func_80019224(p, p);
        p += 3;
    } while (p != D_8012795C);
    func_80019CD4();
    func_80019750(NULL, arg3, 1.0f, NULL);
    func_80019224(arg7, arg7);
    return ret;
}
#endif

extern void ml_vec3s_to_vec3i(s32 *, s16 *);
extern void ml_getdiff_vec3i(s32 *, s32 *, s32 *);
extern void ml_vec3i_cross_product(f32 *, s32 *, s32 *);
extern s32 ml_vec3i_is_equal(s32 *, s32 *);
extern u8 *func_800B2190(void *);
extern void func_800AA7FC(UnkAA7FC *, s32 *, s32 *, UnkAA7FCList **, s32 ***);

typedef struct {
    /* 0x00 */ s16 e[9];
    /* 0x12 */ s16 pad;
} UnkAD2C8Entry;

typedef struct {
    /* 0x000 */ UnkAD2C8Entry ent[64];
    /* 0x500 */ UnkAD2C8Entry *cursor;
} UnkAD2C8Table;

extern UnkAD2C8Table D_80127990;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800AD2C8.s")
#else
// NONMATCHING: frame 312 vs 296 and stack slots, registers, strength reduction of the output copy loop, reject-branch tail merge
s32 func_800AD2C8(UnkAA7FC *arg0, void *arg1, f32 *arg2, f32 *arg3, f32 *arg4, s16 **arg5, s32 arg6, f32 arg7) {
    UnkAA7FCList *list;
    UnkABCE0Cell **end;
    UnkABCE0Cell **it;
    UnkABCE0Tri *tri;
    UnkABCE0Tri *triEnd;
    UnkABCE0Cell *cell;
    UnkAD2C8Entry *p;
    s32 B[3];
    s32 A[3];
    s32 ivec[3];
    s32 tmin[3];
    s32 tmax[3];
    s32 tv[9];
    s32 d1[3];
    s32 d2[3];
    f32 n[3];
    u8 *verts;
    s16 *w;
    s32 *lo;
    s32 *hi;
    s32 count;
    s32 i;
    s32 j;
    s32 k;

    count = 0;
    for (i = 0; i < 3; i++) {
        B[i] = (s32)(arg2[i] - arg4[i]);
        A[i] = (s32)(arg3[i] - arg4[i]);
        ivec[i] = (s32)arg4[i];
    }
    func_800AA7FC(arg0, B, A, &list, (s32 ***)&end);
    verts = func_800B2190(arg1);
    D_80127990.cursor = D_80127990.ent;
    for (it = (UnkABCE0Cell **)list; it < end; it++) {
        cell = *it;
        tri = (UnkABCE0Tri *)((u8 *)arg0 + cell->start * 12 + arg0->unk10 * 4 + 0x18);
        triEnd = tri + cell->count;
        for (; count < arg6 && tri < triEnd; tri++) {
            if (tri->flags & 0x20020) {
                continue;
            }
            w = (s16 *)(verts + (tri->idx[0] << 4));
            tmax[0] = tmin[0] = w[0];
            tmax[1] = tmin[1] = w[1];
            tmax[2] = tmin[2] = w[2];
            ml_vec3s_to_vec3i(tv, w);
            for (k = 1; k < 3; k++) {
                w = (s16 *)(verts + (tri->idx[k] << 4));
                lo = tmin;
                hi = tmax;
                for (j = 0; j < 3; j++) {
                    if (w[j] < lo[j]) {
                        lo[j] = w[j];
                    }
                    if (hi[j] < w[j]) {
                        hi[j] = w[j];
                    }
                }
                ml_vec3s_to_vec3i(&tv[k * 3], w);
            }
            if (tmax[0] < B[0] || A[0] < tmin[0] || tmax[1] < B[1] || A[1] < tmin[1] || tmax[2] < B[2] || A[2] < tmin[2]) {
                continue;
            }
            for (p = D_80127990.ent; p < D_80127990.cursor; p++) {
                if (p->e[0] == tv[0] && p->e[1] == tv[1] && p->e[2] == tv[2] && p->e[3] == tv[3] && p->e[4] == tv[4] &&
                    p->e[5] == tv[5] && p->e[6] == tv[6] && p->e[7] == tv[7] && p->e[8] == tv[8]) {
                    break;
                }
            }
            if (p != D_80127990.cursor) {
                continue;
            }
            ml_getdiff_vec3i(d1, &tv[3], tv);
            ml_getdiff_vec3i(d2, &tv[6], tv);
            ml_vec3i_cross_product(n, d1, d2);
            if (n[1] <= 0.0f) {
                continue;
            }
            ml_vec3f_normalizeMagnitude(n);
            if (n[1] < arg7) {
                continue;
            }
            if (D_80127990.cursor - D_80127990.ent < 64) {
                D_80127990.cursor->e[0] = tv[0];
                D_80127990.cursor->e[1] = tv[1];
                D_80127990.cursor->e[2] = tv[2];
                D_80127990.cursor->e[3] = tv[3];
                D_80127990.cursor->e[4] = tv[4];
                D_80127990.cursor->e[5] = tv[5];
                D_80127990.cursor->e[6] = tv[6];
                D_80127990.cursor->e[7] = tv[7];
                D_80127990.cursor->e[8] = tv[8];
                D_80127990.cursor++;
            }
            if (count < arg6) {
                for (i = 0; i < 3; i++) {
                    for (j = 0; j < 3; j++) {
                        (*arg5)[i * 3 + j] = ivec[j] + tv[i * 3 + j];
                    }
                }
                *arg5 += 9;
                count++;
            }
        }
    }
    return count;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E83B90/func_800AD894.s")
#else
// NONMATCHING: frame size/stack slot offsets, register allocation, multu-by-12 vs shift/sub, min/max branch scheduling
s32 func_800AD894(UnkAA7FC *arg0, void *arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5, f32 arg6) {
    UnkAA7FCList *list;
    UnkABCE0Cell **end;
    UnkABCE0Cell **it;
    UnkABCE0Tri *tri;
    UnkABCE0Tri *triEnd;
    UnkABCE0Cell *cell;
    s32 B[3];
    s32 A[3];
    s32 mn[3];
    s32 mx[3];
    s32 tmin[3];
    s32 tmax[3];
    s32 v2[3];
    s32 v1[3];
    s32 v0[3];
    s32 d1[3];
    s32 d2[3];
    f32 n[3];
    u8 *verts;
    s16 *vtx;
    s16 *w;
    u16 *ip;
    s32 *dst;
    s32 *lo;
    s32 *hi;
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        B[i] = (s32)(arg2[i] - arg5[i]);
        A[i] = (s32)(arg3[i] - arg5[i]);
    }
    for (i = 0; i < 3; i++) {
        mn[i] = (B[i] < A[i]) ? B[i] : A[i];
    }
    for (i = 0; i < 3; i++) {
        mx[i] = (A[i] < B[i]) ? B[i] : A[i];
    }
    func_800AA7FC(arg0, mn, mx, &list, (s32 ***)&end);
    verts = func_800B2190(arg1);
    it = (UnkABCE0Cell **)list;
    if (it < end) {
        do {
            cell = *it;
            tri = (UnkABCE0Tri *)((u8 *)arg0 + cell->start * 12 + arg0->unk10 * 4 + 0x18);
            triEnd = tri + cell->count;
            for (; tri < triEnd; tri++) {
                vtx = (s16 *)(verts + (tri->idx[0] << 4));
                tmax[0] = tmin[0] = vtx[0];
                tmax[1] = tmin[1] = vtx[1];
                tmax[2] = tmin[2] = vtx[2];
                ml_vec3s_to_vec3i(v0, vtx);
                ip = &tri->idx[1];
                dst = v1;
                do {
                    w = (s16 *)(verts + (*ip << 4));
                    lo = tmin;
                    hi = tmax;
                    for (j = 0; j < 3; j++) {
                        if (w[j] < lo[j]) {
                            lo[j] = w[j];
                        }
                        if (hi[j] < w[j]) {
                            hi[j] = w[j];
                        }
                    }
                    ml_vec3s_to_vec3i(dst, w);
                    dst += 3;
                    ip++;
                } while (dst != tmax);
                if (tmax[0] < mn[0] || mx[0] < tmin[0] || tmax[1] < mn[1] || mx[1] < tmin[1] || tmax[2] < mn[2] || mx[2] < tmin[2]) {
                    continue;
                }
                ml_getdiff_vec3i(d1, v1, v0);
                ml_getdiff_vec3i(d2, v2, v0);
                ml_vec3i_cross_product(n, d1, d2);
                ml_vec3f_normalizeMagnitude(n);
                if (n[1] <= arg6) {
                    if (0.0f < ml_vec3f_dot_product(n, arg4)) {
                        continue;
                    }
                }
                if (ml_vec3i_is_equal(A, v0) && ml_vec3i_is_equal(B, v1)) {
                    return 0;
                }
                if (ml_vec3i_is_equal(A, v1) && ml_vec3i_is_equal(B, v2)) {
                    return 0;
                }
                if (ml_vec3i_is_equal(A, v2) && ml_vec3i_is_equal(B, v0)) {
                    return 0;
                }
            }
            it++;
        } while (it < end);
    }
    return 1;
}
#endif
