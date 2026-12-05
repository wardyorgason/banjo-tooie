#include "core2/1EA1270.h"

extern u8 _mlspline_entrypoint_0[];
extern u8 _mlspline_entrypoint_2[];
extern u8 _mlspline_entrypoint_4[];
extern u8 _mlspline_entrypoint_5[];
extern u8 _mlspline_entrypoint_6[];
extern u8 _mlspline_entrypoint_7[];
extern u8 _mlspline_entrypoint_8[];
extern u8 _mlspline_entrypoint_10[];
typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
} Unk800C7A68Loc;

extern f32 _glintrosyncDll_entrypoint_5(void);
extern f32 time_getDelta(void);
extern f32 func_800C7E28(Unk800C7A68*);
extern f32 func_800C7FD4(Unk800C7A68*, f32, f32);
extern f32 D_80125920;
extern f32 ml_max_f(f32, f32);
extern f32 ml_min_f(f32, f32);
extern void ml_getdiff_vec3f(f32*, f32*, f32*);

s32 func_800C7980(Unk800C7A68*);
s32 func_800C79EC(Unk800C7A68*);
f32 func_800C7BCC(Unk800C7A68*, f32*);
f32 func_800C8198(Unk800C7A68*, f32*, f32, f32, f32);
extern f32 D_80125924;
extern f32 ml_vec3f_distance_sq(f32*, f32*);
f32 _mlspline_entrypoint_11(u8, s32*, f32, f32, s32);
f32 _mlspline_entrypoint_13(u8, s32*, f32, f32, f32, s32);
f32 _mlspline_entrypoint_12(u8, s32*, f32, f32, s32, s32);

s32 func_800C7980(Unk800C7A68* arg0) {
    s32 t;
    s32 u;

    t = arg0->unk2;
    u = arg0->unk3;
    if (t < 2) {
        return 0;
    }
    if (t == 2) {
        return _mlspline_entrypoint_6;
    }
    if (t == 3) {
        return _mlspline_entrypoint_7;
    }
    if (u == 1) {
        return _mlspline_entrypoint_10;
    }
    return _mlspline_entrypoint_8;
}

s32 func_800C79EC(Unk800C7A68* arg0) {
    s32 t;
    s32 u;

    t = arg0->unk2;
    u = arg0->unk3;
    if (t < 2) {
        return 0;
    }
    if (t == 2) {
        return _mlspline_entrypoint_0;
    }
    if (t == 3) {
        return _mlspline_entrypoint_2;
    }
    if (u == 1) {
        return _mlspline_entrypoint_5;
    }
    return _mlspline_entrypoint_4;
}

void func_800C7A58(void) {
}

void func_800C7A60(void) {
}

void func_800C7A68(Unk800C7A68* arg0, f32 arg1, s32 arg2) {
    if (arg1 < 0.0f) {
        arg1 = 0.0f;
    } else if (arg1 > 1.0f) {
        arg1 = 1.0f;
    }

    ((void (*)(f32, u8, s32*, s32))func_800C79EC(arg0))(arg1, arg0->unk2, &arg0->unk14, arg2);
}

f32 func_800C7AE4(Unk800C7A68* arg0, f32 arg1, f32 arg2) {
    s32 sp10;

    sp10 = func_800C7980(arg0);
    return _mlspline_entrypoint_11(arg0->unk2, &arg0->unk14, arg1, arg2, sp10);
}

f32 func_800C7B28(Unk800C7A68* arg0, f32 arg1, f32 arg2, s32 arg3) {
    s32 sp10;
    s32 sp14;

    sp10 = arg3 * 2;
    sp14 = func_800C7980(arg0);
    return _mlspline_entrypoint_12(arg0->unk2, &arg0->unk14, arg1, arg2, sp10, sp14);
}

f32 func_800C7B7C(Unk800C7A68* arg0, f32 arg1, f32 arg2, f32 arg3) {
    s32 sp14;

    sp14 = func_800C7980(arg0);
    return _mlspline_entrypoint_13(arg0->unk2, &arg0->unk14, arg1, arg2, 0.0f, sp14);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA1270/func_800C7BCC.s")
#else
// NONMATCHING: temporary register numbering only (t6/t7/t8 vs t7/t8/t9)
f32 func_800C7BCC(Unk800C7A68* arg0, f32* arg1) {
    s32 w = (u8)((u8 *)arg0)[2];
    f32 *p = &arg0->unk14;
    s32 count;
    f32 *last;

    last = p + w * 3;
    count = 0;
    while (p != last) {
        if (p[0] == arg1[0] && p[1] == arg1[1] && p[2] == arg1[2]) {
            return (f32)count / (f32)(w - 1);
        }
        count++;
        p += 3;
    }
    return -1.0f;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA1270/func_800C7E28.s")
#else
// NONMATCHING: temporary register numbering only (t6..t9 shifted by one) and addu operand order
typedef struct {
    u8 pad0[0xC];
    f32 unkC;
} Unk800C7E28Loc;

f32 func_800C7E28(Unk800C7A68* arg0) {
    s32 w = (u8)((u8 *)arg0)[2];
    f32 *p = &arg0->unk14;
    s32 count;
    f32 *last;
    f32 v;

    last = (f32 *)arg0 + w * 3 + 2;
    count = 0;
    while (p != last) {
        if (p[0] == last[0] && p[1] == last[1] && p[2] == last[2]) {
            v = (f32)count / (f32)(w - 1);
            ((Unk800C7E28Loc *)arg0)->unkC = v;
            return v;
        }
        count++;
        p += 3;
    }
    ((Unk800C7E28Loc *)arg0)->unkC = 1.0f;
    return 1.0f;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA1270/func_800C7FD4.s")
#else
// NONMATCHING: two spilled floats swapped stack slots (44/48 vs 52/44)
f32 func_800C7FD4(Unk800C7A68* arg0, f32 arg1, f32 arg2) {
    f32 delta;
    f32 pad;
    f32 r;
    s32 idx;

    if (((Unk800C7A68Loc*)arg0)->unk4) {
        delta = _glintrosyncDll_entrypoint_5();
    } else {
        delta = time_getDelta();
    }
    r = func_800C7E28(arg0);
    idx = func_800C7980(arg0);
    return _mlspline_entrypoint_13(arg0->unk2, &arg0->unk14, arg1, delta * arg2, r, idx);
}
#endif

f32 func_800C8070(Unk800C7A68* arg0, f32 arg1, f32 arg2, s32* arg3) {
    f32 ret;

    ret = func_800C7FD4(arg0, arg1, arg2);
    *arg3 = 0;
    if (arg2 > 0.0f) {
        if (ret < arg1) {
            *arg3 = 1;
        }
    } else if (arg2 < 0.0f) {
        if (arg1 < ret) {
            *arg3 = 1;
        }
    }
    return ret;
}

void func_800F1A88(f32*, f32*);
f32 ml_normalizeAngle_f(f32);
void ml_vec3f_normalizeMagnitude(f32[3]);

void func_800C810C(Unk800C7A68* arg0, f32 arg1, f32* arg2, f32* arg3) {
    ((void (*)(f32, u8, s32*, f32*))func_800C7980(arg0))(arg1, arg0->unk2, &arg0->unk14, arg2);
    func_800F1A88(arg2, arg3);
    arg3[0] = ml_normalizeAngle_f(arg3[0]);
    arg3[1] = ml_normalizeAngle_f(arg3[1] + 180.0f);
    arg3[2] = 0.0f;
    ml_vec3f_normalizeMagnitude(arg2);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA1270/func_800C8198.s")
#else
// NONMATCHING: one extra saved register (s4) / frame 8 bytes bigger, and the
// float registers for the sum-of-squares are assigned differently
f32 func_800C8198(Unk800C7A68* arg0, f32* arg1, f32 arg2, f32 arg3, f32 arg4) {
    s32 p[3];
    f32 pos[3];
    f32 u;
    f32 i;
    f32 best;
    f32 ret;

    ret = ml_max_f(0.0f, arg2);
    u = ml_min_f(1.0f, arg3);
    i = ret;
    best = D_80125920;
    while (1) {
        func_800C7A68(arg0, i, p);
        ml_getdiff_vec3f(pos, arg1, (f32 *)p);
        if (pos[0] * pos[0] + pos[1] * pos[1] + pos[2] * pos[2] < best) {
            best = pos[0] * pos[0] + pos[1] * pos[1] + pos[2] * pos[2];
            ret = i;
        }
        if (i == u) {
            break;
        }
        i += arg4;
        if (i > u) {
            i = u;
        }
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA1270/func_800C82CC.s")
#else
// NONMATCHING: registers, stack slot of p[]/q[] (92 vs 96), frame 120 vs 128, call order
f32 func_800C82CC(Unk800C7A68* arg0, f32* arg1) {
    f32 r;
    f32 step;
    f32 lo;
    f32 hi;
    f32 t;
    f32 p[3];
    f32 q[3];
    f32 d1;
    f32 d2;

    r = func_800C7BCC(arg0, arg1);
    if (r >= 0.0f) {
        return r;
    }
    step = D_80125924;
    r = func_800C8198(arg0, arg1, 0.0f, 1.0f, step);
    lo = r - step;
    hi = r + step;
    t = step / 10.0f;
    step = t + t;
    r = func_800C8198(arg0, arg1, lo, hi, step);
    lo = r - step;
    hi = r + step;
    t = step / 10.0f;
    step = t + t;
    r = func_800C8198(arg0, arg1, lo, hi, step);
    lo = r - step;
    hi = r + step;
    t = step / 10.0f;
    step = t + t;
    r = func_800C8198(arg0, arg1, lo, hi, step);
    lo = r - step;
    hi = r + step;
    t = step / 10.0f;
    step = t + t;
    r = func_800C8198(arg0, arg1, lo, hi, step);
    lo = r - step;
    hi = r + step;
    t = step / 10.0f;
    step = t + t;
    r = func_800C8198(arg0, arg1, lo, hi, step);
    func_800C7A68(arg0, r, (s32*)p);
    func_800C7A68(arg0, 1.0f, (s32*)q);
    d1 = ml_vec3f_distance_sq(arg1, p);
    d2 = ml_vec3f_distance_sq(arg1, q);
    if (d1 < d2) {
        return r;
    }
    return 1.0f;
}
#endif

void func_800C84A4(void* arg0, s32 arg1) {
    *(u8*)((u8*)arg0 + 3) = arg1;
}
