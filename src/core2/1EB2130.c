#include "core2/1EB2130.h"
#include "core2/1EC8070.h"
#include "core1/mlmtx.h"

extern FreeList* D_8012C020;
extern s16 D_8012C030[];

typedef struct {
    u8 unk0;
    u8 pad1[7];
} Struct_8011B961;
extern Struct_8011B961 D_8011B961[];

typedef struct {
    f32 unk0;
    u32 unk4;
} Struct_8011B964;
extern Struct_8011B964 D_8011B964[];

f32 func_800D8840(s32 arg0) {
    return D_8011B964[arg0].unk0;
}

s32 func_800D8854(s32 arg0) {
    return D_8011B961[arg0].unk0 & 1;
}

void func_800D8870(void) {
    D_8012C020 = freelist_new(0x70, 0);
}

void func_800D8898(void) {
    freelist_free(D_8012C020);
    D_8012C020 = NULL;
}

void func_800D88C0(void) {
    if (D_8012C020 != 0) {
        D_8012C020 = freelist_defrag(D_8012C020);
    }
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8[3];
    s16 unk14[3];
    u8 unk1A;
} Struct_800D8988;

typedef struct {
    u8 pad0[0x18];
    s16 unk18[3];
} Struct_800D8A44;

typedef struct {
    s32 pad0[4];
} Elem_800D8A44;

void *func_800D8988(s16 arg0, s32 arg1);
void func_8001980C(f32*, f32*, f32, f32*);
void func_80019224(f32*, f32*);
f32 mlAbsF(f32);

s16 func_800D88F8(void) {
    s32 idx;
    s32 i;

    idx = 0;
    freelist_next(&D_8012C020, &idx);
    for (i = 0; i < 4; i++) {
        ((Struct_800D8988 *)func_800D8988(idx, i))->unk1A = 0;
    }
    return idx;
}

void func_800D8954(s16 arg0) {
    freelist_erase(D_8012C020, arg0);
}

void *func_800D8988(s16 arg0, s32 arg1) {
    return (u8 *)freelist_at(D_8012C020, arg0) + arg1 * 0x1C;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB2130/func_800D89C8.s")
#else
// NONMATCHING: registers/stack slots and one .rodata reloc name differ
s32 func_800D89C8(s16 arg0, s32 arg1, f32 *arg2, f32 *arg3, f32 arg4, f32 *arg5, Elem_800D8A44 *arg6, f32 *arg7, f32 *arg8) {
    Struct_800D8988 *temp;
    f32 m[3][3];
    f32 d2[3];
    f32 d1[3];
    s16 *ip;
    f32 *mp;
    s32 j;
    Struct_800D8A44 *elem;

    temp = func_800D8988(arg0, arg1);
    if (temp->unk1A == 0) {
        return 0;
    }
    temp->unk1A = 0;
    if (ml_vec3f_distance(arg7, temp->unk8) > 0.1f) {
        return 0;
    }
    for (ip = temp->unk14, mp = m[0]; mp != m[3]; mp += 3, ip++) {
        elem = (Struct_800D8A44 *)(arg6 + *ip);
        for (j = 0; j < 3; j++) {
            mp[j] = elem->unk18[j];
        }
    }
    ml_getdiff_vec3f(d1, m[1], m[0]);
    ml_getdiff_vec3f(d2, m[2], m[0]);
    ml_vec3f_assign_value(arg8,
        temp->unk0 * d1[0] + m[0][0] + temp->unk4 * d2[0],
        temp->unk0 * d1[1] + m[0][1] + temp->unk4 * d2[1],
        temp->unk0 * d1[2] + m[0][2] + temp->unk4 * d2[2]);
    func_80019CD4();
    func_80019750(arg2, arg3, arg4, arg5);
    func_80019224(arg8, arg8);
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB2130/func_800D8B80.s")
#else
// NONMATCHING: values kept in saved registers instead of reloaded from the stack, stack layout, float constant labels
void func_800D8B80(s16 arg0, s32 arg1, f32* arg2, f32* arg3, f32 arg4, f32* arg5, s16* arg6, Elem_800D8A44* arg7, f32* arg8) {
    Struct_800D8988* temp;
    f32 m[3][3];
    f32 cross[3];
    f32 v7C[3];
    f32 v88[3];
    f32 v94[3];
    f32 d2[3];
    f32 d1[3];
    s16* ip;
    f32* mp;
    s32 j;
    s32 k;
    s32 idx;
    s32 i1;
    s32 i2;
    f32 a;
    f32 den;
    Struct_800D8A44* elem;

    temp = func_800D8988(arg0, arg1);
    ml_vec3f_copy(temp->unk8, arg8);
    func_80019CD4();
    func_8001980C(arg2, arg3, arg4, arg5);
    func_80019224(v94, arg8);
    for (k = 0; k < 3; k++) {
        temp->unk14[k] = arg6[k];
    }
    for (ip = temp->unk14, mp = m[0]; mp != m[3]; mp += 3, ip++) {
        elem = (Struct_800D8A44*)(arg7 + *ip);
        for (j = 0; j < 3; j++) {
            mp[j] = elem->unk18[j];
        }
    }
    ml_getdiff_vec3f(d1, m[1], m[0]);
    ml_getdiff_vec3f(d2, m[2], m[0]);
    ml_vec3f_cross_product(cross, d1, d2);
    if (100000.0f < cross[0] || 100000.0f < cross[1] || 100000.0f < cross[2] || cross[0] < -100000.0f || cross[1] < -100000.0f || cross[2] < -100000.0f) {
        cross[0] = cross[0] * 0.00001f;
        cross[1] = cross[1] * 0.00001f;
        cross[2] = cross[2] * 0.00001f;
    }
    if (ml_vec3f_magnitude(cross) < 0.001f) {
        temp->unk1A = 0;
        return;
    }
    a = mlAbsF(cross[0]);
    idx = 1;
    if (mlAbsF(cross[1]) < a) {
        idx = 0;
    }
    a = mlAbsF(cross[2]);
    if (mlAbsF(cross[idx]) < a) {
        idx = 2;
    }
    i1 = (idx + 1) % 3;
    ml_vec3f_assign_value(v88, v94[i1] - m[0][i1], d1[i1], d2[i1]);
    i2 = (idx + 2) % 3;
    ml_vec3f_assign_value(v7C, v94[i2] - m[0][i2], d1[i2], d2[i2]);
    den = v88[1] * v7C[2] - v88[2] * v7C[1];
    temp->unk0 = (v88[0] * v7C[2] - v88[2] * v7C[0]) / den;
    temp->unk1A = 1;
    temp->unk4 = (v88[1] * v7C[0] - v88[0] * v7C[1]) / den;
}
#endif

s16 *func_800D8F40(void) {
    return D_8012C030;
}
