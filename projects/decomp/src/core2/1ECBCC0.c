#include <ultra64.h>
#include "core1/mlmtx.h"
#include "core2/1ECBCC0.h"

void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_vec3f_normalizeMagnitude(f32 vec[3]);
f32 ml_sin2f(f32);
f32 ml_cos2f();
f32 mlAbsF(f32);
f32 func_80013AAC(f32);
f32 func_80013A7C(f32);
f32 func_800138D0(f32);
void func_800F274C(MtxF* arg0);
s32 func_800F3214(s32* arg0, s32* arg1, s32* arg2, f32 arg3);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ECBCC0/func_800F23D0.s")
#else
// NONMATCHING: local array at sp+0x24 not sp+0x20; two loads/add.s ordered differently
void func_800F23D0(MtxF* arg0, s32 arg1, s32 arg2) {
    f32 sp20[3];
    s32 i;

    ml_vec3f_copy(sp20, (f32*)arg2);
    for (i = 0; i < 3; i++) {
        ((f32*)arg1)[i] = arg0->m[3][i] + (sp20[0] * arg0->m[0][i] + sp20[1] * arg0->m[1][i] + sp20[2] * arg0->m[2][i]);
    }
}
#endif

void func_800F2454(MtxF* arg0, f32* arg1, f32* arg2) {
    s32 i;
    f32 sp20[3];

    ml_vec3f_copy(sp20, arg2);
    for (i = 0; i < 3; i++) {
        arg1[i] = sp20[0] * arg0->m[0][i] + sp20[1] * arg0->m[1][i] + sp20[2] * arg0->m[2][i];
    }
}

void func_800F24D0(MtxF* arg0, f32* arg1, f32* arg2) {
    s32 i;
    f32 sp20[3];

    ml_vec3f_copy(sp20, arg2);
    for (i = 0; i < 3; i++) {
        arg1[i] = sp20[0] * arg0->m[i][0] + sp20[1] * arg0->m[i][1] + sp20[2] * arg0->m[i][2];
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ECBCC0/func_800F254C.s")
#else
// NONMATCHING: register allocation only: cosT is reloaded from its spill slot per row instead of held in $f2
void func_800F254C(MtxF* arg0, f32* arg1, f32 arg2) {
    f32 sinT;
    f32 cosT;
    f32 xy_t;
    f32 yz_t;
    f32 xz_t;

    ml_vec3f_normalizeMagnitude(arg1);
    sinT = ml_sin2f(arg2);
    cosT = ml_cos2f();
    xy_t = arg1[0] * arg1[1] * (1.0f - cosT);
    yz_t = arg1[1] * arg1[2] * (1.0f - cosT);
    xz_t = arg1[2] * arg1[0] * (1.0f - cosT);
    func_800F274C(arg0);
    arg0->m[0][0] = arg1[0] * arg1[0] + (1.0f - arg1[0] * arg1[0]) * cosT;
    arg0->m[2][1] = yz_t - arg1[0] * sinT;
    arg0->m[1][2] = arg1[0] * sinT + yz_t;
    arg0->m[1][1] = arg1[1] * arg1[1] + (1.0f - arg1[1] * arg1[1]) * cosT;
    arg0->m[2][0] = arg1[1] * sinT + xz_t;
    arg0->m[0][2] = xz_t - arg1[1] * sinT;
    arg0->m[2][2] = arg1[2] * arg1[2] + (1.0f - arg1[2] * arg1[2]) * cosT;
    arg0->m[1][0] = xy_t - arg1[2] * sinT;
    arg0->m[0][1] = arg1[2] * sinT + xy_t;
}
#endif

void func_800F26B0(MtxF* arg0, f32 arg1, f32 arg2, f32 arg3) {
    func_800F274C(arg0);
    arg0->m[0][0] = arg1;
    arg0->m[1][1] = arg2;
    arg0->m[2][2] = arg3;
    arg0->m[3][3] = 1.0f;
}

void func_800F2704(MtxF* arg0, f32 arg1, f32 arg2, f32 arg3) {
    func_800F274C(arg0);
    arg0->m[3][0] = arg1;
    arg0->m[3][1] = arg2;
    arg0->m[3][2] = arg3;
}

void func_800F274C(MtxF* arg0) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            arg0->m[i][j] = (i == j) ? 1.0f : 0.0f;
        }
    }
}

//guMtxCatF
void func_800F27D4(f32 lmf[4][4], f32 rmf[4][4], f32 dst[4][4]) {
    s32 i, j, k;
    f32 sp1C[4][4];

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            sp1C[i][j] = 0.0f;
            for (k = 0; k < 4; k++) {
                sp1C[i][j] += lmf[i][k] * rmf[k][j];
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            dst[i][j] = sp1C[i][j];
        }
    }
}

void func_800F293C(MtxF* arg0, f32 arg1[4][4]) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            arg0->m[i][j] = arg1[i][j];
        }
    }
}

void ml_getdiff_vec3f(f32*, f32*, f32*);
void ml_vec3f_set_length(f32*, f32);
void ml_vec3f_cross_product(f32*, f32*, f32*);
f32 ml_vec3f_dot_product(f32*, f32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ECBCC0/func_800F2984.s")
#else
// NONMATCHING: local array slots 4 bytes off (sp+0x34 vs sp+0x40 layout), register allocation and the last clamp scheduled after the zero-fill block
void func_800F2984(MtxF* arg0, u8* arg1, f32* arg2, f32* arg3, f32* arg4) {
    f32 sp40[3];
    f32 sp34[3];
    s32 i;

    ml_getdiff_vec3f(sp40, arg3, arg2);
    ml_vec3f_set_length(sp40, -1.0f);
    ml_vec3f_cross_product(sp34, arg4, sp40);
    ml_vec3f_normalizeMagnitude(sp34);
    ml_vec3f_cross_product(arg4, sp40, sp34);
    ml_vec3f_normalizeMagnitude(arg4);
    func_800F274C(arg0);
    for (i = 0; i < 3; i++) {
        arg0->m[i][0] = sp34[i];
        arg0->m[i][1] = arg4[i];
        arg0->m[i][2] = sp40[i];
    }
    arg0->m[3][0] = -ml_vec3f_dot_product(arg2, sp34);
    arg0->m[3][1] = -ml_vec3f_dot_product(arg2, arg4);
    arg0->m[3][2] = -ml_vec3f_dot_product(arg2, sp40);
    arg1[8] = (s32)(sp34[0] * 128.0f < 127.0f ? sp34[0] * 128.0f : 127.0f);
    arg1[9] = (s32)(sp34[1] * 128.0f < 127.0f ? sp34[1] * 128.0f : 127.0f);
    arg1[10] = (s32)(sp34[2] * 128.0f < 127.0f ? sp34[2] * 128.0f : 127.0f);
    arg1[0x18] = (s32)(arg4[0] * 128.0f < 127.0f ? arg4[0] * 128.0f : 127.0f);
    arg1[0x19] = (s32)(arg4[1] * 128.0f < 127.0f ? arg4[1] * 128.0f : 127.0f);
    arg1[0] = 0;
    arg1[1] = 0;
    arg1[2] = 0;
    arg1[3] = 0;
    arg1[4] = 0;
    arg1[5] = 0;
    arg1[6] = 0;
    arg1[7] = 0;
    arg1[0x10] = 0;
    arg1[0x11] = 0x80;
    arg1[0x12] = 0;
    arg1[0x13] = 0;
    arg1[0x14] = 0;
    arg1[0x15] = 0x80;
    arg1[0x16] = 0;
    arg1[0x17] = 0;
    arg1[0x1A] = (s32)(arg4[2] * 128.0f < 127.0f ? arg4[2] * 128.0f : 127.0f);
}
#endif

void func_800F2C1C(MtxF* arg0, f32* arg1) {
    f32 s;
    f32 c;

    c = mlAbsF(arg0->m[2][1]);
    if (0.0000099999997f < 1.0f - c) {
        arg1[0] = func_80013AAC(-arg0->m[2][1]);
        s = func_800138D0(arg1[0]);
    } else {
        s = 0.0f;
        if (arg0->m[2][1] < 0.0f) {
            arg1[0] = 90.0f;
        } else {
            arg1[0] = -90.0f;
        }
    }
    if (s != 0.0f) {
        s = 1.0f / s;
        arg1[1] = func_80013AAC(arg0->m[2][0] * s);
        arg1[2] = func_80013AAC(arg0->m[0][1] * s);
    } else {
        arg1[1] = func_80013A7C(arg0->m[0][0]);
        arg1[2] = 0.0f;
    }
}

// Transforms a Vec4f by a MtxF.
void func_800F2D34(MtxF* mat, f32 out[4], f32 in[4]) {
    s32 pad;
    f32 in_copy[4];

    in_copy[0] = in[0];
    in_copy[1] = in[1];
    in_copy[2] = in[2];
    in_copy[3] = in[3];
    out[0] = in_copy[0] * mat->m[0][0] + in_copy[1] * mat->m[1][0] + in_copy[2] * mat->m[2][0] + in_copy[3] * mat->m[3][0];
    out[1] = in_copy[0] * mat->m[0][1] + in_copy[1] * mat->m[1][1] + in_copy[2] * mat->m[2][1] + in_copy[3] * mat->m[3][1];
    out[2] = in_copy[0] * mat->m[0][2] + in_copy[1] * mat->m[1][2] + in_copy[2] * mat->m[2][2] + in_copy[3] * mat->m[3][2];
    out[3] = in_copy[0] * mat->m[0][3] + in_copy[1] * mat->m[1][3] + in_copy[2] * mat->m[2][3] + in_copy[3] * mat->m[3][3];
}

void ml_vec3i_copy_dupe(s32 dst[3], s32 src[3]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

void ml_vec4i_copy(s32 dst[4], s32 src[4]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

void func_800F2EA0(u8* arg0, u8* arg1) {
    arg0[0] = arg1[0];
    arg0[1] = arg1[1];
    arg0[2] = arg1[2];
}

void func_800F2EBC(u8* arg0, u8* arg1) {
    arg0[0] = arg1[0];
    arg0[1] = arg1[1];
    arg0[2] = arg1[2];
    arg0[3] = arg1[3];
}

void func_800F2EE0(s32* arg0, u8* arg1) {
    arg0[0] = arg1[0];
    arg0[1] = arg1[1];
    arg0[2] = arg1[2];
}

void func_800F2EFC(s32* arg0, u8* arg1) {
    arg0[0] = arg1[0];
    arg0[1] = arg1[1];
    arg0[2] = arg1[2];
    arg0[3] = arg1[3];
}

void func_800F2F20(u8* arg0, s32* arg1) {
    arg0[0] = arg1[0];
    arg0[1] = arg1[1];
    arg0[2] = arg1[2];
}

void func_800F2F3C(u8* arg0, s32* arg1) {
    arg0[0] = arg1[0];
    arg0[1] = arg1[1];
    arg0[2] = arg1[2];
    arg0[3] = arg1[3];
}

void func_800F2F60(s32* arg0, s32* arg1, f32 arg2) {
    arg0[0] = arg1[0] * arg2;
    arg0[1] = arg1[1] * arg2;
    arg0[2] = arg1[2] * arg2;
}

void func_800F2FD0(u8* arg0, u8* arg1, f32 arg2) {
    arg0[0] = arg1[0] * arg2;
    arg0[1] = arg1[1] * arg2;
    arg0[2] = arg1[2] * arg2;
}

void func_800F31DC(s32* arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0[0] = arg1;
    arg0[1] = arg2;
    arg0[2] = arg3;
}

void func_800F31EC(u8* arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0[0] = arg1;
    arg0[1] = arg2;
    arg0[2] = arg3;
}

void func_800F31FC(u8* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    arg0[0] = arg1;
    arg0[1] = arg2;
    arg0[2] = arg3;
    arg0[3] = arg4;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ECBCC0/func_800F3214.s")
#else
// NONMATCHING: register allocation / instruction scheduling only
s32 func_800F3214(s32* arg0, s32* arg1, s32* arg2, f32 arg3) {
    arg0[0] = (s32)((arg2[0] - arg1[0]) * arg3 + arg1[0]);
    arg0[1] = (s32)((arg2[1] - arg1[1]) * arg3 + arg1[1]);
    arg0[2] = (s32)((arg2[2] - arg1[2]) * arg3 + arg1[2]);
    return arg3 == 1.0f;
}
#endif

void func_800F32D4(s32* arg0, s32* arg1, s32* arg2, f32 arg3, f32 arg4) {
    f32 s;

    s = arg3 / arg4;
    if (1.0f < s) {
        s = 1.0f;
    }
    func_800F3214(arg0, arg1, arg2, s);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ECBCC0/func_800F3320.s")
#else
// NONMATCHING: scheduling/register allocation only: the two cvt.s.w are ordered before the second lbu in mine
s32 func_800F3320(u8* arg0, u8* arg1, u8* arg2, f32 arg3) {
    if (1.0f < arg3) {
        arg3 = 1.0f;
    }
    arg0[0] = (arg2[0] - arg1[0]) * arg3 + arg1[0];
    arg0[1] = (arg2[1] - arg1[1]) * arg3 + arg1[1];
    arg0[2] = (arg2[2] - arg1[2]) * arg3 + arg1[2];
    return arg3 == 1.0f;
}
#endif

void func_800F35AC(u8* arg0, s32* arg1) {
    s32 v;

    if (arg1[0] < 0) {
        arg0[0] = 0;
    } else {
        v = (arg1[0] >= 0x100) ? 0xFF : arg1[0];
        arg0[0] = v;
    }
    if (arg1[1] < 0) {
        arg0[1] = 0;
    } else {
        v = (arg1[1] >= 0x100) ? 0xFF : arg1[1];
        arg0[1] = v;
    }
    if (arg1[2] < 0) {
        arg0[2] = 0;
    } else {
        v = (arg1[2] >= 0x100) ? 0xFF : arg1[2];
        arg0[2] = v;
    }
}

void func_800F362C(u8* arg0, s32* arg1) {
    s32 v;

    if (arg1[0] < 0) {
        arg0[0] = 0;
    } else {
        v = (arg1[0] >= 0x100) ? 0xFF : arg1[0];
        arg0[0] = v;
    }
    if (arg1[1] < 0) {
        arg0[1] = 0;
    } else {
        v = (arg1[1] >= 0x100) ? 0xFF : arg1[1];
        arg0[1] = v;
    }
    if (arg1[2] < 0) {
        arg0[2] = 0;
    } else {
        v = (arg1[2] >= 0x100) ? 0xFF : arg1[2];
        arg0[2] = v;
    }
    if (arg1[3] < 0) {
        arg0[3] = 0;
    } else {
        v = (arg1[3] >= 0x100) ? 0xFF : arg1[3];
        arg0[3] = v;
    }
}

int func_800F36D4(s32* arg0, s32* arg1) {
    return arg0[0] == arg1[0] && arg0[1] == arg1[1] && arg0[2] == arg1[2];
}

int ml_vec4i_isEqual(s32 arg0[4], s32 arg1[4]) {
    return arg0[0] == arg1[0] && arg0[1] == arg1[1] && arg0[2] == arg1[2] && arg0[3] == arg1[3];
}
