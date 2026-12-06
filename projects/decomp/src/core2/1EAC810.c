#include "common.h"

extern s32 func_800BDC5C(void);

s32 func_800D2F20(void) {
    return func_800BDC5C() * 4;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D2F44.s")
#else
// NONMATCHING: code identical; 1.4142135f comes from .rodata instead of the late_rodata label D_80125B00 (16-byte padded block, shifts core2 rodata)
extern f32 func_800E42C0(void);
extern s32 func_800E3D0C(f32 *, f32 *);

s32 func_800D2F44(s32 *arg0, s32 *arg1, s32 arg2, f32 *arg3) {
    f32 sp4C[3];
    f32 sp40[3];
    f32 d[3];
    f32 lim;
    s32 half;
    s32 i;

    lim = func_800E42C0() * 4.0f * (1.4142135f * arg2);
    half = arg2 / 2;
    d[0] = (f32)(arg1[0] * arg2 + half) - arg3[0];
    d[1] = (f32)(arg1[1] * arg2 + half) - arg3[1];
    d[2] = (f32)(arg1[2] * arg2 + half) - arg3[2];
    if ((lim * lim) < (d[0] * d[0] + d[1] * d[1] + d[2] * d[2])) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        sp4C[i] = arg1[i] * arg2 - 150;
        sp40[i] = sp4C[i] + (arg2 + 300);
    }
    return func_800E3D0C(sp4C, sp40);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D3104.s")
#else
// NONMATCHING: frame 0xC8 vs 0xC0, saved-register assignment and instruction scheduling differ
extern void func_800EB800(void);
extern f32 func_800E42C0(void);
extern void func_800E3980(f32 *);
extern void func_800E3958(f32 *);
extern void func_800BD64C(s32 *, f32 *);
extern void ml_getdiff_vec3i(s32 *, s32 *, s32 *);
extern void ml_vec3i_clear(s32 *);
extern void ml_vec3i_assign_value(s32 *, s32, s32, s32);
extern s32 func_800BCC58(void);
extern f32 mlAbsF(f32);
extern s32 ml_max_i(s32, s32);
extern void func_800EB5E0(void *, void *);
extern s32 func_800E9DCC(void *);
extern s32 func_800D2F44(s32 *, s32 *, s32, f32 *);

void func_800D3104(void *arg0, s32 *arg1) {
    f32 spB4[3];
    f32 spA8[3];
    s32 sp98[3];
    s32 sp8C[3];
    s32 sp80[3];
    s32 sp58[3];
    f32 max;
    f32 t;
    s32 idx;
    s32 i;
    s32 x;
    s32 y;
    s32 z;
    s32 v;
    u8 *p;

    func_800EB800();
    func_800E3980(spB4);
    func_800E3958(spA8);
    func_800BD64C(sp98, spB4);
    ml_getdiff_vec3i(sp98, sp98, &arg1[1]);
    ml_vec3i_clear(sp8C);
    ml_vec3i_assign_value(sp80, arg1[10] - 1, arg1[11] - 1, arg1[12] - 1);
    if (func_800BCC58() == 0) {
        idx = 0;
        max = mlAbsF(spA8[0]);
        t = mlAbsF(spA8[1]);
        if (max < t) {
            max = t;
            idx = 1;
        }
        t = mlAbsF(spA8[2]);
        if (max < t) {
            idx = 2;
        }
        if (spA8[idx] < 0.0f) {
            sp80[idx] = sp98[idx];
        } else if (idx == 1) {
            sp8C[idx] = ml_max_i(0, sp98[idx] - 1);
        } else {
            sp8C[idx] = sp98[idx];
        }
    }
    for (i = 0; i < 3; i++) {
        if (func_800E42C0() * 4.0f < (f32)(sp98[i] - sp8C[i])) {
            sp8C[i] = (s32)((f32)sp98[i] - func_800E42C0() * 4.0f);
        }
        if (func_800E42C0() * 4.0f < (f32)(sp80[i] - sp98[i])) {
            sp80[i] = (s32)(func_800E42C0() * 4.0f + (f32)sp98[i]);
        }
    }
    func_800EB5E0(&arg1[13], arg0);
    v = func_800BDC5C();
    for (x = sp8C[0]; x <= sp80[0]; x++) {
        for (y = sp8C[1]; y <= sp80[1]; y++) {
            for (z = sp8C[2]; z <= sp80[2]; z++) {
                sp58[0] = arg1[1] + x;
                sp58[1] = arg1[2] + y;
                sp58[2] = arg1[3] + z;
                p = (u8 *)arg1[0] + (u32)arg1[8] * z * 8 + x * 8 + (u32)y * arg1[7] * 8;
                if (func_800E9DCC(p) != 0) {
                    if (func_800D2F44((s32 *)p, sp58, v, spB4) != 0) {
                        func_800EB5E0(p, arg0);
                    }
                }
            }
        }
    }
}
#endif

extern u8 D_8011B580[];
extern s8 D_8012B370[];
extern s32 string_length(char *);

void func_800D34A0(void) {
    s32 len;
    s32 i;
    s32 j;

    len = string_length((char *)D_8011B580);
    for (i = 0; i < 0x80; i++) {
        for (j = 0; j < len; j++) {
            if (D_8011B580[j] == i) {
                D_8012B370[i] = j;
                break;
            }
        }
        if (j == len) {
            D_8012B370[i] = -1;
        }
    }
}

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 pad2;
    /* 0x4 */ u32 unk4;
} Struct_8011B560;

extern Struct_8011B560 D_8011B560[];
extern void *asset_load(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D3524.s")
#else
// NONMATCHING: frame is 0x28 where the original has 0x20 (one extra stack slot)
s32 func_800D3524(s32 arg0) {
    Struct_8011B560 *p;
    s32 ret;

    p = &D_8011B560[arg0];
    ret = p->unk4;
    if (ret == 0) {
        ret = asset_load(p->unk0);
        p->unk4 = ret;
    }
    return ret;
}
#endif

extern u8 D_8011B562[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D3574.s")
#else
// NONMATCHING: code identical; 0.8f comes from .rodata instead of the late_rodata label D_80125B10 (16-byte padded block, shifts core2 rodata)
s32 func_800D3574(s32 arg0) {
    return (s32)((f32)(u32)D_8011B562[arg0 * 8] * 0.8f);
}
#endif

u8 func_800D35BC(s32 arg0) {
    return D_8011B562[arg0 * 8];
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D35D0.s")
#else
// NONMATCHING: branch-likely vs plain branches, `li v1,-1` hoisted, epilogue order
s32 func_800D35D0(s32 arg0, s32 arg1) {
    s32 ret = -1;

    if ((arg0 != 2) && (arg0 != 0) && (arg1 >= 0x61) && (arg1 < 0x7B)) {
        arg1 -= 0x20;
    }
    switch (arg0) {
        case 0:
            if ((arg1 >= 0x21) && (arg1 < 0x7B)) {
                ret = arg1 - 0x21;
            }
            break;
        case 1:
            if (arg1 < 0x80) {
                ret = D_8012B370[arg1];
                if (ret < 0) {
                    ret = -1;
                }
            }
            break;
        case 2:
            if ((arg1 > 0) && (arg1 < 0xFD)) {
                ret = arg1;
            }
            break;
        case 3:
            if ((arg1 >= 0x30) && (arg1 < 0x3B)) {
                ret = arg1 - 0x30;
            } else {
                ret = 0xB;
            }
            break;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D36A8.s")
#else
// NONMATCHING: lui at re-materialised for every store (original shares one lui per pair)
extern s32 D_8011B564;
extern s32 D_8011B56C;
extern s32 D_8011B574;
extern s32 D_8011B57C;
void func_800D36A8(void) {
    D_8011B56C = 0;
    D_8011B564 = 0;
    D_8011B574 = 0;
    D_8011B57C = 0;
}
#endif

extern s32 func_800D35D0(s32, s32);
extern s32 func_800D3524(s32);
extern s32 func_800D3574(s32);
extern s32 func_800B0D6C(void *, s32);

s32 func_800D36C4(s32 arg0, s32 arg1) {
    void *p;
    s32 x;

    x = func_800D35D0(arg0, arg1);
    p = (void *)func_800D3524(arg0);
    if ((x < 0) || (p == 0)) {
        return func_800D3574(arg0);
    }
    return ((u8 *)func_800B0D6C(p, x))[2];
}

extern s32 func_800D6C34(s32);

s32 func_800D3724(s32 arg0) {
    s32 ret;

    if (D_8011B560[arg0].unk4 != 0) {
        ret = func_800D6C34(D_8011B560[arg0].unk0);
    } else {
        ret = 1;
    }
    return ret;
}
