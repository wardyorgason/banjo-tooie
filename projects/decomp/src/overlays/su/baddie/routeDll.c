#include "common.h"
#include "memory.h"
#include "core1/1E29B60.h"
#include "core1/1E2B200.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1EDC070.h"
#include "core1/1E32FE0.h"
#include "core2/1ECA640.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} RouteDllGlobal;

typedef struct {
    u8 pad0[0x60];
    u32 unk60_16 : 16;
    u32 unk60_0 : 16;
} RouteDllBits;

s32 *func_801015B0(void);
void func_801015BC(void);
s32 func_800CC5E8();
f32 func_800EFBFC(f32 *arg0, f32 *arg1);

s32 func_80102D98(Actor *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5);

typedef struct {
    u8 pad0[6];
    s16 unk6;
    s32 unk8;
} RouteDllMem;

typedef struct {
    u8 pad0[0x12];
    u16 unk12;
} RouteDllUnk0;

typedef struct {
    RouteDllUnk0 *unk0;
} RouteDllActor;

typedef struct {
    u8 pad0[0xC];
    u32 unkC;
} RouteDllElem;

typedef struct {
    u8 pad0[0x18];
    u16 unk18;
    u8 pad1[0xA];
    u32 unk24;
} RouteDllFlags;

/* prototypes for the functions and data this unit needs */
void subaddierouteDll_entrypoint_0(void);
s32 func_8080011C_subaddierouteDll(s32, s16 *);
void func_8080024C_subaddierouteDll(u8 *, s32, s32);
void subaddierouteDll_entrypoint_1(Actor *);
s32 func_808006D0_subaddierouteDll(Actor *, RouteDllMem *, f32, f32, s32);
s32 func_80800828_subaddierouteDll(Actor *, RouteDllMem *, f32, f32, s32);
s32 func_80800A74_subaddierouteDll(Actor *, RouteDllMem *, f32, f32, s32);
s32 func_80800F34_subaddierouteDll(Actor *, s32, s32, s16 *);
s32 func_8080160C_subaddierouteDll(Actor *, RouteDllMem *, f32, f32, s32, s32 *);
f32 func_8080183C_subaddierouteDll(Actor *, f32);
void func_80800564_subaddierouteDll(s32, RouteDllMem *);
s32 *func_800BE444(f32 *);
s32 func_80800D88_subaddierouteDll(Actor *, RouteDllMem *, f32, s32, s32 *);
s32 func_808016F0_subaddierouteDll(Unk80132ED0 **, Unk80132ED0 *, s32);
s32 func_80801784_subaddierouteDll(Unk80132ED0 **, Unk80132ED0 *, s32, f32 *);

s32 func_800CC5F4(s32);
void *func_800CC63C(s32, s32);
u8 func_800CC61C(s32);
void *func_800CC684(s32, s32);
s32 func_800CC6CC(s32, s32);
f32 func_8008FE3C(f32 *);
f32 func_800EC708(Unk80132ED0 *);
RouteDllElem *func_80106F30(Actor *);
s32 func_800F05F8(f32 *, f32 *, void *, f32, f32 *);
void ml_vec3f_add_3s(f32 *, s16 *);

void func_80800000_subaddierouteDll(void)
{
    s32 size;
    RouteDllGlobal *g;

    g = (RouteDllGlobal *)func_801015B0();
    g->unk2 = func_800CC5E8();
    size = g->unk2 * 4;
    if (size) {
        g->unk0 = func_8001B668(0, size);
        func_8001B7F0(g->unk0, 0, size);
        func_801015BC();
    } else {
        g->unk0 = 0;
    }
}

void subaddierouteDll_entrypoint_0(void)
{
    RouteDllGlobal *g;
    RouteDllGlobal *e;
    s32 i;

    g = (RouteDllGlobal *)func_801015B0();
    if (g->unk0) {
        for (i = 0; i < g->unk2; i++) {
            e = (RouteDllGlobal *)func_8001B798(g->unk0);
            if (e[i].unk0) {
                func_8001B754(e[i].unk0);
            }
        }
        func_8001B754(g->unk0);
        g->unk0 = 0;
    }
    g->unk2 = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/func_8080011C_subaddierouteDll.s")
#else
// NONMATCHING: register allocation (s7/s8) and the order of two lh loads only
s32 func_8080011C_subaddierouteDll(s32 arg0, s16 *arg1)
{
    s16 *p;
    s32 i;
    s32 j;
    s32 n;
    s32 cnt;
    s32 total;
    void *node;
    void *m;

    p = arg1;
    cnt = func_800CC5F4(arg0);
    total = (cnt * 2 + 3) & ~3;
    for (i = 0; i < cnt; i++) {
        *p = total;
        node = func_800CC63C(arg0, i);
        n = 1;
        for (j = 0; j < cnt; j++) {
            if (i != j) {
                m = func_800CC63C(arg0, j);
                if (func_800EFC7C(node, m) < (f32)(s32)((*(s16 *)((u8 *)node + 0xC) + *(s16 *)((u8 *)m + 0xC)) * (*(s16 *)((u8 *)node + 0xC) + *(s16 *)((u8 *)m + 0xC)))) {
                    n++;
                }
            }
        }
        p++;
        total += (n + 3) & ~3;
    }
    return total;
}
#endif

void func_8080024C_subaddierouteDll(u8 *arg0, s32 arg1, s32 arg2)
{
    u8 *p;
    void *node;
    void *n;
    s32 i;
    s32 count;

    p = arg0 + 1;
    count = func_800CC5F4(arg1);
    node = func_800CC63C(arg1, arg2);
    for (i = 0; i < count; i++) {
        if (arg2 != i) {
            n = func_800CC63C(arg1, i);
            if (func_800EFC7C(node, n) < (f32)(s32)((*(s16 *)((u8 *)n + 0xC) + *(s16 *)((u8 *)node + 0xC)) * (*(s16 *)((u8 *)n + 0xC) + *(s16 *)((u8 *)node + 0xC)))) {
                *p = i;
                p++;
            }
        }
    }
    *arg0 = p - arg0 - 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/subaddierouteDll_entrypoint_1.s")
#else
// NONMATCHING: frame 368 vs 376: tmp array at sp+112 vs sp+120 (8 extra bytes of locals in original)
void subaddierouteDll_entrypoint_1(Actor *arg0)
{
    s16 tmp[128];
    RouteDllGlobal *g;
    RouteDllGlobal *e;
    RouteDllElem *el;
    s16 *base;
    s16 *base2;
    s32 idx;
    s32 cnt;
    s32 i;
    s32 v;

    idx = arg0->unk70_25 - 1;
    g = (RouteDllGlobal *)func_801015B0();
    if (g->unk0 == 0) {
        func_80800000_subaddierouteDll();
    }
    if (idx < 0) {
        el = func_80106F30(arg0);
        if (el) {
            v = el->unkC >> 20;
            if (v) {
                idx = v - 1;
            }
        }
    }
    cnt = func_800CC5F4(idx);
    e = (RouteDllGlobal *)func_8001B798(g->unk0);
    if (e[idx].unk0) {
        e[idx].unk2++;
    } else {
        e[idx].unk0 = func_8001B668(0, func_8080011C_subaddierouteDll(idx, tmp));
        e[idx].unk2 = 1;
        base = (s16 *)func_8001B798(e[idx].unk0);
        for (i = 0; i < cnt; i++) {
            base[i] = tmp[i];
            e = (RouteDllGlobal *)func_8001B798(g->unk0);
            base2 = (s16 *)func_8001B798(e[idx].unk0);
            func_8080024C_subaddierouteDll((u8 *)base2 + base2[i], idx, i);
        }
    }
}
#endif

void subaddierouteDll_entrypoint_2(Actor *arg0)
{
    s32 idx;
    RouteDllGlobal *e;

    idx = arg0->unk70_25 - 1;
    e = (RouteDllGlobal *)func_8001B798(((RouteDllGlobal *)func_801015B0())->unk0);
    e[idx].unk2--;
    if (e[idx].unk2 == 0) {
        func_8001B754(e[idx].unk0);
        e[idx].unk0 = 0;
    }
}

void subaddierouteDll_entrypoint_3(s32 arg0, RouteDllMem *arg1, f32 arg2)
{
    rare_memset(arg1, 0, 0xC);
    func_80800564_subaddierouteDll(arg0, arg1);
}

void func_80800564_subaddierouteDll(s32 arg0, RouteDllMem *arg1)
{
    arg1->unk6 = 0;
    arg1->unk8 = 0;
}

s32 subaddierouteDll_entrypoint_4(RouteDllActor *arg0)
{
    s32 kind;

    kind = ((u32)arg0->unk0->unk12 >> 1) & 3;
    return func_8001210C(3) == kind;
}

void func_808005B0_subaddierouteDll(Actor *arg0, s16 *arg1, f32 arg2, f32 arg3, f32 arg4)
{
    f32 vec[3];

    ml_vec3s_to_vec3f(vec, arg1);
    arg0->unk54 = ml_normalizeAngle_f(func_800F1DF4(arg0->position, vec) + 180.0f);
    if (!func_80102CF4(arg0, 40.0f)) {
        func_80102BF8(arg0, arg2, arg3, arg4);
    }
}

void subaddierouteDll_entrypoint_5(Actor *arg0, s16 *arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5)
{
    if (arg2 & 4) {
        func_808005B0_subaddierouteDll(arg0, arg1, arg3, arg4, arg5);
    } else {
        func_80102BF8(arg0, arg3, arg4, arg5);
    }
}

s32 subaddierouteDll_entrypoint_6(Actor *arg0, f32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6)
{
    if (arg2 & 0x1C) {
        return 0;
    }
    return func_80102D98(arg0, arg3, 0, arg4, arg5, arg6);
}

s32 func_808006D0_subaddierouteDll(Actor *arg0, RouteDllMem *arg1, f32 arg2, f32 arg3, s32 arg4)
{
    f32 vec[3];
    f32 out[2];
    void *node;
    s32 idx;
    s32 cnt;
    s32 i;

    idx = arg0->unk70_25 - 1;
    cnt = func_800CC61C(idx);
    if (!cnt) {
        return 1;
    }
    ml_vec3f_getVecFromYaw(vec, arg2, arg3);
    for (i = cnt - 1; i >= 0; i--) {
        node = func_800CC684(idx, i);
        if (func_800F05F8(arg0->position, vec, node, (f32)*(s16 *)((u8 *)node + 0xC), out) == 2) {
            if (0.0f <= out[0] && 0.0f <= out[1] && ml_min_f(out[0], out[1]) < 1.0f) {
                *(u16 *)((u8 *)arg1 + 6) |= 2;
                return 0;
            }
        }
    }
    return 1;
}

extern s16 B_808018E0_subaddierouteDll[2];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/func_80800828_subaddierouteDll.s")
#else
// NONMATCHING: arg3 float held in f22 (callee-saved) in original vs spilled/f12 here; fp register choice and operand order only; float constants .rodata
s32 func_80800828_subaddierouteDll(Actor *arg0, RouteDllMem *arg1, f32 arg2, f32 arg3, s32 arg4)
{
    f32 b[3];
    f32 a[3];
    f32 dir[3];
    f32 out[2];
    void *node;
    s32 s1;
    s32 s2;
    f32 d0;
    f32 d2;

    s1 = arg0->unk70_4 - 1;
    s2 = arg0->unk70_25 - 1;
    ml_vec3f_copy(a, arg0->position);
    ml_vec3f_getVecFromYaw(dir, arg2, arg3);
    ml_vec3f_copy(a, arg0->position);
    b[0] = a[0] + dir[0];
    b[2] = a[2] + dir[2];
    B_808018E0_subaddierouteDll[0] = s1;
    B_808018E0_subaddierouteDll[1] = -1;
    while (1) {
        node = func_800CC63C(s2, s1);
        if (func_800F0064((f32 *)node, (f32)*(s16 *)((u8 *)node + 0xC), b)) {
            return 1;
        }
        switch (func_800F05F8(a, dir, node, (f32)*(s16 *)((u8 *)node + 0xC), out)) {
        case 0:
            return 1;
        case 1:
            if (out[0] < 0.0f) {
                return 1;
            }
            break;
        case 2:
            arg3 = ml_max_f(out[0], out[1]);
            if (arg3 < 0.0f) {
                return 1;
            }
            out[0] = arg3;
            break;
        }
        arg3 = out[0];
        d0 = dir[0] * arg3;
        d2 = dir[2] * arg3;
        dir[0] -= d0;
        dir[2] -= d2;
        a[0] += d0;
        a[2] += d2;
        s1 = func_80800F34_subaddierouteDll((Actor *)a, s2, s1, B_808018E0_subaddierouteDll);
        if (s1 == -1) {
            break;
        }
    }
    *(u16 *)((u8 *)arg1 + 6) |= 1;
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/func_80800A74_subaddierouteDll.s")
#else
// NONMATCHING: one stack slot (24 vs 28), .rodata float label, and li v0,8 scheduled one slot early
s32 func_80800A74_subaddierouteDll(Actor *arg0, RouteDllMem *arg1, f32 arg2, f32 arg3, s32 arg4)
{
    f32 vec2[3];
    f32 vec1[3];
    f32 vec3[3];
    f32 d;
    s32 flag;

    if (!(arg4 & 0x2000)) {
        if (!func_800CC6CC(arg0->unk70_25 - 1, arg0->unk70_4 - 1)) {
            return 1;
        }
    }
    ml_vec3f_copy(vec1, arg0->position);
    ml_vec3f_copy(vec2, arg0->position);
    ml_translateAngleDist(vec2, arg2, arg3);
    vec1[1] += 0.6f * func_800EC708(arg0->unk0);
    vec2[1] = vec1[1];
    if (func_800BEF00(vec1, vec2, vec3, arg0->unk14)) {
        if (func_800F1EA4(vec3, &d)) {
            flag = (0.0f < func_800F1DCC(arg2 + 180.0f, d)) ? 0x10 : 8;
            *(u16 *)((u8 *)arg1 + 6) |= flag;
        }
        return 0;
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/subaddierouteDll_entrypoint_7.s")
#else
// NONMATCHING: arg2 kept in a float reg/saved f-regs instead of its stack slot (swap via memory in original); float constants .rodata vs R_ labels
s32 subaddierouteDll_entrypoint_7(Actor *arg0, RouteDllMem *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5)
{
    s32 *list;
    f32 x;
    f32 y;
    f32 step;
    f32 step2;
    f32 t;
    s32 i;

    func_80800564_subaddierouteDll((s32)arg0, arg1);
    if (arg5 & 0x1000) {
        arg4 = func_8080183C_subaddierouteDll(arg0, arg4);
    }
    list = func_800BE444(arg0->position);
    if (arg5 & 0x800) {
        func_80800D88_subaddierouteDll(arg0, arg1, arg2, arg5, list);
    }
    if (arg5 & 0x4000) {
        t = arg2;
        arg2 = arg3;
        arg3 = t;
    }
    t = func_800F1DCC(arg3, arg2);
    if (func_8080160C_subaddierouteDll(arg0, arg1, arg2, arg4, arg5, list)) {
        return 1;
    }
    x = arg2;
    y = arg2;
    if (t < 0.0f) {
        step = -30.0f;
        step2 = 30.0f;
    } else {
        step = 30.0f;
        step2 = -30.0f;
    }
    for (i = 4; i != 0; i--) {
        x = ml_normalizeAngle_f(x + step);
        if (func_8080160C_subaddierouteDll(arg0, arg1, x, arg4, arg5, list)) {
            return 1;
        }
        y = ml_normalizeAngle_f(y + step2);
        if (func_8080160C_subaddierouteDll(arg0, arg1, y, arg4, arg5, list)) {
            return 1;
        }
    }
    return 0;
}
#endif

typedef struct {
    Unk80132ED0 *unk0;
    s32 pad4;
    u32 flags;
} RouteDllNode;

RouteDllNode *func_800E9E88(s32);
RouteDllNode *func_800E9EB4(s32);
s32 *func_800BE444(f32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/func_80800D88_subaddierouteDll.s")
#else
// NONMATCHING: stack frame 120 vs 112 (local slot offsets), float constants .rodata vs R_ labels
s32 func_80800D88_subaddierouteDll(Actor *arg0, RouteDllMem *arg1, f32 arg2, s32 arg3, s32 *arg4)
{
    f32 vec[3];
    f32 tmp[4];
    f32 r;
    RouteDllNode *n;
    RouteDllNode *end;
    Unk80132ED0 *t;

    r = func_800EC708(arg0->unk0) * 0.7f;
    ml_vec3f_copy(vec, arg0->position);
    ml_vec3f_add_3s(vec, (s16 *)((u8 *)arg0->unk0 + 0x1E));
    ml_translateAngleDist(vec, arg2, 0.6f * r);
    if (arg4 == 0) {
        arg4 = func_800BE444(arg0->position);
    }
    while (*arg4 != 0) {
        n = func_800E9E88(*arg4);
        end = func_800E9EB4(*arg4);
        for (; n < end; n++) {
            if (n->flags & 1) {
                t = n->unk0;
                if (func_80801784_subaddierouteDll((Unk80132ED0 **)arg0, t, arg3, tmp)) {
                    if (ml_vec3f_distance_sq(vec, tmp) < (tmp[3] + r) * (tmp[3] + r)) {
                        ml_vec3f_to_vec3s((s16 *)arg1, tmp);
                        arg1->unk8 = (s32)t;
                        *(u16 *)((u8 *)arg1 + 6) |= 4;
                        return 1;
                    }
                }
            }
        }
        arg4++;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/func_80800F34_subaddierouteDll.s")
#else
// NONMATCHING: $s1/$s2 hold the -1 sentinel and the data pointer the other way round; beqz vs
// beqzl on the func_800F0064 result, and the first store's order/position differ; same calls in order
s32 func_80800F34_subaddierouteDll(Actor *arg0, s32 arg1, s32 arg2, s16 *arg3)
{
    s32 *e;
    s16 *base;
    u8 *p;
    void *node;
    s32 count;
    s32 i;
    s32 k;
    s32 found;

    e = (s32 *)func_8001B798(((RouteDllGlobal *)func_801015B0())->unk0);
    e = (s32 *)func_8001B798(*(s16 *)((u8 *)e + arg1 * 4));
    base = (s16 *)((u8 *)e + *(s16 *)((u8 *)e + arg2 * 2));
    count = *(u8 *)base;
    p = (u8 *)base + 1;
    for (k = 0; k < count; k++, p++) {
        found = 0;
        for (i = 0; arg3[i] != -1; i++) {
            if (!found && arg3[i] == *p) {
                found = 1;
            }
        }
        if (found) {
            continue;
        }
        node = func_800CC63C(arg1, *p);
        if (func_800F0064(node, (f32)*(s16 *)((u8 *)node + 0xC), (f32 *)arg0)) {
            arg3[i + 1] = -1;
            arg3[i] = *p;
            return k;
        }
    }
    return -1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/subaddierouteDll_entrypoint_8.s")
#else
// NONMATCHING: frame 80 vs 72, float register numbers (f0/f2 swapped), instruction scheduling of s5/k spill and move s0,zero; float constants none
s32 subaddierouteDll_entrypoint_8(Actor *arg0, f32 *arg1, s32 arg2, s32 arg3)
{
    RouteDllGlobal *g;
    s16 *base;
    u8 *p;
    void *node;
    f32 r;
    f32 ny;
    s32 idx;
    s32 k;
    s32 cnt;
    s32 n;
    s32 i;

    k = arg0->unk70_4 - 1;
    idx = arg0->unk70_25 - 1;
    g = (RouteDllGlobal *)func_801015B0();
    cnt = func_800CC61C(idx);
    for (i = 0; i < cnt; i++) {
        node = func_800CC684(idx, i);
        r = *(s16 *)((u8 *)node + 0xE);
        ny = ((f32 *)node)[1];
        if (ny - r < arg0->position[1] && arg0->position[1] < ny + r) {
            if (func_800F0064((f32 *)node, (f32)*(s16 *)((u8 *)node + 0xC), arg0->position)) {
                ml_vec3f_copy(arg0->position, arg1);
                return 1;
            }
        }
    }
    node = func_800CC63C(idx, k);
    r = *(s16 *)((u8 *)node + 0xE);
    ny = ((f32 *)node)[1];
    if (ny - r < arg0->position[1] && arg0->position[1] < ny + r) {
        if (func_800F0064((f32 *)node, (f32)*(s16 *)((u8 *)node + 0xC), arg0->position)) {
            return 0;
        }
    }
    i = 0;
    base = (s16 *)func_8001B798(((RouteDllGlobal *)func_8001B798(g->unk0))[idx].unk0);
    p = (u8 *)base + base[k];
    cnt = *p;
    p++;
    for (; i != cnt; i++, p++) {
        node = func_800CC63C(idx, *p);
        r = *(s16 *)((u8 *)node + 0xE);
        ny = ((f32 *)node)[1];
        if (ny - r < arg0->position[1] && arg0->position[1] < ny + r) {
            if (func_800F0064((f32 *)node, (f32)*(s16 *)((u8 *)node + 0xC), arg0->position)) {
                arg0->unk70_4 = *p + 1;
                return 0;
            }
        }
    }
    ml_vec3f_copy(arg0->position, arg1);
    return 1;
}
#endif

s32 func_8010BFA4(f32 *, f32 *, void *, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/subaddierouteDll_entrypoint_9.s")
#else
// NONMATCHING: frame 80 vs 88, scheduling of delay slots/spills, last loop exit slt vs bne
s32 subaddierouteDll_entrypoint_9(Actor *arg0, f32 *arg1, s32 arg2, s32 arg3)
{
    RouteDllGlobal *g;
    s16 *base;
    u8 *p;
    void *node;
    s32 idx;
    s32 k;
    s32 cnt;
    s32 i;
    s32 j;
    s32 r;

    k = arg0->unk70_4 - 1;
    idx = arg0->unk70_25 - 1;
    g = (RouteDllGlobal *)func_801015B0();
    cnt = func_800CC61C(idx);
    for (i = 0; i < cnt; i++) {
        node = func_800CC684(idx, i);
        r = *(s16 *)((u8 *)node + 0xE);
        if (func_800F00A4((f32 *)node, (f32)*(s16 *)((u8 *)node + 0xC), (f32)r, (f32)-r, arg0->position)) {
            if (arg3 & 2) {
                ml_vec3f_copy(arg0->position, arg1);
                return 1;
            }
            if (!func_8010BFA4(arg0->position, arg1, node, (f32)*(s16 *)((u8 *)node + 0xC))) {
                return 1;
            }
            for (j = 0; j < cnt; j++) {
                node = func_800CC684(idx, j);
                if (j != i) {
                    if (func_800F0064((f32 *)node, (f32)*(s16 *)((u8 *)node + 0xC), arg0->position)) {
                        ml_vec3f_copy(arg0->position, arg1);
                        return 1;
                    }
                }
            }
            break;
        }
    }
    node = func_800CC63C(idx, k);
    r = *(s16 *)((u8 *)node + 0xE);
    if (func_800F00A4((f32 *)node, (f32)*(s16 *)((u8 *)node + 0xC), (f32)r, (f32)-r, arg0->position)) {
        return 0;
    }
    i = 0;
    base = (s16 *)func_8001B798(((RouteDllGlobal *)func_8001B798(g->unk0))[idx].unk0);
    p = (u8 *)base + base[k];
    cnt = *p;
    p++;
    for (; i < cnt; i++, p++) {
        node = func_800CC63C(idx, *p);
        r = *(s16 *)((u8 *)node + 0xE);
        if (func_800F00A4((f32 *)node, (f32)*(s16 *)((u8 *)node + 0xC), (f32)r, (f32)-r, arg0->position)) {
            arg0->unk70_4 = *p + 1;
            return 0;
        }
    }
    ml_vec3f_copy(arg0->position, arg1);
    return 1;
}
#endif

s32 func_8080160C_subaddierouteDll(Actor *arg0, RouteDllMem *arg1, f32 arg2, f32 arg3, s32 arg4, s32 *arg5)
{
    if (!(arg4 & 0x200)) {
        if (!func_808006D0_subaddierouteDll(arg0, arg1, arg2, arg3, arg4)) {
            return 0;
        }
    }
    if (!(arg4 & 0x100)) {
        if (!func_80800828_subaddierouteDll(arg0, arg1, arg2, arg3, arg4)) {
            return 0;
        }
    }
    if (!(arg4 & 0x400)) {
        if (!func_80800A74_subaddierouteDll(arg0, arg1, arg2 + (f32)rand_iBounded(-20, 20), arg3, arg4)) {
            return 0;
        }
    }
    arg0->unk54 = arg2;
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/func_808016F0_subaddierouteDll.s")
#else
// NONMATCHING: register choice and instruction order only (li v1,4 vs li v0,4; beqz vs bnez on the same target)
s32 func_808016F0_subaddierouteDll(Unk80132ED0 **arg0, Unk80132ED0 *arg1, s32 arg2)
{
    RouteDllFlags *f;
    s32 ret;

    f = (RouteDllFlags *)arg1;
    if (arg1 == *arg0) {
        return 2;
    }
    if (arg2 & 2) {
        if (f->unk18 & 1) {
            ret = 4;
            if (func_80106790(arg1)->unk64_31) {
                return 0;
            }
            return ret;
        }
    }
    if (arg2 & 1) {
        if (f->unk24 >> 22) {
            return 3;
        }
        return 1;
    }
    return 3;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/func_80801784_subaddierouteDll.s")
#else
// NONMATCHING: stack slot of the saved Actor* (36 vs 32) and .rodata float label (earlier float users still pragma'd)
s32 func_80801784_subaddierouteDll(Unk80132ED0 **arg0, Unk80132ED0 *arg1, s32 arg2, f32 *arg3)
{
    Actor *a;
    s32 r;

    r = func_808016F0_subaddierouteDll(arg0, arg1, arg2);
    switch (r) {
    case 0:
        a = func_80106790(arg1);
        arg3[3] = func_800EC708(*arg0) * 0.7f;
        ml_vec3f_copy(arg3, a->position);
        ml_vec3f_add_3s(arg3, &arg1->unk1E);
        return 1;
    case 1:
        arg3[3] = func_8008FE3C(arg3) * 4.0f;
        return 1;
    }
    return 0;
}
#endif

f32 func_8080183C_subaddierouteDll(Actor *arg0, f32 arg1)
{
    f32 d;

    d = ml_min_f(arg1, func_800EFBFC(arg0->position, (f32 *)arg0->actorData));
    return ml_max_f(d, arg0->scale * 1.2f * ((RouteDllBits *)arg0)->unk60_0);
}
