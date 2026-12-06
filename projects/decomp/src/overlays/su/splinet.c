#include "common.h"

typedef struct {
    f32 unk0[3][3];
    f32 unk24[3];
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36[4];
    s16 unk3E[3];
    f32 unk44;
    f32 unk48;
    s16 unk4C;
    s16 unk4E;
    u8 unk50[4];
    s32 unk54;
    u8 unk58;
} SplineT;

void ml_vec3f_copy(f32 dst[3], f32 src[3]);
f32 time_getDelta(void);
void flag_setValueFalse(s32);
s32 func_800DA9E4(s32, s32);
void susplinet_entrypoint_10(SplineT *arg0, f32 arg1);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
s32 susplinet_entrypoint_3(SplineT *arg0);
void func_80800D3C_susplinet(SplineT *arg0, f32 arg1);
u32 func_808011B8_susplinet(s32 arg0, s32 arg1);
u32 susplinet_entrypoint_18(s32 arg0, s32 arg1, s32 arg2);
f32 func_808007D0_susplinet(SplineT *arg0, f32 arg1, s16 *arg2, f32 *arg3);
void _mlspline_entrypoint_4(f32, s32, f32 *, f32 *);
void _mlspline_entrypoint_8(f32, s32, f32 *, f32 *);
void _mlspline_entrypoint_9(f32, s32, f32 *, f32 *);
s32 ml_vec3f_is_within_range(f32 *, f32 *, f32);
f32 ml_vec3f_distance(f32 *, f32 *);

void susplinet_entrypoint_0(SplineT *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 *p = (s16 *)((u8 *)arg0 + arg0->unk32);
    if (arg3) {
        p[arg1] |= arg2;
    } else if (p[arg1] & arg2) {
        p[arg1] -= arg2;
    }
}

s32 func_80800048_susplinet(SplineT *arg0, s32 arg1) {
    s16 *p = (s16 *)((u8 *)arg0 + arg0->unk32);
    return p[arg1] & 4;
}

s32 func_80800068_susplinet(SplineT *arg0, s32 arg1) {
    s16 *p = (s16 *)((u8 *)arg0 + arg0->unk32);
    return p[arg1] & 2;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/splinet/susplinet_entrypoint_1.s")
#else
// NONMATCHING: byte pointer held in $v1 instead of $v0 (register choice only)
u8 *susplinet_entrypoint_1(SplineT *arg0, s32 arg1, s32 arg2) {
    u8 *p = (u8 *)arg0 + arg1 / 8;

    if (arg2) {
        p[0x50] |= 1 << (arg1 & 7);
    } else {
        p[0x50] &= ~(1 << (arg1 & 7));
    }
    return p + 0x50;
}
#endif


s32 func_808000FC_susplinet(SplineT *arg0, s32 arg1) {
    return (arg0->unk50[arg1 / 8] & (1 << (arg1 & 7))) ? 1 : 0;
}

s32 susplinet_entrypoint_2(SplineT *arg0) {
    s16 *p = (s16 *)((u8 *)arg0 + arg0->unk30);
    return (f32)p[arg0->unk4E - 1] <= arg0->unk44;
}

s32 susplinet_entrypoint_3(SplineT *arg0) {
    s16 *p = (s16 *)((u8 *)arg0 + arg0->unk30);
    return p[arg0->unk4E - 1];
}

s32 susplinet_entrypoint_4(SplineT *arg0, f32 arg1) {
    if ((arg0->unk48 <= arg1) && (arg1 < time_getDelta() * 100.0f + arg0->unk44)) {
        return 1;
    }
    return 0;
}

s32 susplinet_entrypoint_5(SplineT *arg0, f32 arg1) {
    if (arg0->unk48 <= arg1 && arg1 < arg0->unk44) {
        return 1;
    }
    return 0;
}

s32 susplinet_entrypoint_6(SplineT *arg0) {
    return arg0->unk50[3];
}

void susplinet_entrypoint_7(SplineT *arg0, s32 arg1, f32 *arg2) {
    ml_vec3f_copy(arg2, arg0->unk0[arg1]);
}

f32 susplinet_entrypoint_8(SplineT *arg0, s32 arg1) {
    return arg0->unk24[arg1];
}

f32 susplinet_entrypoint_9(SplineT *arg0) {
    return arg0->unk44;
}

void susplinet_entrypoint_10(SplineT *arg0, f32 arg1) {
    s32 n = susplinet_entrypoint_3(arg0);

    if (arg1 < 0.0f) {
        arg1 = 0.0f;
    }
    if (arg0->unk54 & 2) {
        while ((f32)n < arg1) {
            arg1 -= (f32)n;
        }
    }
    arg0->unk44 = arg1;
}

void susplinet_entrypoint_11(SplineT *arg0, f32 arg1) {
    arg0->unk48 = arg1;
}

s16 *susplinet_entrypoint_12(SplineT *arg0) {
    return (s16 *)((u8 *)arg0 + arg0->unk30);
}

s16 *susplinet_entrypoint_13(SplineT *arg0) {
    return (s16 *)((u8 *)arg0 + arg0->unk34);
}

f32 *susplinet_entrypoint_14(SplineT *arg0, s32 arg1) {
    return (f32 *)((u8 *)arg0 + arg0->unk36[arg1]);
}

f32 *susplinet_entrypoint_15(SplineT *arg0, s32 arg1) {
    return (f32 *)((u8 *)arg0 + arg0->unk3E[arg1]);
}

s16 func_80800384_susplinet(SplineT *arg0, s16 arg1) {
    s16 *p = (s16 *)((u8 *)arg0 + arg0->unk30);
    s16 i = arg0->unk4C;

    while (arg1 < p[i] && i > 0) {
        i--;
    }
    while (p[i + 1] < arg1 && i < arg0->unk4E - 1) {
        i++;
    }
    arg0->unk4C = i;
    return i;
}

void susplinet_entrypoint_16(SplineT *arg0, f32 arg1, f32 arg2) {
    s16 *p = (s16 *)((u8 *)arg0 + arg0->unk30);
    s16 *q = (s16 *)((u8 *)arg0 + arg0->unk32);
    s16 i;
    s16 j;
    s16 k;

    i = func_80800384_susplinet(arg0, arg1);
    j = i + 1;
    k = j + 1;
    if (k >= arg0->unk4E) {
        susplinet_entrypoint_10(arg0, arg2);
    } else if (p[j] != p[k]) {
        susplinet_entrypoint_10(arg0, arg2);
    } else if (arg2 < p[j]) {
        susplinet_entrypoint_10(arg0, arg2);
    } else if (q[j] & 1) {
        if (!func_800DA9E4(0x644, 0)) {
            susplinet_entrypoint_10(arg0, p[j]);
        } else {
            susplinet_entrypoint_10(arg0, p[k] + 1);
        }
    } else {
        susplinet_entrypoint_10(arg0, arg2);
    }
}

f32 func_80800620_susplinet(SplineT *arg0, s16 *arg1, f32 arg2) {
    s32 pad;
    s16 *p = (s16 *)((u8 *)arg0 + arg0->unk30);

    arg1[1] = func_80800384_susplinet(arg0, (s16)arg2);
    arg1[0] = arg1[1] - 1;
    arg1[2] = arg1[1] + 1;
    if (!(arg0->unk54 & 2)) {
        if (arg1[2] >= arg0->unk4E) {
            arg1[2] = arg0->unk4E - 1;
        }
        arg1[3] = arg1[2] + 1;
        if (arg1[3] >= arg0->unk4E) {
            arg1[3] = arg0->unk4E - 1;
        }
        if (arg1[0] < 0) {
            arg1[0] = 0;
        }
    } else {
        if (arg1[2] >= arg0->unk4E) {
            arg1[2] = arg1[2] - arg0->unk4E + 1;
        }
        arg1[3] = arg1[2] + 1;
        if (arg1[3] >= arg0->unk4E) {
            arg1[3] = arg1[3] - arg0->unk4E + 1;
        }
        if (arg1[0] < 0) {
            arg1[0] = arg1[0] + arg0->unk4E - 1;
        }
    }
    if (func_80800048_susplinet(arg0, arg1[1])) {
        arg1[0] = arg1[1];
    }
    if (func_80800068_susplinet(arg0, arg1[2])) {
        arg1[3] = arg1[2];
    }
    return ml_map_f(arg2, p[arg1[1]], p[arg1[2]], 0.333f, 0.666f);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/splinet/func_808007D0_susplinet.s")
#else
// NONMATCHING: registers (extra s7/f26), hoisted float constants (29.0f, 0.01f), mul scheduling, loop bound in a register, .rodata vs R_ labels
f32 func_808007D0_susplinet(SplineT *arg0, f32 arg1, s16 *arg2, f32 *arg3) {
    s16 *q;
    s16 *p;
    f32 arr[30];
    f32 sp98[3];
    f32 spA4[3];
    f32 dp;
    f32 k1;
    f32 k2;
    f32 m;
    f32 u;
    f32 x;
    f32 h;
    f32 v1;
    f32 f2;
    f32 frac;
    s32 i;
    s32 j;

    q = (s16 *)((u8 *)arg0 + arg0->unk34);
    p = (s16 *)((u8 *)arg0 + arg0->unk30);
    if ((f32)p[arg2[2]] <= arg1) {
        return 0.666f;
    }
    if (arg1 <= (f32)p[arg2[1]]) {
        return 0.333f;
    }
    if (ml_vec3f_is_within_range(&arg3[3], &arg3[6], 25.0f)) {
        return ml_map_f(arg1, (f32)p[arg2[1]], (f32)p[arg2[2]], 0.333f, 0.666f);
    }
    for (i = 0; i < 30; i++) {
        _mlspline_entrypoint_4(ml_map_f((f32)i, 0.0f, 29.0f, 0.333f, 0.666f), 4, arg3, spA4);
        if (i > 0) {
            arr[i] = arr[i - 1] + ml_vec3f_distance(sp98, spA4);
        } else {
            arr[i] = 0.0f;
        }
        ml_vec3f_copy(sp98, spA4);
    }
    k1 = (f32)q[arg2[1]] * 0.01f;
    k2 = (f32)q[arg2[2]] * 0.01f;
    dp = (f32)p[arg2[2]] - (f32)p[arg2[1]];
    m = (arr[29] * 4.0f / dp - k1 - k2) * 0.5f;
    u = ml_map_f(arg1, (f32)p[arg2[1]], (f32)p[arg2[2]], 0.0f, 1.0f);
    if (u < 0.5f) {
        h = 0.5f * dp;
        v1 = ml_map_f(arg1, (f32)p[arg2[1]], (f32)p[arg2[1]] + h, k1, m);
        frac = ml_map_f(arg1, (f32)p[arg2[1]], (f32)p[arg2[1]] + h, 0.0f, 1.0f);
        f2 = k1;
    } else {
        h = 0.5f * dp;
        v1 = ml_map_f(arg1, (f32)p[arg2[1]] + h, (f32)p[arg2[2]], m, k2);
        frac = ml_map_f(arg1, (f32)p[arg2[1]] + h, (f32)p[arg2[2]], 0.0f, 1.0f);
        f2 = m;
    }
    if (v1 < f2) {
        x = (f2 + v1) * 0.25f * dp * frac;
    } else {
        x = (v1 + f2) * 0.25f * dp * frac;
    }
    if (0.5f <= u) {
        x = x + 0.25f * dp * (k1 + m);
    }
    for (j = 0; j < 28; j++) {
        if (!(arr[j + 1] < x)) {
            break;
        }
    }
    x = ml_map_f(x, arr[j], arr[j + 1], (f32)j * 0.03448275849f, (f32)(j + 1) * 0.03448275849f);
    return ml_map_f(x, 0.0f, 1.0f, 0.333f, 0.666f);
}
#endif

void func_800F0EF0(s32, f32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/splinet/func_80800D3C_susplinet.s")
#else
// NONMATCHING: registers (s1-s4 assigned differently), frame 216 vs 224 and spill slots, multu/mflo scheduling in the hoisted offsets
void func_80800D3C_susplinet(SplineT *arg0, f32 arg1) {
    s16 *q;
    s16 *p;
    f32 *ptr0Buf[4];
    f32 *ptr1Buf[3];
    s16 idx[4];
    f32 res[4];
    f32 vec3[3];
    f32 vec2[3];
    f32 vec1[3];
    f32 vec0[3];
    f32 *dst;
    s32 i;
    s32 off0;
    s32 off1;
    s32 off2;
    s32 off3;
    f32 f;
    f32 t;

    q = (s16 *)((u8 *)arg0 + arg0->unk34);
    p = (s16 *)((u8 *)arg0 + arg0->unk30);
    t = (f32)p[arg0->unk4E - 1];
    if (t < arg1) {
        arg1 = t;
    } else {
        t = (f32)p[0];
        if (arg1 < t) {
            arg1 = t;
        }
    }
    for (i = 0; i < arg0->unk50[1]; i++) {
        ptr0Buf[i] = (f32 *)(arg0->unk36[i] + (s32)arg0);
    }
    for (i = 0; i < arg0->unk50[2]; i++) {
        ptr1Buf[i] = (f32 *)(arg0->unk3E[i] + (s32)arg0);
    }
    if (arg0->unk4E >= 4) {
        i = 0;
        f = func_80800620_susplinet(arg0, idx, arg1);
        if (idx[0] != idx[1] && p[idx[0]] == p[idx[1]] && susplinet_entrypoint_5(arg0, (f32)p[idx[1]])) {
            arg0->unk50[3] = 1;
        } else {
            arg0->unk50[3] = 0;
        }
        off0 = (idx[0] * 3) << 2;
        off1 = (idx[1] * 3) << 2;
        off2 = (idx[2] * 3) << 2;
        off3 = (idx[3] * 3) << 2;
        dst = (f32 *)arg0;
        for (i = 0; i < arg0->unk50[1]; i++) {
            ml_vec3f_copy(vec0, (f32 *)((u8 *)ptr0Buf[i] + off0));
            ml_vec3f_copy(vec1, (f32 *)((u8 *)ptr0Buf[i] + off1));
            ml_vec3f_copy(vec2, (f32 *)((u8 *)ptr0Buf[i] + off2));
            ml_vec3f_copy(vec3, (f32 *)((u8 *)ptr0Buf[i] + off3));
            if (i == 0 && *q != -1) {
                f = func_808007D0_susplinet(arg0, arg1, idx, vec0);
            }
            if (func_808000FC_susplinet(arg0, i)) {
                func_800F0EF0(4, vec0);
            }
            _mlspline_entrypoint_4(f, 4, vec0, dst);
            if (i == 0) {
                _mlspline_entrypoint_8(f, 4, vec0, dst + 6);
            }
            dst += 3;
        }
        dst = arg0->unk24;
        for (i = 0; i < arg0->unk50[2]; i++) {
            res[0] = ptr1Buf[i][idx[0]];
            res[1] = ptr1Buf[i][idx[1]];
            res[2] = ptr1Buf[i][idx[2]];
            res[3] = ptr1Buf[i][idx[3]];
            _mlspline_entrypoint_9(f, 4, res, dst);
            dst++;
        }
    }
}
#endif

void susplinet_entrypoint_17(SplineT *arg0) {
    arg0->unk58 = 1;
    func_80800D3C_susplinet(arg0, arg0->unk44);
    arg0->unk58 = 0;
}

void func_8080111C_susplinet(SplineT *arg0) {
    s32 i;
    s32 off;

    arg0->unk30 = sizeof(SplineT);
    off = sizeof(SplineT) + arg0->unk4E * sizeof(s16);
    arg0->unk32 = off;
    off += arg0->unk4E * sizeof(s16);
    for (i = 0; i < arg0->unk50[1]; i++) {
        arg0->unk36[i] = off;
        off += arg0->unk4E * sizeof(f32[3]);
    }
    for (i = 0; i < arg0->unk50[2]; i++) {
        arg0->unk3E[i] = off;
        off += arg0->unk4E * sizeof(f32);
    }
    arg0->unk34 = off;
}

u32 func_808011B8_susplinet(s32 arg0, s32 arg1) {
    return arg0 * 12 + arg1 * 4 + 6;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/splinet/susplinet_entrypoint_18.s")
#else
// NONMATCHING: mflo/addiu write $v0 instead of $v1 (register choice only)
u32 susplinet_entrypoint_18(s32 arg0, s32 arg1, s32 arg2) {
    u32 n = func_808011B8_susplinet(arg1, arg2);

    return arg0 * n + 0x5C;
}
#endif

void susplinet_entrypoint_19(SplineT *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 *p;
    s16 *q;
    s32 i;

    arg0->unk4E = arg1;
    arg0->unk50[1] = arg2;
    arg0->unk50[2] = arg3;
    arg0->unk50[0] = 0;
    arg0->unk4C = 0;
    arg0->unk58 = 0;
    arg0->unk44 = 0.0f;
    arg0->unk48 = 0.0f;
    func_8080111C_susplinet(arg0);
    p = (s16 *)((u8 *)arg0 + arg0->unk32);
    q = (s16 *)((u8 *)arg0 + arg0->unk34);
    for (i = 0; i < arg1; i++) {
        p[i] = 0;
        q[i] = -1;
    }
    flag_setValueFalse(0x644);
}
