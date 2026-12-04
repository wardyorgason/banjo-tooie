#include "common.h"

f32 ml_vec3f_magnitude(f32 *);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
f32 mlAbsF(f32);

void mlspline_entrypoint_0(f32, u8, f32 *, f32 *);
void mlspline_entrypoint_1(f32, u8, f32 *, f32 *);
void mlspline_entrypoint_2(f32, u8, f32 *, f32 *);
void mlspline_entrypoint_3(f32, u8, f32 *, f32 *);
void mlspline_entrypoint_6(f32, u8, f32 *, f32 *);
void mlspline_entrypoint_7(f32, u8, f32 *, f32 *);
f32 func_8080145C_mlspline(void *, u8, f32 *, void *, f32);
f32 func_80801488_mlspline(f32 *, s32, f32, f32, s32, f32, s32);
f32 mlspline_entrypoint_11(s32, f32 *, f32, f32, s32);
f32 mlspline_entrypoint_12(s32, f32 *, f32, f32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_0.s")
#else
// NONMATCHING: src/dst registers swapped (v1/a0) and instruction order
void mlspline_entrypoint_0(f32 arg0, u8 arg1, f32 *arg2, f32 *arg3) {
    f32 *src;
    f32 *dst;
    s32 i;

    src = arg2;
    dst = arg3;
    for (i = 0; i < 3; i++) {
        dst[i] = (src[i + 3] - src[i]) * arg0 + src[i];
    }
}
#endif

void mlspline_entrypoint_1(f32 arg0, u8 arg1, f32 *arg2, f32 *arg3) {
    f32 a;
    f32 b;

    a = arg2[0];
    b = arg2[1];
    *arg3 = (b - a) * arg0 + a;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_2.s")

void mlspline_entrypoint_3(f32 arg0, u8 arg1, f32 *arg2, f32 *arg3) {
    f32 a = arg2[0];
    f32 b = arg2[1];
    f32 c = arg2[2];

    *arg3 = (((c + a) - (b + b)) * (arg0 + arg0) + ((4.0f * b - 3.0f * a) - c)) * arg0 + a;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_4.s")
#else
// NONMATCHING: frame/spill slots, registers and scheduling; loop (d) is not rotated/peeled like the original, entry test on idx is slti 12 on a byte offset
extern f32 ml_clamp_f(f32, f32, f32);
extern void ml_vec3f_copy(f32 *, f32 *);

void mlspline_entrypoint_4(f32 arg0, s32 arg1, f32 *arg2, f32 *arg3) {
    f32 x;
    f32 t;
    f32 *p;
    s32 idx;
    s32 i;
    s32 last;

    last = arg1 - 1;
    x = ml_clamp_f(arg0, 0.0f, 1.0f) * (f32)last;
    idx = (s32)x;
    t = x - (f32)idx;
    if (idx == 0) {
        for (i = idx * 4; i < 12; i += 4) {
            p = (f32 *)((u8 *)arg2 + i);
            *(f32 *)((u8 *)arg3 + i) = ((p[6] - p[0]) * 0.5f + (p[0] - p[3]) * 1.5f) * t + (((p[3] + p[3]) - p[6] * 0.5f) - 1.5f * p[0]);
            *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
            *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + (p[3] - p[0]) * 0.5f;
            *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
            *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + p[0];
        }
    } else if (arg1 == idx + 1) {
        ml_vec3f_copy(arg3, arg2 + (arg1 - 1) * 3);
    } else {
        arg2 += (idx - 1) * 3;
        if (arg1 == idx + 2) {
            for (i = 0; i != 12; i += 4) {
                p = (f32 *)((u8 *)arg2 + i);
                *(f32 *)((u8 *)arg3 + i) = ((p[6] - p[0]) * 0.5f + (p[3] - p[6]) * 1.5f) * t + ((p[0] - p[3] * 2.5f) + p[6] * 1.5f);
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + (p[6] - p[0]) * 0.5f;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + p[3];
            }
        } else {
            for (i = 0; i != 12; i += 4) {
                p = (f32 *)((u8 *)arg2 + i);
                *(f32 *)((u8 *)arg3 + i) = ((p[9] - p[0]) * 0.5f + (p[3] - p[6]) * 1.5f) * t + (((p[0] - p[3] * 2.5f) + (p[6] + p[6])) - p[9] * 0.5f);
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + (p[6] - p[0]) * 0.5f;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + p[3];
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_5.s")
#else
// NONMATCHING: frame/regs/scheduling, 1/6 and 2/3 literals from .rodata not R_ labels; general-case loop is not rotated like the original
extern f32 ml_clamp_f(f32, f32, f32);
extern void ml_vec3f_copy(f32 *, f32 *);

void mlspline_entrypoint_5(f32 arg0, s32 arg1, f32 *arg2, f32 *arg3) {
    f32 x;
    f32 t;
    f32 *p;
    s32 idx;
    s32 i;

    x = ml_clamp_f(arg0, 0.0f, 1.0f) * (f32)(arg1 - 1);
    idx = (s32)x;
    t = x - (f32)idx;
    if (idx == 0) {
        for (i = idx * 4; i < 12; i += 4) {
            p = (f32 *)((u8 *)arg2 + i);
            *(f32 *)((u8 *)arg3 + i) = ((p[6] - p[0]) * 0.16666667f - (p[3] - p[0]) * 0.5f) * t + (p[3] - p[0]) * 0.5f;
            *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
            *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + (p[3] - p[0]) * 0.5f;
            *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
            *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + (p[0] * 5.0f + p[3]) * 0.16666667f;
        }
    } else if (arg1 == idx + 1) {
        ml_vec3f_copy(arg3, arg2 + arg1 * 3 - 3);
    } else {
        arg2 += (idx - 1) * 3;
        if (arg1 == idx + 2) {
            for (i = 0; i != 12; i += 4) {
                p = (f32 *)((u8 *)arg2 + i);
                *(f32 *)((u8 *)arg3 + i) = ((p[6] - p[0]) * 0.16666667f + (p[3] - p[6]) * 0.5f) * t + ((p[0] + p[6]) * 0.5f - p[3]);
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + (p[6] - p[0]) * 0.5f;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + ((p[0] + p[6]) * 0.16666667f + p[3] * 0.66666669f);
            }
        } else {
            for (i = 0; i != 3; i++) {
                p = arg2 + i;
                arg3[i] = ((p[9] - p[0]) * 0.16666667f + (p[3] - p[6]) * 0.5f) * t + ((p[0] + p[6]) * 0.5f - p[3]);
                arg3[i] = arg3[i] * t;
                arg3[i] = arg3[i] + (p[6] - p[0]) * 0.5f;
                arg3[i] = arg3[i] * t;
                arg3[i] = arg3[i] + ((p[0] + p[6]) * 0.16666667f + p[3] * 0.66666669f);
            }
        }
    }
}
#endif

void mlspline_entrypoint_6(f32 arg0, u8 arg1, f32 *arg2, f32 *arg3) {
    ml_getdiff_vec3f(arg3, arg2 + 3, arg2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_7.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_8.s")
#else
// NONMATCHING: frame/regs (original uses one more constant register), scheduling, loop rotation of the unrolled cases
extern f32 ml_clamp_f(f32, f32, f32);

void mlspline_entrypoint_8(f32 arg0, s32 arg1, f32 *arg2, f32 *arg3) {
    f32 x;
    f32 t;
    f32 *p;
    s32 idx;
    s32 i;

    x = ml_clamp_f(arg0, 0.0f, 1.0f) * (f32)(arg1 - 1);
    idx = (s32)x;
    t = x - (f32)idx;
    if (idx == 0) {
        for (i = idx * 4; i < 12; i += 4) {
            p = (f32 *)((u8 *)arg2 + i);
            *(f32 *)((u8 *)arg3 + i) = ((p[0] - p[3]) * 4.5f + 1.5f * (p[6] - p[0])) * t + ((4.0f * p[3] - p[6]) - 3.0f * p[0]);
            *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
            *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + 0.5f * (p[3] - p[0]);
        }
    } else {
        arg2 += (idx - 1) * 3;
        if (arg1 == idx + 1) {
            for (i = 0; i != 12; i += 4) {
                p = (f32 *)((u8 *)arg2 + i);
                *(f32 *)((u8 *)arg3 + i) = (p[3] - p[0]) * 0.5f;
            }
        } else if (arg1 == idx + 2) {
            for (i = 0; i != 12; i += 4) {
                p = (f32 *)((u8 *)arg2 + i);
                *(f32 *)((u8 *)arg3 + i) = ((p[3] - p[6]) * 4.5f + 1.5f * (p[6] - p[0])) * t + (((p[0] + p[0]) - 5.0f * p[3]) + 3.0f * p[6]);
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + 0.5f * (p[6] - p[0]);
            }
        } else {
            for (i = 0; i != 12; i += 4) {
                p = (f32 *)((u8 *)arg2 + i);
                *(f32 *)((u8 *)arg3 + i) = ((p[3] - p[6]) * 4.5f + 1.5f * (p[9] - p[0])) * t + ((((p[0] + p[0]) - 5.0f * p[3]) + 4.0f * p[6]) - p[9]);
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + 0.5f * (p[6] - p[0]);
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_9.s")
#else
// NONMATCHING: frame/spill slots, registers, scheduling; arg1-1 computed after the clamp call; loop (d) not rotated like the original
extern f32 ml_clamp_f(f32, f32, f32);

void mlspline_entrypoint_9(f32 arg0, s32 arg1, f32 *arg2, f32 *arg3) {
    f32 x;
    f32 t;
    f32 *p;
    s32 idx;
    s32 i;

    x = ml_clamp_f(arg0, 0.0f, 1.0f) * (f32)(arg1 - 1);
    idx = (s32)x;
    t = x - (f32)idx;
    if (idx == 0) {
        for (i = idx * 4; i < 4; i += 4) {
            p = (f32 *)((u8 *)arg2 + i);
            *(f32 *)((u8 *)arg3 + i) = ((p[2] - p[0]) * 0.5f + (p[0] - p[1]) * 1.5f) * t + (((p[1] + p[1]) - p[2] * 0.5f) - 1.5f * p[0]);
            *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
            *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + (p[1] - p[0]) * 0.5f;
            *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
            *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + p[0];
        }
    } else if (arg1 == idx + 1) {
        arg3[0] = arg2[arg1 - 1];
    } else {
        arg2 += idx - 1;
        if (arg1 == idx + 2) {
            for (i = 0; i != 4; i += 4) {
                p = (f32 *)((u8 *)arg2 + i);
                *(f32 *)((u8 *)arg3 + i) = ((p[2] - p[0]) * 0.5f + (p[1] - p[2]) * 1.5f) * t + ((p[0] - p[1] * 2.5f) + p[2] * 1.5f);
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + (p[2] - p[0]) * 0.5f;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + p[1];
            }
        } else {
            for (i = 0; i != 4; i += 4) {
                p = (f32 *)((u8 *)arg2 + i);
                *(f32 *)((u8 *)arg3 + i) = ((p[3] - p[0]) * 0.5f + (p[1] - p[2]) * 1.5f) * t + (((p[0] - p[1] * 2.5f) + (p[2] + p[2])) - p[3] * 0.5f);
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + (p[2] - p[0]) * 0.5f;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + p[1];
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_10.s")
#else
// NONMATCHING: frame/spill slots, registers (original keeps t in $f20, loop bound 3 in a1), scheduling
extern f32 ml_clamp_f(f32, f32, f32);

void mlspline_entrypoint_10(f32 arg0, s32 arg1, f32 *arg2, f32 *arg3) {
    f32 x;
    f32 t;
    f32 *p;
    s32 idx;
    s32 i;

    x = ml_clamp_f(arg0, 0.0f, 1.0f) * (f32)(arg1 - 1);
    idx = (s32)x;
    t = x - (f32)idx;
    if (idx == 0) {
        for (i = idx * 4; i < 12; i += 4) {
            p = (f32 *)((u8 *)arg2 + i);
            *(f32 *)((u8 *)arg3 + i) = ((p[6] - p[0]) * 0.5f - (p[3] - p[0]) * 1.5f) * t + (p[3] - p[0]);
            *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
            *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + (p[3] - p[0]) * 0.5f;
        }
    } else {
        arg2 += (idx - 1) * 3;
        if (arg1 == idx + 1) {
            for (i = 0; i != 12; i += 4) {
                p = (f32 *)((u8 *)arg2 + i);
                *(f32 *)((u8 *)arg3 + i) = (p[3] - p[0]) * 0.5f;
            }
        } else if (arg1 == idx + 2) {
            for (i = 0; i != 12; i += 4) {
                p = (f32 *)((u8 *)arg2 + i);
                *(f32 *)((u8 *)arg3 + i) = ((p[3] - p[6]) * 1.5f + (p[6] - p[0]) * 0.5f) * t + ((p[0] + p[6]) - (p[3] + p[3]));
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + (p[6] - p[0]) * 0.5f;
            }
        } else {
            for (i = 0; i != 12; i += 4) {
                p = (f32 *)((u8 *)arg2 + i);
                *(f32 *)((u8 *)arg3 + i) = ((p[3] - p[6]) * 1.5f + (p[9] - p[0]) * 0.5f) * t + ((p[0] + p[6]) - (p[3] + p[3]));
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) * t;
                *(f32 *)((u8 *)arg3 + i) = *(f32 *)((u8 *)arg3 + i) + (p[6] - p[0]) * 0.5f;
            }
        }
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/func_8080145C_mlspline.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/func_80801488_mlspline.s")

f32 mlspline_entrypoint_11(s32 arg0, f32 *arg1, f32 arg2, f32 arg3, s32 arg4) {
    f32 res;

    res = func_80801488_mlspline(arg1, arg0, arg2, arg3, 0x800, 0.001f, arg4);
    return mlAbsF(res);
}

f32 mlspline_entrypoint_12(s32 arg0, f32 *arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5) {
    f32 res;

    res = func_80801488_mlspline(arg1, arg0, arg2, arg3, arg4, 0.001f, arg5);
    return mlAbsF(res);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_13.s")
