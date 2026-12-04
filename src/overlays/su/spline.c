#include "common.h"

extern void ml_vec3f_copy(f32 *, f32 *);
extern s32 ml_vec3f_is_equal(f32 *, f32 *);
extern f32 ml_vec3f_distance(f32 *, f32 *);
extern s32 suspline_entrypoint_1(void *);
extern u32 suspline_entrypoint_18(s32, s32, s32);
extern void suspline_entrypoint_19(void *, s32, s32, s32, s32, s32);
extern u32 *func_80100074(void *, u32, u32);
extern void *actor_getAdditionalMem(void *, u32);
extern void ml_vec3f_clear(f32 *);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern f32 time_getDelta(void);
extern void func_800F0EF0(s32, f32 *);
extern s32 func_80800074_suspline(void *, s32);
extern s32 func_808000B4_suspline(void *, s32);
extern s32 func_80800C8C_suspline(void *);
extern void _mlspline_entrypoint_0(f32, s32, f32 *, f32 *);
extern void _mlspline_entrypoint_1(f32, s32, f32 *, f32 *);
extern void _mlspline_entrypoint_2(f32, s32, f32 *, f32 *);
extern void _mlspline_entrypoint_3(f32, s32, f32 *, f32 *);
extern void _mlspline_entrypoint_4(f32, s32, f32 *, f32 *);
extern u8 _mlspline_entrypoint_6[];
extern u8 _mlspline_entrypoint_7[];
extern u8 _mlspline_entrypoint_8[];
extern f32 _mlspline_entrypoint_13(s32, s32 *, f32, f32, f32, s32);
extern void _mlspline_entrypoint_9(f32, s32, f32 *, f32 *);
extern f32 func_80800224_suspline(void *, f32 *, s16 *);
extern void suspline_entrypoint_13(void *);
extern void suspline_entrypoint_14(void *);
extern void suspline_entrypoint_15(void *, f32);
extern void suspline_entrypoint_17(void *);

typedef struct {
    /* 0x00 */ u8 pad0[0x3C];
    /* 0x3C */ f32 unk3C[3];
    /* 0x48 */ f32 unk48[3];
    /* 0x54 */ f32 unk54;
    /* 0x58 */ f32 unk58;
    /* 0x5C */ f32 unk5C;
    /* 0x60 */ f32 unk60;
    /* 0x64 */ f32 unk64;
    /* 0x68 */ s16 unk68[4];
    /* 0x70 */ s16 unk70[4];
    /* 0x78 */ s16 unk78;
    /* 0x7A */ s16 unk7A;
    /* 0x7C */ s16 unk7C;
    /* 0x7E */ u8 unk7E;
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ u8 unk81;
    /* 0x82 */ u8 unk82;
    /* 0x83 */ u8 unk83;
    /* 0x84 */ u8 unk84;
    /* 0x85 */ u8 unk85;
    /* 0x86 */ u8 unk86;
    /* 0x87 */ u8 unk87;
    /* 0x88 */ u8 unk88;
    /* 0x89 */ u8 unk89;
    /* 0x8A */ u8 unk8A;
    /* 0x8B */ u8 unk8B;
} Suspline;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_0.s")
#else
// NONMATCHING: pointer temp in $v1 instead of $v0 (register choice only)
u8 *suspline_entrypoint_0(void *arg0, s32 arg1, s32 arg2) {
    u8 *p = (u8 *)arg0 + arg1 / 8;
    if (arg2 != 0) {
        p[0x7E] |= 1 << (arg1 & 7);
    } else {
        p[0x7E] &= ~(1 << (arg1 & 7));
    }
    return p + 0x7E;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/func_80800074_suspline.s")
#else
// NONMATCHING: shift/andi setup hoisted above the /8 sign fixup; 2-exit return order
s32 func_80800074_suspline(void *arg0, s32 arg1) {
    s32 ret = 0;
    if (*(u8 *)((u8 *)arg0 + arg1 / 8 + 0x7E) & (1 << (arg1 & 7))) {
        ret = 1;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/func_808000B4_suspline.s")
#else
// NONMATCHING: shift/andi setup hoisted above the /8 sign fixup; 2-exit return order
s32 func_808000B4_suspline(void *arg0, s32 arg1) {
    s32 ret = 0;
    if (*(u8 *)((u8 *)arg0 + arg1 / 8 + 0x87) & (1 << (arg1 & 7))) {
        ret = 1;
    }
    return ret;
}
#endif

s32 suspline_entrypoint_1(void *arg0) {
    return 0.99f <= *(f32 *)((u8 *)arg0 + 0x58);
}

s32 suspline_entrypoint_2(void *arg0, f32 arg1) {
    if (*(f32 *)((u8 *)arg0 + 0x5C) <= arg1 && arg1 < *(f32 *)((u8 *)arg0 + 0x58)) {
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_3.s")
#else
// NONMATCHING: arg0 spilled/reloaded instead of kept in $a3; temp registers shifted by one
void suspline_entrypoint_3(void *arg0, s32 arg1, f32 *arg2) {
    arg1 = (arg1 * 4 - arg1) * 4;
    ml_vec3f_copy(arg2, (f32 *)((u8 *)arg0 + arg1));
}
#endif

f32 suspline_entrypoint_4(void *arg0, s32 arg1) {
    return *(f32 *)((u8 *)arg0 + (arg1 << 2) + 0x30);
}

void suspline_entrypoint_5(f32 *arg0, f32 *arg1) {
    ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x3C), arg1);
}

f32 suspline_entrypoint_6(void *arg0) {
    return *(f32 *)((u8 *)arg0 + 0x58);
}

u8 suspline_entrypoint_7(void *arg0) {
    return *(u8 *)((u8 *)arg0 + 0x8B);
}

void suspline_entrypoint_8(void *arg0, f32 arg1) {
    *(f32 *)((u8 *)arg0 + 0x58) = arg1;
}

void suspline_entrypoint_9(void *arg0, f32 arg1) {
    *(f32 *)((u8 *)arg0 + 0x5C) = arg1;
}

s32 suspline_entrypoint_10(void *arg0, s32 arg1) {
    return (s32)((u8 *)arg0 + *(s16 *)((u8 *)arg0 + (arg1 << 1) + 0x68));
}

s32 suspline_entrypoint_11(void *arg0, s32 arg1) {
    return (s32)((u8 *)arg0 + *(s16 *)((u8 *)arg0 + (arg1 << 1) + 0x70));
}

void suspline_entrypoint_12(void *arg0, s8 arg1) {
    *(u8 *)((u8 *)arg0 + 0x8A) = arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/func_80800224_suspline.s")
#else
// NONMATCHING: register choice (v1/v0, t3/t4) and .rodata vs R_ label (same offsets 4/8)
f32 func_80800224_suspline(void *arg0, f32 *arg1, s16 *arg2) {
    Suspline *s = (Suspline *)arg0;
    s16 n = s->unk78;
    s16 v;

    if (n >= 4) {
        if (s->unk8A & 2) {
            arg2[1] = (s16)(*arg1 * (f32)n);
        } else {
            arg2[1] = (s16)(*arg1 * (f32)(n - 1));
        }
        v = arg2[1];
        arg2[2] = v + 1;
        arg2[0] = v - 1;
        if (arg2[2] >= s->unk78) {
            if (s->unk8A & 2) {
                arg2[2] = arg2[2] - s->unk78;
            } else {
                arg2[2] = s->unk78 - 1;
            }
        }
        arg2[3] = arg2[2] + 1;
        if (arg2[3] >= s->unk78) {
            if (s->unk8A & 2) {
                arg2[3] = arg2[3] - s->unk78;
            } else {
                arg2[3] = s->unk78 - 1;
            }
        }
        if (arg2[0] < 0) {
            if (s->unk8A & 2) {
                arg2[0] = arg2[0] + s->unk78;
            } else {
                arg2[0] = 0;
            }
        }
        if (func_80800074_suspline(arg0, arg2[1]) != 0) {
            if (s->unk8A & 2) {
                *arg1 = (f32)(arg2[1] + 1) / (f32)s->unk78;
            } else {
                *arg1 = (f32)(arg2[1] + 1) / (f32)(s->unk78 - 1);
            }
            s->unk8B = 1;
        } else {
            s->unk8B = 0;
        }
        if (func_80800074_suspline(arg0, arg2[2]) != 0) {
            arg2[3] = arg2[2];
        }
        if (func_80800074_suspline(arg0, arg2[0]) != 0) {
            arg2[0] = arg2[1];
        }
        if (s->unk8A & 2) {
            return ml_map_f(*arg1, (f32)arg2[1] / (f32)s->unk78, (f32)(arg2[1] + 1) / (f32)s->unk78, 0.333f, 0.666f);
        }
        return ml_map_f(*arg1, (f32)arg2[1] / (f32)(s->unk78 - 1), (f32)arg2[2] / (f32)(s->unk78 - 1), 0.333f, 0.666f);
    }
    return 0.0f;
}
#endif

void suspline_entrypoint_13(void *arg0) {
    Suspline *s = (Suspline *)arg0;
    s16 idx[4];
    f32 v[4];
    f32 r;
    f32 *p;
    s32 n;

    if (s->unk8A & 1) {
        return;
    }
    n = s->unk78;
    p = (f32 *)((u8 *)arg0 + s->unk70[s->unk7C]);
    if (n >= 4) {
        r = func_80800224_suspline(arg0, &s->unk58, idx);
        v[0] = p[idx[0]];
        v[1] = p[idx[1]];
        v[2] = p[idx[2]];
        v[3] = p[idx[3]];
        _mlspline_entrypoint_9(r, 4, v, &s->unk60);
    } else if (n == 3) {
        _mlspline_entrypoint_3(s->unk58, n, p, &s->unk60);
    } else {
        _mlspline_entrypoint_1(s->unk58, n, p, &s->unk60);
    }
    if (s->unk54 < 0.05f) {
        s->unk54 = 0.05f;
    }
    s->unk64 = time_getDelta() * s->unk60;
}

void suspline_entrypoint_14(void *arg0) {
    Suspline *s = (Suspline *)arg0;
    f32 *p;
    s32 n;

    if (s->unk58 < 0.9999f) {
        if (!(s->unk8A & 1)) {
            p = (f32 *)((u8 *)arg0 + s->unk68[s->unk7A]);
            n = s->unk78;
            if (n >= 4) {
                s->unk58 = _mlspline_entrypoint_13(n, (s32 *)p, s->unk58, s->unk64 * s->unk54, 1.0f, (s32)_mlspline_entrypoint_8);
            } else if (n >= 3) {
                s->unk58 = _mlspline_entrypoint_13(n, (s32 *)p, s->unk58, s->unk64 * s->unk54, 1.0f, (s32)_mlspline_entrypoint_7);
            } else {
                s->unk58 = _mlspline_entrypoint_13(n, (s32 *)p, s->unk58, s->unk64 * s->unk54, 1.0f, (s32)_mlspline_entrypoint_6);
            }
        }
    }
}

void suspline_entrypoint_15(void *arg0, f32 arg1) {
    Suspline *s = (Suspline *)arg0;
    f32 *p;
    s32 n;

    if (s->unk58 < 0.9999f && !(s->unk8A & 1)) {
        p = (f32 *)((u8 *)arg0 + s->unk68[s->unk7A]);
        n = s->unk78;
        if (n >= 4) {
            s->unk58 = _mlspline_entrypoint_13(n, (s32 *)p, s->unk58, arg1, 1.0f, (s32)_mlspline_entrypoint_8);
        } else if (n >= 3) {
            s->unk58 = _mlspline_entrypoint_13(n, (s32 *)p, s->unk58, arg1, 1.0f, (s32)_mlspline_entrypoint_7);
        } else {
            s->unk58 = _mlspline_entrypoint_13(n, (s32 *)p, s->unk58, arg1, 1.0f, (s32)_mlspline_entrypoint_6);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_16.s")
#else
// NONMATCHING: spill slots 4 bytes low (sp+0x24/0x20 vs 0x28/0x24) and float regs differ
void suspline_entrypoint_16(void *arg0) {
    f32 d;
    if (suspline_entrypoint_1(arg0) != 0) {
        return;
    }
    if (*(f32 *)((u8 *)arg0 + 0x64) == 0.0f) {
        return;
    }
    if (ml_vec3f_is_equal((f32 *)((u8 *)arg0 + 0x48), (f32 *)((u8 *)arg0 + 0x3C)) != 0) {
        return;
    }
    d = ml_vec3f_distance((f32 *)((u8 *)arg0 + 0x48), (f32 *)((u8 *)arg0 + 0x3C));
    {
        f32 q = *(f32 *)((u8 *)arg0 + 0x64) / d;
        *(f32 *)((u8 *)arg0 + 0x54) = *(f32 *)((u8 *)arg0 + 0x54) * q;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_17.s")
#else
// NONMATCHING: frame 8 bytes bigger (192 vs 184), one extra saved reg (s6), stack slots +8
void suspline_entrypoint_17(void *arg0) {
    Suspline *s = (Suspline *)arg0;
    f32 *pa[4];
    f32 *pb[4];
    f32 v[4][3];
    s16 idx[4];
    f32 pos;
    f32 r;
    s32 n;
    s32 i;
    s32 j;

    pos = s->unk58;
    ml_vec3f_copy(s->unk48, s->unk3C);
    for (i = 0; i < s->unk88; i++) {
        pa[i] = (f32 *)((u8 *)arg0 + s->unk68[i]);
    }
    for (i = 0; i < s->unk89; i++) {
        pb[i] = (f32 *)((u8 *)arg0 + s->unk70[i]);
    }
    n = s->unk78;
    if (n >= 4) {
        r = func_80800224_suspline(arg0, &pos, idx);
        for (j = 0; j < s->unk88; j++) {
            ml_vec3f_copy(v[0], pa[j] + idx[0] * 3);
            ml_vec3f_copy(v[1], pa[j] + idx[1] * 3);
            ml_vec3f_copy(v[2], pa[j] + idx[2] * 3);
            ml_vec3f_copy(v[3], pa[j] + idx[3] * 3);
            if (func_808000B4_suspline(arg0, j) != 0) {
                func_800F0EF0(4, v[0]);
            }
            _mlspline_entrypoint_4(r, 4, v[0], (f32 *)((u8 *)arg0 + 0x3C + j * 12));
        }
        for (j = 0; j < s->unk89; j++) {
            v[0][0] = pb[j][idx[0]];
            v[0][1] = pb[j][idx[1]];
            v[0][2] = pb[j][idx[2]];
            v[0][3] = pb[j][idx[3]];
            _mlspline_entrypoint_9(r, 4, v[0], (f32 *)((u8 *)arg0 + 0x30 + j * 4));
        }
    } else if (n == 3) {
        for (j = 0; j < s->unk88; j++) {
            _mlspline_entrypoint_2(pos, n, pa[j], (f32 *)((u8 *)arg0 + 0x3C + j * 12));
        }
        for (j = 0; j < s->unk89; j++) {
            _mlspline_entrypoint_3(pos, n, pb[j], (f32 *)((u8 *)arg0 + 0x30 + j * 4));
        }
    } else {
        for (j = 0; j < s->unk88; j++) {
            _mlspline_entrypoint_0(pos, n, pa[j], (f32 *)((u8 *)arg0 + 0x3C + j * 12));
        }
        for (j = 0; j < s->unk89; j++) {
            _mlspline_entrypoint_1(pos, n, pb[j], (f32 *)((u8 *)arg0 + 0x30 + j * 4));
        }
    }
    if (0.9999f < pos) {
        pos = 0.9999f;
    }
    s->unk58 = pos;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/func_80800C8C_suspline.s")
#else
// NONMATCHING: accumulator/counter in opposite registers; loop-entry move a1,a0 hoisted
s32 func_80800C8C_suspline(void *arg0) {
    s32 v = 0x8C;
    s32 i = 0;
    u8 *p = (u8 *)arg0;
    u8 *q = p;
    while (i < p[0x88]) {
        *(s16 *)(q + 0x68) = v;
        v += *(s16 *)(p + 0x78) * 0xC;
        i++;
        q += 2;
    }
    i = 0;
    q = p;
    while (i < p[0x89]) {
        *(s16 *)(q + 0x70) = v;
        v += *(s16 *)(p + 0x78) * 4;
        i++;
        q += 2;
    }
    return v;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_18.s")
#else
// NONMATCHING: register choice in the (arg1*4-arg1)*4 temp chain (~t6 vs t7/t8/t9)
u32 suspline_entrypoint_18(s32 arg0, s32 arg1, s32 arg2) {
    s32 t = (arg1 * 4) - arg1;
    t = (t * 4) + (arg2 * 4);
    return arg0 * t + 0x8C;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_19.s")
#else
// NONMATCHING: frame 8 bytes bigger (48 vs 40), arg spill slots 8 high, store order
void suspline_entrypoint_19(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Suspline *s = (Suspline *)arg0;
    s32 i;

    ml_vec3f_clear(s->unk3C);
    ml_vec3f_clear(s->unk48);
    s->unk7E = 0;
    s->unk60 = 0.0f;
    s->unk64 = 0.0f;
    i = 1;
    do {
        i += 4;
        ((u8 *)arg0)[0x7B + i] = 0;
        ((u8 *)arg0)[0x7C + i] = 0;
        ((u8 *)arg0)[0x7D + i] = 0;
        ((u8 *)arg0)[0x7A + i] = 0;
    } while (i != 9);
    s->unk7A = arg4;
    s->unk7C = arg5;
    s->unk78 = arg1;
    s->unk88 = arg2;
    s->unk87 = 0;
    s->unk54 = 1.0f;
    s->unk89 = arg3;
    ml_vec3f_clear(s->unk48);
    s->unk58 = 0.0f;
    s->unk8B = 0;
    s->unk8A = 0;
    s->unk5C = -0.01f;
    func_80800C8C_suspline(arg0);
}
#endif

void suspline_entrypoint_20(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u32 *mem;
    s32 n = suspline_entrypoint_18(arg1, arg2, arg3);
    func_80100074(arg0, 1, n);
    mem = actor_getAdditionalMem(arg0, 1);
    suspline_entrypoint_19(mem, arg1, arg2, arg3, arg4, arg5);
}
