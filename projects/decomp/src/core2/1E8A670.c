#include "common.h"

/* ---- prototypes and structs for this unit ---- */
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
} Ds7Model;

typedef struct {
    u8 pad0[0xB];
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 padE[2];
} Ds7Entry;

extern void *defrag(void *mem);
extern void aligned4_memcpy(void *dst, void *src, int length);
extern void osWritebackDCache(void *addr, s32 len);

u8 *func_800B2190(void *arg0);
void func_800B2198(s32 arg0, s32 *arg1, s32 *arg2);
void func_800B21CC(s16 *arg0, f32 *arg1, f32 *arg2);
void func_800B2324(void *arg0, u8 **arg1, u8 **arg2);
s32 func_800B2344(s32 arg0);
f32 func_800B2354(s32 arg0);
void func_800B237C(s32 arg0, f32 *arg1, f32 *arg2);
void *func_800B2400(s32 arg0, s32 arg1);
void func_800B2540(void *arg0, s32 *arg1);
void func_800B26C8(void *arg0);
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 unk8;
    s8 unk9;
    u8 padA[2];
} Ds2Node;
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 vec[3];
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    s8 unkE;
    u8 padF;
} Ds2Cyl;
typedef struct {
    s16 vec0[3];
    s16 vec6[3];
    s16 vecC[3];
    u8 unk12;
    u8 unk13;
    u8 unk14;
    u8 unk15;
    s8 unk16;
    u8 pad17;
} Ds2Box;
extern void func_80019CD4(void);
extern void func_80019750(f32 *, f32 *, f32, f32 *);
extern void func_80019224(f32 *, f32 *);
extern void func_80019AA0(void *, void *);
extern void *func_800ADE2C(void *, s32);
extern void ml_vec3s_to_vec3f(f32 *, s16 *);
extern void ml_vec3f_assign_value(f32 *, f32, f32, f32);
extern f32 ml_vec3f_distance(f32 *, f32 *);
extern void mlMtxGet(void *);
extern f32 D_80127EA0[16];
extern s16 D_80127EE0;
extern void func_80019924(f32 *, f32 *);
extern s32 func_800B1328(s16 *, f32 *, f32 *, f32, f32 *, f32 *, f32, s32);
extern s32 func_800B0ECC(s32, f32 *, s32, f32, s32, f32 *, f32, s32);
extern void func_80019A10(f32 *, f32 *);
extern void func_80019994(f32 *, f32 *);
extern void func_800198D4(f32 *, f32 *);
extern void ml_vec3f_subtract(f32 *, f32 *);
extern void func_80019480(f32 *, f32, f32, f32);
extern void ml_vec3f_normalizeMagnitude(f32 *);
extern void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
extern void mlMtxPop(void);
extern void mlMtxSet(void *);
extern f32 ml_vec3f_magnitude_sq(f32 *);
extern f32 ml_vec3f_distance_sq(f32 *, f32 *);
extern void ml_vec3f_apply_scale(f32 *, f32);
extern s32 func_800B1110(s16 *, f32 *, f32 *, f32, f32 *, f32 *, f32, s32);
extern s32 func_800B1D3C(s32, f32 *, s32, f32, s32, s32, f32 *, f32, s32);
extern s32 func_800B1508(s32, f32 *, s32, f32, s32, s32, f32 *, f32, s32);
extern s32 func_800B196C(s32, f32 *, s32, f32, s32, s32, f32 *, f32, s32);
extern void func_8001980C(f32 *, f32 *, f32, f32 *);
extern void func_800193C4(f32 *, f32 *);
extern f32 sqrtf(f32);
void func_800B25D8(void *arg0, void *arg1, s32 arg2);
extern void _dbpalette_entrypoint_0(s32, s32, s32 *);
void func_800B2464(void *arg0, u32 *arg1, void *arg2);
extern f32 mlAbsF(f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8A670/func_800B0D80.s")
#else
// NONMATCHING: stack frame 8 bytes smaller, scheduling
s32 func_800B0D80(s16 *arg0, s32 arg1, f32 *arg2, f32 *arg3, f32 arg4, f32 *arg5, void *arg6, f32 *arg7, f32 *arg8) {
    Ds2Node *p;
    Ds2Node *end;
    f32 sp24[3];

    p = (Ds2Node *)((u8 *)arg0 + arg0[0] * 0x18 + 8 + arg0[1] * 0x10);
    end = p + arg0[2];
    for (; p < end; p++) {
        if (arg1 == p->unk8) {
            break;
        }
    }
    if (p == end) {
        return 0;
    }
    ml_vec3s_to_vec3f(arg7, &p->unk2);
    ml_vec3f_assign_value(sp24, arg7[0], arg7[1] + p->unk0, arg7[2]);
    func_80019CD4();
    func_80019750(arg2, arg3, arg4, arg5);
    mlMtxGet(D_80127EA0);
    func_80019AA0(D_80127EA0, func_800ADE2C(arg6, p->unk9));
    func_80019224(arg7, arg7);
    func_80019224(sp24, sp24);
    if (arg8 != NULL) {
        *arg8 = ml_vec3f_distance(arg7, sp24);
    }
    return 1;
}
#endif
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8A670/func_800B0ECC.s")
#else
// NONMATCHING: stack slot layout of locals only
s32 func_800B0ECC(s32 arg0, f32 *arg1, s32 arg2, f32 arg3, s32 arg4, f32 *arg5, f32 arg6, s32 arg7) {
    f32 spB8[3];
    f32 spAC[3];
    f32 spA0[3];
    f32 sp94[3];
    f32 sp80[3];
    s32 bit;
    Ds2Box *p;
    Ds2Box *end;
    f32 ratio;
    s32 i;

    p = (Ds2Box *)((u8 *)arg0 + 8);
    end = (Ds2Box *)((u8 *)arg0 + ((s16 *)arg0)[0] * 0x18 + 8);
    for (; p < end; p++) {
        bit = p->unk15;
        bit--;
        if ((1 << bit) & arg7) {
            continue;
        }
        ratio = arg6 / arg3;
        ml_vec3s_to_vec3f(spB8, p->vecC);
        ml_vec3s_to_vec3f(spAC, p->vec0);
        ml_vec3s_to_vec3f(spA0, p->vec6);
        sp94[0] = (u32)p->unk12;
        sp94[1] = (u32)p->unk13;
        sp94[2] = (u32)p->unk14;
        ml_vec3f_apply_scale(sp94, 2.0f);
        func_80019CD4();
        func_80019A10(spB8, sp94);
        func_8001980C(arg1, (f32 *)arg2, arg3, (f32 *)arg4);
        func_800193C4(sp80, arg5);
        for (i = 0; i < 3; i++) {
            if (sp80[i] + ratio <= spAC[i]) {
                break;
            }
            if (spA0[i] <= sp80[i] - ratio) {
                break;
            }
        }
        if (i == 3) {
            return p->unk15;
        }
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8A670/func_800B1110.s")
#else
// NONMATCHING: stack slot layout of locals (frame 0xB8 vs 0xC0), -1 via lbu/addiu schedule
s32 func_800B1110(s16 *arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 *arg4, f32 *arg5, f32 arg6, s32 arg7) {
    f32 sp88[3];
    f32 spA4[3];
    f32 spB0[3];
    s32 bit;
    Ds2Cyl *p;
    Ds2Cyl *end;
    f32 ratio;
    f32 a;
    f32 b;
    f32 h;

    p = (Ds2Cyl *)((u8 *)arg0 + arg0[0] * 0x18 + 8);
    end = p + arg0[1];
    for (; p < end; p++) {
        bit = p->unkD;
        bit--;
        if ((1 << bit) & arg7) {
            continue;
        }
        ml_vec3s_to_vec3f(spB0, p->vec);
        ratio = arg6 / arg3;
        spA4[0] = p->unkA * 2;
        spA4[1] = p->unkB * 2;
        spA4[2] = p->unkC * 2;
        a = p->unk0;
        b = p->unk2;
        func_80019CD4();
        func_80019924(spB0, spA4);
        func_8001980C(arg1, arg2, arg3, arg4);
        func_800193C4(sp88, arg5);
        h = b * 0.5f;
        if (h <= sp88[2] - ratio) {
            continue;
        }
        if (sp88[2] + ratio <= -h) {
            continue;
        }
        if ((ratio + a) * (ratio + a) <= sp88[1] * sp88[1] + sp88[0] * sp88[0]) {
            continue;
        }
        return p->unkD;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8A670/func_800B1328.s")
#else
// NONMATCHING: stack slot layout of locals only
s32 func_800B1328(s16 *arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 *arg4, f32 *arg5, f32 arg6, s32 arg7) {
    f32 sp7C[3];
    f32 d[3];
    f32 v[3];
    s32 bit;
    u8 *base;
    Ds2Node *p;
    Ds2Node *end;
    f32 ratio;
    f32 e;

    func_80019CD4();
    func_8001980C(arg1, arg2, arg3, arg4);
    func_800193C4(sp7C, arg5);
    base = (u8 *)arg0 + arg0[0] * 0x18 + 8;
    p = (Ds2Node *)(base + arg0[1] * 0x10);
    end = p + arg0[2];
    for (; p < end; p++) {
        bit = p->unk8;
        bit--;
        if ((1 << bit) & arg7) {
            continue;
        }
        ratio = arg6 / arg3;
        v[0] = p->unk2;
        v[1] = p->unk4;
        v[2] = p->unk6;
        e = p->unk0;
        d[0] = v[0] - sp7C[0];
        d[1] = v[1] - sp7C[1];
        d[2] = v[2] - sp7C[2];
        if (ratio + e <= sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2])) {
            continue;
        }
        D_80127EE0 = ((u8 *)p - arg0[1] * 0x10 - base) / 12;
        return p->unk8;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8A670/func_800B1508.s")
#else
// NONMATCHING: stack slot offsets, operand order of commutative fadd/fmul
s32 func_800B1508(s32 arg0, f32 *arg1, s32 arg2, f32 arg3, s32 arg4, s32 arg5, f32 *arg6, f32 arg7, s32 arg8) {
    f32 spEC[3];
    f32 spE0[3];
    f32 spD4[3];
    f32 spC8[3];
    f32 spB4[3];
    f32 spA8[3];
    f32 sp9C[3];
    f32 sp90[3];
    f32 sp84[3];
    f32 sp78[3];
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    s32 bit;
    Ds2Box *p;
    Ds2Box *end;

    p = (Ds2Box *)((u8 *)arg0 + 8);
    end = (Ds2Box *)((u8 *)arg0 + ((s16 *)arg0)[0] * 0x18 + 8);
    for (; p < end; p++) {
        bit = p->unk15;
        bit--;
        if ((1 << bit) & arg8) {
            continue;
        }
        ml_vec3s_to_vec3f(spEC, p->vecC);
        ml_vec3s_to_vec3f(spE0, p->vec0);
        ml_vec3s_to_vec3f(spD4, p->vec6);
        spC8[0] = (u32)p->unk12;
        spC8[1] = (u32)p->unk13;
        spC8[2] = (u32)p->unk14;
        ml_vec3f_apply_scale(spC8, 2.0f);
        func_80019AA0(D_80127EA0, func_800ADE2C((void *)arg5, p->unk16));
        func_80019994(spEC, spC8);
        func_80019480(spA8, spE0[0], spE0[1], spE0[2]);
        func_80019480(sp90, spE0[0], spE0[1], spD4[2]);
        ml_getdiff_vec3f(spB4, spA8, sp90);
        ml_vec3f_normalizeMagnitude(spB4);
        ml_getdiff_vec3f(sp9C, arg6, spA8);
        if (arg7 <= sp9C[2] * spB4[2] + (sp9C[0] * spB4[0] + sp9C[1] * spB4[1])) {
            goto fail;
        }
        ml_getdiff_vec3f(sp84, arg6, sp90);
        if (arg7 <= -(spB4[2] * sp84[2] + (sp84[0] * spB4[0] + sp84[1] * spB4[1]))) {
            goto fail;
        }
        func_80019480(sp78, spD4[0], spE0[1], spE0[2]);
        ml_getdiff_vec3f(spB4, spA8, sp78);
        ml_vec3f_normalizeMagnitude(spB4);
        if (arg7 <= sp9C[2] * spB4[2] + (sp9C[0] * spB4[0] + sp9C[1] * spB4[1])) {
            goto fail;
        }
        sp6C[0] = arg6[0] - sp78[0];
        sp6C[1] = arg6[1] - sp78[1];
        sp6C[2] = arg6[2] - sp78[2];
        if (arg7 <= -(spB4[2] * sp6C[2] + (sp6C[0] * spB4[0] + sp6C[1] * spB4[1]))) {
            goto fail;
        }
        func_80019480(sp60, spE0[0], spD4[1], spE0[2]);
        spB4[0] = spA8[0] - sp60[0];
        spB4[1] = spA8[1] - sp60[1];
        spB4[2] = spA8[2] - sp60[2];
        ml_vec3f_normalizeMagnitude(spB4);
        if (arg7 <= sp9C[2] * spB4[2] + (sp9C[0] * spB4[0] + sp9C[1] * spB4[1])) {
            goto fail;
        }
        sp54[0] = arg6[0] - sp60[0];
        sp54[1] = arg6[1] - sp60[1];
        sp54[2] = arg6[2] - sp60[2];
        if (arg7 <= -(spB4[2] * sp54[2] + (sp54[0] * spB4[0] + sp54[1] * spB4[1]))) {
            goto fail;
        }
        return p->unk15;
fail:
        mlMtxPop();
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8A670/func_800B196C.s")
#else
// NONMATCHING: stack slot offsets, operand order of commutative fadd
s32 func_800B196C(s32 arg0, f32 *arg1, s32 arg2, f32 arg3, s32 arg4, s32 arg5, f32 *arg6, f32 arg7, s32 arg8) {
    f32 spC0[3];
    f32 spB4[3];
    f32 spA0[3];
    f32 sp94[3];
    f32 sp88[3];
    f32 sp7C[3];
    f32 sp70[3];
    f32 proj;
    f32 len;
    s32 bit;
    Ds2Cyl *p;
    Ds2Cyl *end;

    p = (Ds2Cyl *)((u8 *)arg0 + ((s16 *)arg0)[0] * 0x18 + 8);
    end = p + ((s16 *)arg0)[1];
    for (; p < end; p++) {
        bit = p->unkD;
        bit--;
        if ((1 << bit) & arg8) {
            continue;
        }
        spC0[0] = p->vec[0];
        spC0[1] = p->vec[1];
        spC0[2] = p->vec[2];
        spB4[0] = p->unkA * 2;
        spB4[1] = p->unkB * 2;
        spB4[2] = p->unkC * 2;
        func_80019AA0(D_80127EA0, func_800ADE2C((void *)arg5, p->unkE));
        func_800198D4(spC0, spB4);
        func_80019480(spA0, 0.0f, 0.0f, (f32)(-p->unk2) * 0.5f);
        func_80019480(sp94, 0.0f, 0.0f, (f32)p->unk2 * 0.5f);
        func_80019480(sp70, (f32)p->unk0, 0.0f, (f32)(-p->unk2) * 0.5f);
        ml_vec3f_subtract(sp70, spA0);
        ml_getdiff_vec3f(sp88, spA0, sp94);
        ml_vec3f_normalizeMagnitude(sp88);
        ml_getdiff_vec3f(sp7C, arg6, spA0);
        proj = sp88[2] * sp7C[2] + (sp88[0] * sp7C[0] + sp88[1] * sp7C[1]);
        if (arg7 < proj) {
            goto fail;
        }
        ml_getdiff_vec3f(sp7C, arg6, sp94);
        if (arg7 < -(sp88[2] * sp7C[2] + (sp88[0] * sp7C[0] + sp88[1] * sp7C[1]))) {
            goto fail;
        }
        sp7C[0] = arg6[0] - (sp88[0] * proj + spA0[0]);
        sp7C[1] = arg6[1] - (sp88[1] * proj + spA0[1]);
        sp7C[2] = arg6[2] - (sp88[2] * proj + spA0[2]);
        len = sqrtf(sp7C[2] * sp7C[2] + (sp7C[0] * sp7C[0] + sp7C[1] * sp7C[1]));
        if (sqrtf(sp70[2] * sp70[2] + (sp70[0] * sp70[0] + sp70[1] * sp70[1])) < len - arg7) {
            goto fail;
        }
        return p->unkD;
fail:
        mlMtxPop();
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8A670/func_800B1D3C.s")
#else
// NONMATCHING: stack slot offsets of locals only
s32 func_800B1D3C(s32 arg0, f32 *arg1, s32 arg2, f32 arg3, s32 arg4, s32 arg5, f32 *arg6, f32 arg7, s32 arg8) {
    f32 sp9C[3];
    f32 sp90[3];
    f32 sp84[3];
    f32 sp6C[3];
    s32 bit;
    u8 *base;
    Ds2Node *p;
    Ds2Node *end;
    f32 r2;
    f32 mag;
    f32 len;

    func_80019CD4();
    func_8001980C(arg1, (f32 *)arg2, arg3, (f32 *)arg4);
    func_800193C4(sp9C, arg6);
    base = (u8 *)arg0 + ((s16 *)arg0)[0] * 0x18 + 8;
    p = (Ds2Node *)(base + ((s16 *)arg0)[1] * 0x10);
    end = p + ((s16 *)arg0)[2];
    arg7 = arg7 / arg3;
    for (; p < end; p++) {
        bit = p->unk8;
        bit--;
        if ((1 << bit) & arg8) {
            continue;
        }
        r2 = arg7 * arg7;
        ml_vec3s_to_vec3f(sp90, &p->unk2);
        ml_vec3f_assign_value(sp84, sp90[0] + p->unk0, sp90[1], sp90[2]);
        mlMtxSet(func_800ADE2C((void *)arg5, p->unk9));
        func_80019224(sp90, sp90);
        func_80019224(sp84, sp84);
        sp6C[0] = sp84[0] - sp90[0];
        sp6C[1] = sp84[1] - sp90[1];
        sp6C[2] = sp84[2] - sp90[2];
        mag = ml_vec3f_magnitude_sq(sp6C);
        len = sqrtf(mag);
        if (ml_vec3f_distance_sq(sp90, sp9C) <= r2 + mag + (len + len) * arg7) {
            D_80127EE0 = ((u8 *)p - ((s16 *)arg0)[1] * 0x10 - base) / 12;
            return p->unk8;
        }
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8A670/func_800B1F8C.s")
#else
// NONMATCHING: args kept in stack homes in original instead of s0/s1 registers
s32 func_800B1F8C(s32 arg0, f32 *arg1, s32 arg2, f32 arg3, s32 arg4, s32 arg5, f32 *arg6, f32 arg7, s32 arg8, s32 arg9) {
    s32 ret;

    if (arg5 != 0) {
        func_80019CD4();
        func_80019750(arg1, (f32 *)arg2, arg3, (f32 *)arg4);
        mlMtxGet(D_80127EA0);
        ret = func_800B1D3C(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg9);
        if (ret == 0) {
            ret = func_800B1508(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg9);
        }
        if (ret == 0) {
            ret = func_800B196C(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg9);
        }
    } else {
        ret = func_800B1328((s16 *)arg0, arg1, (f32 *)arg2, arg3, (f32 *)arg4, arg6, arg7, arg9);
        if (ret == 0) {
            ret = func_800B0ECC(arg0, arg1, arg2, arg3, arg4, arg6, arg7, arg9);
        }
        if (ret == 0) {
            ret = func_800B1110((s16 *)arg0, arg1, (f32 *)arg2, arg3, (f32 *)arg4, arg6, arg7, arg9);
        }
    }
    if (ret != 0) {
        ml_vec3f_assign_value((f32 *)arg8, 0.0f, 1.0f, 0.0f);
    }
    return ret;
}
#endif

u8 *func_800B2190(void *arg0) {
    return (u8 *)arg0 + 0x18;
}

void func_800B2198(s32 arg0, s32 *arg1, s32 *arg2) {
    Ds7Model *m = (Ds7Model *)arg0;

    arg1[0] = m->unk0;
    arg1[1] = m->unk2;
    arg1[2] = m->unk4;
    arg2[0] = m->unk6;
    arg2[1] = m->unk8;
    arg2[2] = m->unkA;
}

void func_800B21CC(s16 *arg0, f32 *arg1, f32 *arg2) {
    arg1[0] = arg0[0];
    arg1[1] = arg0[1];
    arg1[2] = arg0[2];
    arg2[0] = arg0[3];
    arg2[1] = arg0[4];
    arg2[2] = arg0[5];
}

s32 func_800B2248(s16 *arg0) {
    s32 max;
    s32 v;

    max = mlAbsF((f32)arg0[0]);
    v = mlAbsF((f32)arg0[2]);
    if (max < v) {
        max = v;
    }
    v = mlAbsF((f32)arg0[3]);
    if (max < v) {
        max = v;
    }
    v = mlAbsF((f32)arg0[5]);
    if (max < v) {
        max = v;
    }
    return max;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8A670/func_800B2324.s")
#else
// NONMATCHING: IDO folds base+0x18 into a second addiu (original keeps one base register); regs differ
void func_800B2324(void *arg0, u8 **arg1, u8 **arg2) {
    u8 *base;
    u32 idx;

    base = (u8 *)arg0 + 0x18;
    *arg1 = base;
    idx = (u32)((Ds7Model *)arg0)->unk16 >> 1;
    *arg2 = base + (idx << 4);
}
#endif

s32 func_800B2344(s32 arg0) {
    return (u32)((Ds7Model *)arg0)->unk16 >> 1;
}

f32 func_800B2354(s32 arg0) {
    return (f32)(u32)((Ds7Model *)arg0)->unk14;
}

void func_800B237C(s32 arg0, f32 *arg1, f32 *arg2) {
    Ds7Model *m = (Ds7Model *)arg0;

    arg1[0] = m->unkC;
    arg1[1] = m->unkE;
    arg1[2] = m->unk10;
    arg2[0] = (f32)(u32)m->unk12;
}

void func_800B23E0(void* arg0) 
{
    heap_free(arg0);
}
void *func_800B2400(s32 arg0, s32 arg1) {
    void *ret;
    s32 size;
    s32 side;

    size = ((u32)((Ds7Model *)arg0)->unk16 >> 1) * 0x10 + 0x18;
    if (arg1) {
        side = 1;
    } else {
        side = 2;
    }
    ret = heap_alloc_sided(size, side);
    aligned4_memcpy(ret, (void *)arg0, size);
    return ret;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8A670/func_800B2464.s")
#else
// NONMATCHING: register allocation and load order in inner loop
void func_800B2464(void *arg0, u32 *arg1, void *arg2) {
    Ds7Entry *start;
    Ds7Entry *end;
    Ds7Entry *p;
    Ds7Entry *q;
    s32 i;

    if (arg1[0] == 0xFF && arg1[1] == 0xFF && arg1[2] == 0xFF) {
        return;
    }
    start = (Ds7Entry *)((u8 *)arg0 + 0x18);
    end = start + ((u32)((Ds7Model *)arg0)->unk16 >> 1);
    q = (Ds7Entry *)((u8 *)arg2 + 0x18);
    for (p = start; p < end; p++, q++) {
        for (i = 0; i < 3; i++) {
            ((u8 *)p)[0xC + i] = (s32)(arg1[i] * ((u8 *)q)[0xC + i]) >> 8;
        }
    }
    osWritebackDCache(start, (end - start) * 16);
}
#endif

void func_800B2540(void *arg0, s32 *arg1) {
    Ds7Entry *start;
    Ds7Entry *end;
    Ds7Entry *p;
    s32 i;

    start = (Ds7Entry *)((u8 *)arg0 + 0x18);
    end = start + ((u32)((Ds7Model *)arg0)->unk16 >> 1);
    for (p = start; p < end; p++) {
        for (i = 0; i < 3; i++) {
            ((u8 *)p)[0xC + i] = arg1[i];
        }
    }
    osWritebackDCache(start, (end - start) * 16);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8A670/func_800B25D8.s")
#else
// NONMATCHING: frame size/stack slot of pal, register allocation
void func_800B25D8(void *arg0, void *arg1, s32 arg2) {
    Ds7Entry *start;
    Ds7Entry *end;
    Ds7Entry *p;
    Ds7Entry *q;
    s32 i;
    u32 pal[3];

    start = (Ds7Entry *)((u8 *)arg0 + 0x18);
    end = start + ((u32)((Ds7Model *)arg0)->unk16 >> 1);
    q = (Ds7Entry *)((u8 *)arg1 + 0x18);
    for (p = start; p < end; p++, q++) {
        _dbpalette_entrypoint_0(arg2, *(u16 *)((u8 *)q + 6) & 0x1FF, (s32 *)pal);
        for (i = 0; i < 3; i++) {
            ((u8 *)p)[0xC + i] = (s32)(pal[i] * ((u8 *)q)[0xC + i]) >> 8;
        }
    }
    osWritebackDCache(start, (end - start) * 16);
}
#endif

void func_800B26C8(void *arg0) {
    defrag(arg0);
}
