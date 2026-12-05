#include "common.h"

f32 ml_vec3f_magnitude(f32 *);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
f32 mlAbsF(f32);

typedef void (*MlSplineEvalFn)(void *, s32, f32 *, f32 *);

void mlspline_entrypoint_0(f32, u8, f32 *, f32 *);
void mlspline_entrypoint_1(f32, u8, f32 *, f32 *);
void mlspline_entrypoint_2(f32, u8, f32 *, f32 *);
void mlspline_entrypoint_3(f32, u8, f32 *, f32 *);
void mlspline_entrypoint_6(f32, u8, f32 *, f32 *);
void mlspline_entrypoint_7(f32, u8, f32 *, f32 *);
f32 func_8080145C_mlspline(void *, s32, f32 *, MlSplineEvalFn, f32);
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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_2.s")
#else
// NONMATCHING: original stores the first intermediate to arg3[i] and reloads it (dead store/reload) before the *arg0 multiply; mine keeps it in $f8; loop counter register also differs
void mlspline_entrypoint_2(f32 arg0, u8 arg1, f32 *arg2, f32 *arg3) {
    f32 a;
    f32 b;
    f32 c;
    s32 i;

    for (i = 0; i < 3; i++) {
        a = arg2[i];
        b = arg2[i + 3];
        c = arg2[i + 6];
        arg3[i] = ((c + a) - (b + b)) * (arg0 + arg0) + ((4.0f * b - 3.0f * a) - c);
        arg3[i] = arg3[i] * arg0;
        arg3[i] = arg3[i] + a;
    }
}
#endif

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_7.s")
#else
// NONMATCHING: same arithmetic and loop; loop-counter register/direction differs (originals counts a byte offset in v1 up to 12, mine counts v0 up to 3) and src/dst pointer register assignment is swapped
void mlspline_entrypoint_7(f32 arg0, u8 arg1, f32 *arg2, f32 *arg3) {
    f32 a;
    f32 b;
    f32 c;
    s32 i;

    for (i = 0; i < 3; i++) {
        a = arg2[i];
        b = arg2[i + 3];
        c = arg2[i + 6];
        arg3[i] = (a - (b + b) + c) * (4.0f * arg0) + ((4.0f * b - 3.0f * a) - c);
    }
}
#endif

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/func_8080145C_mlspline.s")
#else
// NONMATCHING: two extra argument home stores (a0 at sp+0x28, a3 at sp+0x34) and a temp move before jalr; same call, args, local at sp+0x1C, frame 0x28
f32 func_8080145C_mlspline(void *arg0, s32 arg1, f32 *arg2, MlSplineEvalFn arg3, f32 arg4) {
    f32 sp1C[3];

    arg3(arg3, arg1, arg2, sp1C);
    return ml_vec3f_magnitude(sp1C);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/func_80801488_mlspline.s")
#else
// NONMATCHING: floats arg2/arg3 spilled to the frame instead of kept in $f26/$f22, frame 0xB8 vs 0x88, register choices, scheduling, and the outer loop's branch-likely; same 8 calls in the same order, same constants, trip counts and return value
f32 func_80801488_mlspline(f32 *arg0, s32 arg1, f32 arg2, f32 arg3, s32 arg4, f32 arg5, s32 arg6) {
    f32 span;
    f32 h;
    f32 step;
    f32 sum;
    f32 a;
    f32 b;
    f32 m;
    f32 p;
    f32 s;
    f32 t;
    f32 prev;
    f32 est;
    s32 n;
    s32 i;
    s32 cnt;

    span = arg3 - arg2;
    h = span * 0.166666657f;
    a = func_8080145C_mlspline(arg0, arg1, arg0, (MlSplineEvalFn)arg6, arg2);
    b = func_8080145C_mlspline(arg0, arg1, arg0, (MlSplineEvalFn)arg6, arg3);
    step = span * 0.5f;
    m = func_8080145C_mlspline(arg0, arg1, arg0, (MlSplineEvalFn)arg6, arg2 + step);
    s = 0.0f;
    sum = b + a;
    t = (sum + 2.0f * m) * h;
    prev = t + t;
    p = m;
    if (arg4 >= 2) {
        if (mlAbsF(t) > 0.0f && mlAbsF((t - prev) / t) > arg5) {
            n = 2;
            for (;;) {
                cnt = n;
                n = n * 2;
                h = h * 0.5f;
                step = step * 0.5f;
                s = s + p;
                p = 0.0f;
                for (i = 1; i < n; i += 2) {
                    p += func_8080145C_mlspline(arg0, arg1, arg0, (MlSplineEvalFn)arg6, arg2 + (f32)i * step);
                }
                prev = t;
                est = (2.0f * s + sum + 4.0f * p) * h;
                t = est;
                if (cnt >= arg4) {
                    break;
                }
                if (!(mlAbsF(est) > 0.0f) || !(mlAbsF((est - prev) / est) > arg5)) {
                    break;
                }
            }
        }
    }
    if (arg1 >= 4) {
        t = t * (f32)(arg1 - 1);
    }
    return t;
}
#endif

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/spline/mlspline_entrypoint_13.s")
#else
// NONMATCHING: register allocation (original keeps off in $f30 and reloads t0 from the stack), stack slots, 0.01f from .rodata not R_ label
typedef void (*SplineEvalFn)(f32, s32, s32 *, f32 *);

#define SPL_LEN(a, b) func_80801488_mlspline((f32 *)pts, n, (a), (b), 0x400, 0.01f, (s32)cb)

f32 mlspline_entrypoint_13(s32 n, s32 *pts, f32 t0, f32 target, f32 off, SplineEvalFn cb) {
    f32 vec[3];
    f32 len;
    f32 t;
    f32 cand;
    f32 ratio;
    f32 step;
    f32 cnt;
    f32 d;
    s32 done;
    s32 iter;
    s32 segs;

    done = 0;
    if (n >= 4) {
        segs = n - 1;
    } else {
        segs = 1;
    }
    iter = 0;
    if (mlAbsF(target) < 0.01f) {
        return t0;
    }
    cb(t0, n, pts, vec);
    cnt = (f32)segs;
    ratio = target / (ml_vec3f_magnitude(vec) * cnt);
    d = mlAbsF(target);
    cand = t0 + ratio;
    do {
        t = cand;
        if (ratio > 0.0f) {
            if (cand >= 1.0f) {
                if (off == 1.0f) {
                    t = 1.0f;
                    len = SPL_LEN(t0, 1.0f);
                    if (len < target) {
                        done = 1;
                    }
                } else {
                    t = cand + off;
                    t = t - (f32)(s32)t;
                    len = SPL_LEN(t0, 1.0f);
                    len = len + SPL_LEN(1.0f, t);
                }
            } else {
                len = SPL_LEN(t0, cand);
            }
        } else if (off == 1.0f) {
            if (cand < 0.0f) {
                t = 0.0f;
                len = SPL_LEN(t0, 0.0f);
                if (target < len) {
                    done = 1;
                }
            } else {
                len = SPL_LEN(t0, cand);
            }
        } else if (cand < off) {
            t = cand - off;
            t = t - (f32)(s32)t;
            t = t + 1.0f;
            len = SPL_LEN(t0, off);
            len = len + SPL_LEN(1.0f, t);
        } else {
            len = SPL_LEN(t0, cand);
        }
        if (!done) {
            if (mlAbsF(len - d) > 0.01f) {
                cb(t, n, pts, vec);
                step = (len - target) / (ml_vec3f_magnitude(vec) * cnt);
                cand = t - step;
                if (mlAbsF(step) < 0.000001f) {
                    done = 1;
                }
                if (ratio > 0.0f) {
                    if (cand < t0) {
                        cand = cand + (1.0f - off);
                    }
                } else if (t0 < cand) {
                    cand = cand - (1.0f - off);
                }
            } else {
                done = 1;
            }
        }
        iter++;
    } while (!done && iter < 10);
    return t;
}

#undef SPL_LEN
#endif
