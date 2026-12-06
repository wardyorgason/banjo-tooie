#include "gc/cubesearch.h"

s32 func_80800590_gccubesearch(f32*, s32, s32, f32 (*)(f32*, f32*));
s32 gccubesearch_entrypoint_7(s32*, s32*, s32);
s32 gccubesearch_entrypoint_2(s32, s32*);
s16* gccubesearch_entrypoint_14(s32, s32*);
void func_800EB880(s32*, s32, u32);
void func_800EB8C0(s32);
void func_800EBB30(s32*, s32*);
s16** func_800BDD24(s32*);
s32 gccubesearch_entrypoint_4(s32, f32*, s32);
s32 gccubesearch_entrypoint_8(s32*, s32*, s32, s32*);
void func_800BE554(s32*, s32*);
void func_800BD64C(s32*, f32*);
s32 func_800D2E90(s32);
s16* func_800BDAD4(s32*);
Prop* func_800E9BF4(s16*, s32);
s32 func_800E9DC4(s16*);

Prop* gccubesearch_entrypoint_0(s32 arg0, Actor* arg1)
{
    s32 sp1C[3];

    if (arg1 != NULL) {
        sp1C[0] = arg1->position[0];
        sp1C[1] = arg1->position[1];
        sp1C[2] = arg1->position[2];
    }
    return (Prop*)gccubesearch_entrypoint_14(arg0, (arg1 == NULL) ? NULL : sp1C);
}

s16* gccubesearch_entrypoint_1(s32 arg0, f32* arg1)
{
    s32 sp1C[3];

    sp1C[0] = arg1[0];
    sp1C[1] = arg1[1];
    sp1C[2] = arg1[2];
    return gccubesearch_entrypoint_14(arg0, sp1C);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_2.s")
#else
// NONMATCHING: return block order swapped and pointer copied to $v1 (register/order only)
s32 gccubesearch_entrypoint_2(s32 arg0, s32* arg1)
{
    s16* v0;

    v0 = gccubesearch_entrypoint_14(arg0, 0);
    if (v0 == NULL) {
        return 0;
    }
    arg1[0] = v0[0];
    arg1[1] = v0[1];
    arg1[2] = v0[2];
    return 1;
}
#endif

s32 gccubesearch_entrypoint_3(s32 arg0, f32* arg1)
{
    s32 sp1C[3];

    if (gccubesearch_entrypoint_2(arg0, sp1C) == 0) {
        return 0;
    }
    ml_vec3i_to_vec3f(arg1, sp1C);
    return 1;
}

s32 func_80800160_gccubesearch(s32 arg0, s32 arg1, s32 arg2)
{
    return (arg0 * arg0) + (arg1 * arg1) + (arg2 * arg2);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_4.s")
#else
// NONMATCHING: locals 20 bytes higher (point at sp+0x34 vs sp+0x48 area) and one scheduling swap
s32 gccubesearch_entrypoint_4(s32 arg0, f32* arg1, s32 arg2)
{
    s32 sp4C[0x28];
    s16 sp34[3];
    s32 i;
    s32 n;
    s32 best;
    s32 min;
    s32* p;
    s32 d;

    best = 0;
    min = 0x7FFFFFFF;
    sp34[0] = arg1[0];
    sp34[1] = arg1[1];
    sp34[2] = arg1[2];
    if (arg2 == 0) {
        n = gccubesearch_entrypoint_7(arg0, sp4C, 0x28);
    } else {
        n = gccubesearch_entrypoint_8(arg0, sp4C, 0x28, (s32*)arg1);
    }
    if (n == 0) {
        return 0;
    }
    i = 0;
    if (n > 0) {
        p = sp4C;
        do {
            d = func_80800160_gccubesearch(sp34[0] - *(s16*)((u8*)*p + 0), sp34[1] - *(s16*)((u8*)*p + 2), sp34[2] - *(s16*)((u8*)*p + 4));
            i++;
            if (d < min) {
                min = d;
                best = *p;
            }
            p++;
        } while (i != n);
    }
    return best;
}
#endif

void gccubesearch_entrypoint_5(s32 arg0, s32 arg1)
{
    gccubesearch_entrypoint_4(arg0, arg1, 0);
}

void gccubesearch_entrypoint_6(s32 arg0,s32 arg1)
{
    gccubesearch_entrypoint_4(arg0,arg1,0x1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_7.s")
#else
// NONMATCHING: frame 0x40 vs 0x38; start/end locals 4 bytes higher, otherwise identical
s32 gccubesearch_entrypoint_7(s32* arg0, s32* arg1, s32 arg2)
{
    s32* start;
    s32* end;
    s32 i;

    i = 0;
    func_800BE52C(&start, &end);
    while (start < end) {
        i += _gspropmarker_entrypoint_1((s16*)start, arg0, arg1 + i, arg2 - i);
        start += 2;
    }
    return i;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_8.s")
#else
// NONMATCHING: local array at sp+0x44 vs sp+0x3C and p++/i+= scheduling, otherwise identical
s32 gccubesearch_entrypoint_8(s32* arg0, s32* arg1, s32 arg2, s32* arg3)
{
    s32 sp1C[3];
    s16** p;
    s32 i;

    i = 0;
    ml_vec3f_to_vec3i(sp1C, arg3);
    p = func_800BDD24(sp1C);
    while (*p != NULL) {
        i += _gspropmarker_entrypoint_1(*p, arg0, arg1 + i, arg2 - i);
        p++;
    }
    return i;
}
#endif

s32 gccubesearch_entrypoint_9(s32 arg0, s32 arg1, s32 arg2)
{
    s32 sp18[2];

    sp18[0] = arg0;
    sp18[1] = -1;
    return gccubesearch_entrypoint_7(sp18, arg1, arg2);
}

extern Prop* B_80800EB0_gccubesearch[0x28];

s32 gccubesearch_entrypoint_10(s32 arg0, s32 arg1)
{
    s32 i;
    s32 ret;
    Prop** props;

    props = B_80800EB0_gccubesearch;
    i = gccubesearch_entrypoint_9(arg0, (s32*)props, 0x28) - 1;
    ret = 0;
    for (; i >= 0; i--) {
        if (((*(u32*)((u8*)props[i] + 0x10)) >> 21) < arg1) {
            ret++;
        }
    }
    return ret;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_11.s")
#else
// NONMATCHING: start/end locals 4 bytes higher (frame 0x40 same), otherwise identical
s32 gccubesearch_entrypoint_11(s32* arg0, f32 (*arg1)[3], s32 arg2)
{
    s16* start;
    s16* end;
    s32 i;

    i = 0;
    func_800BE52C(&start, &end);
    while (start < end) {
        i += _gspropmarker_entrypoint_2(start, arg0, arg1 + i, arg2 - i);
        start += 4;
    }
    return i;
}
#endif

s32 func_80800590_gccubesearch(f32* arg0, s32 arg1, s32 arg2, f32 (*arg3)(f32*, f32*))
{
    f32 sp50[0x28][3];
    f32 best;
    f32 d;
    s32 count;
    s32 i;

    ml_vec3f_clear(arg0);
    best = 3.402823466e+38f;
    count = gccubesearch_entrypoint_11((s32*)arg1, sp50, 0x28);
    if (count == 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        d = arg3((f32*)arg2, sp50[i]);
        if (d < best) {
            best = d;
            ml_vec3f_copy(arg0, sp50[i]);
        }
    }
    if (best == 3.402823466e+38f) {
        return 0;
    }
    return 1;
}

s32 gccubesearch_entrypoint_12(f32* arg0, s32 arg1, s32 arg2)
{
    return func_80800590_gccubesearch(arg0, arg1, arg2, ml_vec3f_distance_sq);
}

s32 gccubesearch_entrypoint_13(f32* arg0, s32 arg1, s32 arg2)
{
    return func_80800590_gccubesearch(arg0, arg1, arg2, func_800EFC7C);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_14.s")
#else
// NONMATCHING: s0/s1 swapped and stack slots 4 bytes off
s16* gccubesearch_entrypoint_14(s32 arg0, s32* arg1)
{
    Prop* prop;
    s32 i;
    s32 pos[3];
    s32 start[3];
    s32 end[3];
    f32 f[3];
    s32 lo[3];
    s32 hi[3];

    func_800BE554(start, end);
    if (arg1 != NULL) {
        f[0] = arg1[0];
        f[1] = arg1[1];
        f[2] = arg1[2];
        func_800BD64C(pos, f);
        for (i = 0; i < 3; i++) {
            lo[i] = pos[i] - 1;
            hi[i] = pos[i] + 1;
            if (lo[i] < start[i]) {
                lo[i] = start[i];
            }
            if (end[i] < hi[i]) {
                hi[i] = end[i];
            }
        }
        for (pos[0] = lo[0]; pos[0] <= hi[0]; pos[0]++) {
            for (pos[1] = lo[1]; pos[1] <= hi[1]; pos[1]++) {
                for (pos[2] = lo[2]; pos[2] <= hi[2]; pos[2]++) {
                    prop = _gspropmarker_entrypoint_0(func_800BDAD4(pos), arg0);
                    if (prop != NULL) {
                        return (s16*)prop;
                    }
                }
            }
        }
    }
    for (pos[1] = start[1]; pos[1] <= end[1]; pos[1]++) {
        if (func_800D2E90(pos[1] - start[1]) == 0) {
            continue;
        }
        for (pos[0] = start[0]; pos[0] <= end[0]; pos[0]++) {
            for (pos[2] = start[2]; pos[2] <= end[2]; pos[2]++) {
                prop = _gspropmarker_entrypoint_0(func_800BDAD4(pos), arg0);
                if (prop != NULL) {
                    return (s16*)prop;
                }
            }
        }
    }
    return NULL;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_15.s")
#else
// NONMATCHING: stack slots only (4-byte hole between lo and pos in the original)
Prop* gccubesearch_entrypoint_15(s32 arg0, s32 arg1, f32* arg2)
{
    Prop* prop;
    s32 i;
    s32 pos[3];
    s32 lo[3];
    s32 hi[3];
    s32 start[3];
    s32 end[3];

    func_800BE554(start, end);
    func_800BD64C(pos, arg2);
    for (i = 0; i < 3; i++) {
        lo[i] = pos[i] - 1;
        hi[i] = pos[i] + 1;
        if (lo[i] < start[i]) {
            lo[i] = start[i];
        }
        if (end[i] < hi[i]) {
            hi[i] = end[i];
        }
    }
    for (pos[0] = lo[0]; pos[0] <= hi[0]; pos[0]++) {
        for (pos[1] = lo[1]; pos[1] <= hi[1]; pos[1]++) {
            for (pos[2] = lo[2]; pos[2] <= hi[2]; pos[2]++) {
                prop = _gspropmarker_entrypoint_0(func_800BDAD4(pos), arg0);
                if (prop != NULL && (arg1 == 0 || arg1 == (s32)((*(u32*)((u8*)prop + 0x10)) >> 21))) {
                    return prop;
                }
            }
        }
    }
    return NULL;
}
#endif

void gccubesearch_entrypoint_16(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    s16* start;
    s16* end;

    func_800EB880((s32*)arg0, arg3, arg4);
    func_800BE52C((s32*)&start, (s32*)&end);
    for (; start < end; start += 4) {
        func_800EB8C0((s32*)start);
    }
    func_800EBB30((s32*)arg1, (s32*)arg2);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_17.s")
#else
// NONMATCHING: start/end arrays 4 bytes higher (stack slots only)
s16* gccubesearch_entrypoint_17(s32 arg0, s16** arg1)
{
    s32 pos[3];
    s32 start[3];
    s32 end[3];
    s32* cube;
    Prop* p;
    u32 q;

    func_800BE554(start, end);
    for (pos[1] = start[1]; pos[1] <= end[1]; pos[1]++) {
        if (func_800D2E90(pos[1] - start[1]) == 0) {
            continue;
        }
        for (pos[0] = start[0]; pos[0] <= end[0]; pos[0]++) {
            for (pos[2] = start[2]; pos[2] <= end[2]; pos[2]++) {
                cube = func_800BDAD4(pos);
                if (cube != NULL) {
                    p = func_800E9D68((s16*)cube);
                    q = func_800E9D90((s16*)cube);
                    while ((u32)p < q) {
                        if (arg0 == (s32)((*(u32*)((u8*)p + 0x10)) >> 21)) {
                            if (arg1 != NULL) {
                                *arg1 = (s16*)cube;
                            }
                            return (s16*)p;
                        }
                        p++;
                    }
                }
            }
        }
    }
    if (arg1 != NULL) {
        *arg1 = NULL;
    }
    return NULL;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_18.s")
#else
// NONMATCHING: start/end stack slots 8 bytes off; -1 constant placed in v0 instead of v1 delay slot
u32 gccubesearch_entrypoint_18(s32 arg0, s32* arg1, s32* arg2, s32* arg3, s32* arg4, s32* arg5, Prop** arg6)
{
    s32 start[3];
    s32 end[3];
    s16* cube;
    u32 v1;
    u32 sel;

    sel = 0;
    func_800BE554(start, end);
    if (arg0 == 0) {
        arg4[0] = start[0];
        arg4[1] = start[1];
        arg4[2] = start[2];
        *arg5 = 0;
        return 0;
    }
    while (sel == 0) {
        if (end[0] < arg4[0]) {
            return -1;
        }
        cube = func_800BDAD4(arg4);
        if (cube != NULL && func_800E9DC4(cube) != 0) {
            *arg6 = func_800E9BF4(cube, *arg5);
            v1 = *(u32*)((u8*)*arg6 + 0x10);
            *arg2 = (s32)((v1 << 11) >> 21);
            sel = v1 >> 21;
            *arg3 = *(u32*)((u8*)*arg6 + 4) & 1;
            arg1[0] = *(s16*)((u8*)*arg6 + 0);
            arg1[1] = *(s16*)((u8*)*arg6 + 2);
            arg1[2] = *(s16*)((u8*)*arg6 + 4);
            (*arg5)++;
        }
        if (cube == NULL || *arg5 >= func_800E9DC4(cube)) {
            *arg5 = 0;
            arg4[2]++;
            if (end[2] < arg4[2]) {
                arg4[2] = start[2];
                arg4[1]++;
                if (end[1] < arg4[1]) {
                    arg4[1] = start[1];
                    arg4[0]++;
                    if (end[0] < arg4[0]) {
                        v1 = -1;
                        if (sel != 0) {
                            return sel;
                        }
                        return v1;
                    }
                }
            }
        }
    }
    return sel;
}
#endif
