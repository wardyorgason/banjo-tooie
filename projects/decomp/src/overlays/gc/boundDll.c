#include "common.h"

extern void *func_800B42A0(void *arg0, s16 *arg1);

extern void *heap_alloc(s32 size);
extern void heap_free(void *mem);
extern void *heap_realloc(void *mem, s32 size);
extern void func_800B422C(void **arg0, s16 *arg1);
extern void func_800B4290(s16 *arg0);
extern void func_800B42DC(void *arg0);
extern void *func_800B42FC(s32 arg0, s32 arg1);
extern s32 func_800B4134(void **arg0, void *arg1);
extern void func_800B4354(void **arg0);
extern s16 func_800B4374(void *arg0);

extern void func_808000AC_gcboundDll(void *arg0, s32 *arg1, s32 *arg2);
extern void *func_80800280_gcboundDll(s32 *arg0, u8 **arg1, s32 arg2);
extern void func_808008D8_gcboundDll(void *arg0, s32 arg1, s32 arg2);
extern void *func_80800CA8_gcboundDll(s32 arg0, u8 *arg1, s32 arg2, s32 *arg3);
extern void func_80800D40_gcboundDll(void *arg0);
extern void func_80800EBC_gcboundDll(void *arg0, void *arg1);

extern void ml_vec3s_to_vec3f(f32 *dst, s16 *src);
extern void *func_800B3CDC(void **arg0, s16 *arg1);

void func_808001A8_gcboundDll(void *arg0, s16 *arg1, s16 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8);

extern void *func_8080141C_gcboundDll(void *arg0, void *arg1, void *arg2);
extern void *func_80801450_gcboundDll(void *arg0, void *arg1, void *arg2);
extern void *func_808013D4_gcboundDll(void *arg0, void *arg1, void *arg2, void *arg3);
extern s32 func_8080132C_gcboundDll(s32 arg0);
extern s32 func_80801484_gcboundDll(void *arg0, void *arg1, s32 arg2, s16 *arg3, s32 arg4);
extern s32 func_800F0064(f32 *arg0, f32 arg1, f32 *arg2);
void gcboundDll_entrypoint_4(void *arg0, u8 *arg1, s16 *arg2, s32 arg3, s32 arg4, s32 arg5);
void gcboundDll_entrypoint_5(void *arg0, u8 *arg1, s16 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void gcboundDll_entrypoint_6(void *arg0);
extern void *func_80800630_gcboundDll();
extern void *func_80800654_gcboundDll();
extern void func_80800720_gcboundDll(void *arg0, s32 arg1, u8 *arg2);
extern void func_80800E6C_gcboundDll(void *arg0, void *arg1);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 unk18[200];
    s32 unkE0;
} BoundDll;

void gcboundDll_entrypoint_0(BoundDll *arg0)
{
    s32 i;

    arg0->unk4 = 0;
    arg0->unk0 = 0;
    arg0->unkC = 0;
    arg0->unk8 = 0;
    arg0->unk14 = 0;
    arg0->unk10 = 0;
    for (i = 0; i < 200; i++) {
        arg0->unk18[i] = 1;
    }
    arg0->unkE0 = 0;
}

void gcboundDll_entrypoint_1(BoundDll *arg0)
{
    arg0->unk4 = (s32)heap_alloc(0);
    arg0->unkC = (s32)heap_alloc(0);
    arg0->unk14 = (s32)heap_alloc(0);
    arg0->unkE0 = (s32)func_800B42FC(0x18, 0xA);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/boundDll/func_808000AC_gcboundDll.s")
#else
// NONMATCHING: register allocation only (array base in a3 in the original, v1 in mine)
void func_808000AC_gcboundDll(void *arg0, s32 *arg1, s32 *arg2)
{
    u8 *p;
    u8 *end;
    s32 n;

    n = *arg2;
    if (n == 0) {
        return;
    }
    end = (u8 *)(n + *arg1 * 0x1C);
    for (p = (u8 *)n; p < end; p += 0x1C) {
        func_800B422C((void **)((u8 *)arg0 + 0xE0), (s16 *)(p + 0x18));
    }
    heap_free((void *)*arg2);
    *arg2 = 0;
    *arg1 = 0;
}
#endif

void gcboundDll_entrypoint_2(BoundDll *arg0)
{
    func_808000AC_gcboundDll(arg0, (s32 *)arg0, &arg0->unk4);
    func_808000AC_gcboundDll(arg0, &arg0->unk8, &arg0->unkC);
    func_808000AC_gcboundDll(arg0, &arg0->unk10, &arg0->unk14);
    func_800B42DC((void *)arg0->unkE0);
    arg0->unkE0 = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/boundDll/func_808001A8_gcboundDll.s")
#else
// NONMATCHING: register allocation and or-operand order only
void func_808001A8_gcboundDll(void *arg0, s16 *arg1, s16 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8)
{
    u8 *e;

    e = (u8 *)func_800B3CDC((void **)((u8 *)arg0 + 0xE0), arg1 + 0xC);
    ml_vec3s_to_vec3f((f32 *)e, arg2);
    *(s16 *)(e + 0xC) = arg3;
    *(s16 *)(e + 0xE) = arg4 * 0.5f;
    *(u16 *)(e + 0x14) = (arg5 << 5) | (*(u16 *)(e + 0x14) & 0x1F);
    *(u8 *)(e + 0x15) = (arg6 & 1) | (*(u8 *)(e + 0x15) & 0xFFFE);
    *(u8 *)(e + 0x15) = ((arg7 << 4) & 0x10) | (*(u8 *)(e + 0x15) & 0xEF);
    *(u8 *)(e + 0x15) = ((arg8 << 1) & 0xE) | (*(u8 *)(e + 0x15) & 0xF1);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/boundDll/func_80800280_gcboundDll.s")
#else
// NONMATCHING: register allocation and scheduling only (t8/t9 vs t6/t7 around the ori/sb and the arg2 reload)
void *func_80800280_gcboundDll(s32 *arg0, u8 **arg1, s32 arg2)
{
    u8 *e;
    u32 v;

    *arg0 = *arg0 + 1;
    *arg1 = heap_realloc(*arg1, *arg0 * 0x1C);
    e = *arg1 + *arg0 * 0x1C - 0x1C;
    v = *(u32 *)e;
    *(u32 *)e = (v >> 9 << 9) ^ v;
    e[3] = 0;
    e[2] = e[2] | 1;
    *(s32 *)(e + 0x14) = arg2;
    func_800B4290((s16 *)(e + 0x18));
    return e;
}
#endif

void gcboundDll_entrypoint_3(void *arg0, void *arg1, s16 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    u8 *p;
    u8 *q;
    s32 found;

    found = 0;
    p = func_808013D4_gcboundDll(arg0, arg1, (void *)arg7, NULL);
    if (p != NULL) {
        do {
            if (func_80801484_gcboundDll(arg0, p, (s32)arg1, arg2, arg3) != 0) {
                func_808001A8_gcboundDll(arg0, (s16 *)p, arg2, arg3, arg4, arg5, arg6, arg7, 0);
                if (arg7 == 0) {
                    found = 1;
                    return;
                }
                found = 1;
            }
            p = func_808013D4_gcboundDll(arg0, arg1, (void *)arg7, p);
        } while (p != NULL);
    }
    if (arg7 != 0 && found != 0) {
        return;
    }
    q = func_80800280_gcboundDll((s32 *)arg0, (u8 **)((u8 *)arg0 + 4), (s32)arg1);
    func_808001A8_gcboundDll(arg0, (s16 *)q, arg2, arg3, arg4, arg5, arg6, arg7, 0);
}

void gcboundDll_entrypoint_4(void *arg0, u8 *arg1, s16 *arg2, s32 arg3, s32 arg4, s32 arg5)
{
    u8 *p;

    p = func_8080141C_gcboundDll(arg0, arg1, NULL);
    if (p != NULL) {
        do {
            if (func_80801484_gcboundDll(arg0, p, arg1, arg2, arg3) != 0) {
                break;
            }
            p = func_8080141C_gcboundDll(arg0, arg1, p);
        } while (p != NULL);
    }
    if (p == NULL) {
        p = func_80800280_gcboundDll((s32 *)((u8 *)arg0 + 8), (u8 **)((u8 *)arg0 + 0xC), (s32)arg1);
    }
    func_808001A8_gcboundDll(arg0, (s16 *)p, arg2, arg3, arg5, 0, 0, 0, func_8080132C_gcboundDll(arg4));
}

void gcboundDll_entrypoint_5(void *arg0, u8 *arg1, s16 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6)
{
    u8 *p;

    p = func_80801450_gcboundDll(arg0, arg1, NULL);
    if (p != NULL) {
        do {
            if (func_80801484_gcboundDll(arg0, p, arg1, arg2, arg3) != 0) {
                break;
            }
            p = func_80801450_gcboundDll(arg0, arg1, p);
        } while (p != NULL);
    }
    if (p == NULL) {
        p = func_80800280_gcboundDll((s32 *)((u8 *)arg0 + 0x10), (u8 **)((u8 *)arg0 + 0x14), (s32)arg1);
    }
    func_808001A8_gcboundDll(arg0, (s16 *)p, arg2, arg3, arg4, 0, arg6, 0, arg5);
}

void *func_80800630_gcboundDll(arg0, arg1)
void *arg0;
void *arg1;
{
    return func_800B42A0(((u32 *)arg0)[0xE0 / 4], (s16 *)((u8 *)arg1 + 0x18));
}


#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/boundDll/func_80800654_gcboundDll.s")
#else
// NONMATCHING: addu operand order is swapped (addu v0,t8,v0 vs addu v0,v0,t8)
void *func_80800654_gcboundDll(arg0, arg1)
void *arg0;
void *arg1;
{
    return (u8 *)func_80800630_gcboundDll(arg0, arg1) + *(s16 *)((u8 *)arg1 + 0x1A) * 24;
}
#endif

void *func_80800688_gcboundDll()
{
    return func_80800630_gcboundDll();
}

typedef struct {
    u8 pad[24];
} BoundEntry24;

BoundEntry24 *func_808006A8_gcboundDll(arg0, arg1)
void *arg0;
void *arg1;
{
    return (BoundEntry24 *)((*(u32 *)arg1 >> 9) * 24 + (u8 *)func_80800688_gcboundDll(arg0, arg1));
}

void *func_808006E0_gcboundDll()
{
    return func_808006A8_gcboundDll();
}

void *func_80800700_gcboundDll()
{
    return func_80800654_gcboundDll();
}

void func_80800720_gcboundDll(void *arg0, s32 arg1, u8 *arg2)
{
    u8 *end;
    u8 *p;

    end = arg2 + arg1 * 0x1C;
    for (p = arg2; p < end; p += 0x1C) {
        func_80800EBC_gcboundDll(arg0, p);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/boundDll/gcboundDll_entrypoint_6.s")
#else
// NONMATCHING: temporary register numbers only (t7/t8/t9 vs t8/t9/t1 etc.)
void gcboundDll_entrypoint_6(void *arg0)
{
    s32 count;
    s32 i;
    u8 *ent;
    u8 *base;
    u8 *end;
    u8 *p;
    u8 *t;
    u8 *s;

    count = *(s32 *)arg0;
    ent = *(u8 **)((u8 *)arg0 + 4);
    for (i = 0; i < count; i++, ent += 0x1C) {
        base = func_80800630_gcboundDll(arg0, ent);
        end = func_80800654_gcboundDll(arg0, ent);
        for (p = end - 0x30; p >= base; p -= 0x18) {
            s = p;
            t = p + 0x18;
            while (s < end && (*(s32 *)(s + 0x14) << 11) < 0 && (*(s32 *)(t + 0x14) << 11) >= 0) {
                func_80800E6C_gcboundDll(s, t);
                s += 0x18;
                t += 0x18;
            }
        }
        func_80800EBC_gcboundDll(arg0, ent);
    }
    func_80800720_gcboundDll(arg0, *(s32 *)((u8 *)arg0 + 8), *(u8 **)((u8 *)arg0 + 0xC));
    func_80800720_gcboundDll(arg0, *(s32 *)((u8 *)arg0 + 0x10), *(u8 **)((u8 *)arg0 + 0x14));
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/boundDll/func_808008D8_gcboundDll.s")
#else
// NONMATCHING: the four local f32[2] (zero-initialised from .data in the original, dead) are uninitialised here; registers, frame and stack temps differ
typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ s32 pad4;
    /* 0x08 */ f32 z;
    /* 0x0C */ s16 r;
    /* 0x0E */ s16 pad0E;
    /* 0x10 */ f32 r2;
    /* 0x14 */ s32 flags;
} BoundShape;

typedef struct {
    /* 0x00 */ s32 pad0;
    /* 0x04 */ f32 cx;
    /* 0x08 */ f32 pad8;
    /* 0x0C */ f32 cz;
    /* 0x10 */ f32 r2;
    /* 0x14 */ s32 pad14;
    /* 0x18 */ s32 pad18;
} BoundGroup;

extern f32 sqrtf(f32);

void func_808008D8_gcboundDll(void *arg0, s32 arg1, s32 arg2_)
{
    BoundGroup *arg2 = (BoundGroup *)arg2_;
    BoundGroup *end;
    BoundShape *a;
    BoundShape *b;
    BoundShape *cur;
    f32 mn[2];
    f32 mx[2];
    f32 lo[2];
    f32 hi[2];
    f32 dx;
    f32 dz;
    f32 d;

    if (arg2 == NULL || arg1 == 0) {
        return;
    }
    end = (BoundGroup *)((u8 *)arg2 + arg1 * 0x1C);
    for (; (u32)arg2 < (u32)end; arg2 = (BoundGroup *)((u8 *)arg2 + 0x1C)) {
        mn[0] = 0.0f;
        mn[1] = 0.0f;
        mx[0] = 0.0f;
        mx[1] = 0.0f;
        a = func_80800688_gcboundDll(arg0, arg2);
        b = func_808006A8_gcboundDll(arg0, arg2);
        for (cur = a; (u32)cur < (u32)b; cur++) {
            lo[0] = cur->x - cur->r;
            lo[1] = cur->z - cur->r;
            hi[0] = cur->x + cur->r;
            hi[1] = cur->z + cur->r;
            if (cur == a || lo[0] < mn[0]) {
                mn[0] = lo[0];
            }
            if (cur == a || lo[1] < mn[1]) {
                mn[1] = lo[1];
            }
            if (cur == a || mx[0] < hi[0]) {
                mx[0] = hi[0];
            }
            if (cur == a || mx[1] < hi[1]) {
                mx[1] = hi[1];
            }
            cur->r2 = (f32)cur->r * (f32)cur->r;
        }
        b = func_80800700_gcboundDll(arg0, arg2);
        for (cur = func_808006E0_gcboundDll(arg0, arg2); (u32)cur < (u32)b; cur++) {
            cur->r2 = (f32)cur->r * (f32)cur->r;
        }
        arg2->cx = (mn[0] + mx[0]) * 0.5f;
        arg2->pad8 = 0.0f;
        arg2->r2 = 0.0f;
        arg2->cz = (mn[1] + mx[1]) * 0.5f;
        b = func_808006A8_gcboundDll(arg0, arg2);
        for (cur = a; (u32)cur < (u32)b; cur++) {
            dx = cur->x - arg2->cx;
            dz = cur->z - arg2->cz;
            d = sqrtf(dz * dz + dx * dx);
            d = (f32)cur->r + d;
            d = d * d;
            if (arg2->r2 < d) {
                arg2->r2 = d;
            }
        }
    }
}
#endif

extern void func_80800F6C_gcboundDll(void *arg0, void *arg1, void *arg2);

void gcboundDll_entrypoint_7(void *arg0)
{
    func_80800F6C_gcboundDll(arg0, arg0, (u8 *)arg0 + 4);
    func_80800F6C_gcboundDll(arg0, (u8 *)arg0 + 8, (u8 *)arg0 + 0xC);
    func_80800F6C_gcboundDll(arg0, (u8 *)arg0 + 0x10, (u8 *)arg0 + 0x14);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/boundDll/func_80800CA8_gcboundDll.s")
#else
// NONMATCHING: register allocation only (a1 vs t0 for the loop pointer) and two branch-likely forms
void *func_80800CA8_gcboundDll(s32 arg0, u8 *arg1, s32 arg2, s32 *arg3)
{
    u8 *ret;
    s32 v;
    u8 *end;
    u8 *p;

    ret = NULL;
    if (arg1 == NULL || arg2 == *arg3) {
        return NULL;
    }
    end = arg1 + arg0 * 0x1C;
    for (p = arg1; p < end; p += 0x1C) {
        v = *(s16 *)(p + 0x18);
        if (v < arg2) {
            continue;
        }
        if (*arg3 == 0 || v < *arg3) {
            *arg3 = v;
            ret = p;
        }
        if (arg2 == *(s16 *)(p + 0x18)) {
            return p;
        }
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/boundDll/func_80800D40_gcboundDll.s")
#else
// NONMATCHING: frame 8 bytes too large (sp-64 vs sp-56), two instruction orders and bnezl vs bnez
void func_80800D40_gcboundDll(void *arg0v)
{
    BoundDll *arg0;
    u8 *p;
    u8 *r;
    s32 n;
    s32 best;

    arg0 = (BoundDll *)arg0v;
    n = func_800B4374((void *)arg0->unkE0);
    if (n != 0) {
        best = 0;
        do {
            p = NULL;
            r = func_80800CA8_gcboundDll(arg0->unk0, (u8 *)arg0->unk4, n, &best);
            if (r != NULL) {
                p = r;
            }
            r = func_80800CA8_gcboundDll(arg0->unk8, (u8 *)arg0->unkC, n, &best);
            if (r != NULL) {
                p = r;
            }
            r = func_80800CA8_gcboundDll(arg0->unk10, (u8 *)arg0->unk14, n, &best);
            if (r != NULL) {
                p = r;
            }
            if (p != NULL) {
                func_800B4134((void **)&arg0->unkE0, p + 0x18);
                n = best + 1;
            }
            best = 0;
        } while (p != NULL);
    }
    func_800B4354((void **)&arg0->unkE0);
}
#endif

void gcboundDll_entrypoint_8(BoundDll *arg0)
{
    func_808008D8_gcboundDll(arg0, arg0->unk0, arg0->unk4);
    func_808008D8_gcboundDll(arg0, arg0->unk8, arg0->unkC);
    func_808008D8_gcboundDll(arg0, arg0->unk10, arg0->unk14);
    func_80800D40_gcboundDll(arg0);
}

void func_80800E6C_gcboundDll(void *arg0, void *arg1)
{
    u8 sp[0x18];

    rare_memcpy(sp, arg0, 0x18);
    rare_memcpy(arg0, arg1, 0x18);
    rare_memcpy(arg1, sp, 0x18);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/boundDll/func_80800EBC_gcboundDll.s")
#else
// NONMATCHING: frame 8 bytes too small (sp-32 vs sp-40), stack slot offsets and some registers
void func_80800EBC_gcboundDll(void *arg0, void *arg1)
{
    s32 count;
    s32 base;
    u8 *end;
    u8 *p;

    count = 0;
    base = (s32)func_80800630_gcboundDll(arg0, arg1);
    end = (u8 *)func_80800654_gcboundDll(arg0, arg1) - 0x18;
    p = end;
    while (p >= (u8 *)base && (s32)(*(u32 *)(p + 0x14) << 11) < 0) {
        count++;
        p -= 0x18;
    }
    *(u8 *)((u8 *)arg1 + 3) = count;
    count = (*(s16 *)((u8 *)arg1 + 0x1A) - count) & 0x7FFFFF;
    count = ((count ^ (*(u32 *)arg1 >> 9)) << 9) ^ *(u32 *)arg1;
    *(u32 *)arg1 = count;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/boundDll/func_80800F6C_gcboundDll.s")
#else
// NONMATCHING: frame 0x78 vs 0x70, stack slots/registers; original divides/multiplies by a variable 28 (div break checks) and clears bits 0..8 with xor-0/xor-mask instead of andi; lo byte cleared with a field write before it
typedef struct {
    u32 hi : 23;
    u32 mid : 1;
    u32 lo : 8;
} BoundBits;

typedef struct {
    /* 0x00 */ BoundBits bits;
    /* 0x04 */ s32 pad4[4];
    /* 0x14 */ s32 key;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
} BoundGroup28;

typedef struct {
    /* 0x00 */ f32 pad0[3];
    /* 0x0C */ s16 r;
    /* 0x0E */ s16 pad0E;
    /* 0x10 */ s32 pad10;
    /* 0x14 */ s32 pad14;
} BoundShape18;

#define CNT (*(s32 *)arg1)
#define CARR (*(BoundGroup28 **)arg2)

void func_80800F6C_gcboundDll(void *arg0, void *arg1, void *arg2)
{
    BoundGroup28 *a;
    BoundGroup28 *b;
    BoundShape18 *x;
    BoundShape18 *y;
    BoundShape18 *xend;
    BoundShape18 *yend;
    BoundShape18 *c;
    s32 flag;
    void **list;
    void *dst;

    if (arg2 == NULL || arg1 == NULL) {
        return;
    }
    for (a = CARR; a < CARR + CNT; a++) {
        for (b = a + 1; b < CARR + CNT; b++) {
            if (b->key == a->key && a->unk1A != 0 && b->unk1A != 0) {
                flag = 1;
                xend = func_80800654_gcboundDll(arg0, a);
                for (x = func_80800630_gcboundDll(arg0, a); x < xend && flag; x++) {
                    yend = func_80800654_gcboundDll(arg0, b);
                    for (y = func_80800630_gcboundDll(arg0, b); y < yend && flag; y++) {
                        if (func_800F0064((f32 *)x, (f32)(x->r + y->r), (f32 *)y) != 0) {
                            list = (void **)((u8 *)arg0 + 0xE0);
                            flag = 0;
                            for (c = func_80800630_gcboundDll(arg0, b); c < yend; c++) {
                                dst = func_800B3CDC(list, (s16 *)((u8 *)a + 0x18));
                                rare_memcpy(dst, c, 0x18);
                            }
                            func_800B422C(list, (s16 *)((u8 *)b + 0x18));
                            b->bits.lo = 0;
                            *(u32 *)b &= 0x1FF;
                            b = a;
                        }
                    }
                }
            }
        }
    }
    for (a = CARR; a < CARR + CNT; a++) {
        if (a->unk1A == 0) {
            flag = 1;
            for (b = a + 1; b < CARR + CNT && flag; b++) {
                if (b->unk1A != 0) {
                    flag = 0;
                    rare_memcpy(a, b, 0x1C);
                    func_800B4290((s16 *)((u8 *)b + 0x18));
                }
            }
        }
    }
    for (a = CARR; a < CARR + CNT && a->unk1A != 0; a++) {
    }
    CNT = a - CARR;
    CARR = heap_realloc(CARR, CNT * 0x1C);
}

#undef CNT
#undef CARR
#endif

s32 func_8080132C_gcboundDll(s32 arg0)
{
    switch (arg0) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 4;
    }
    return 7;
}

extern void *func_80801370_gcboundDll(s32 arg0, u8 *arg1, u8 *arg2, s32 arg3, s32 arg4);

void *func_80801370_gcboundDll(s32 arg0, u8 *arg1, u8 *arg2, s32 arg3, s32 arg4)
{
    u8 *end;

    end = arg1 + arg0 * 0x1C;
    if (arg2 == NULL) {
        arg2 = arg1 - 0x1C;
    }
    for (arg2 += 0x1C; arg2 < end; arg2 += 0x1C) {
        if (arg3 == *(s32 *)(arg2 + 0x14) || arg4 != 0) {
            return arg2;
        }
    }
    return NULL;
}

void *func_808013D4_gcboundDll(void *arg0, void *arg1, void *arg2, void *arg3)
{
    return func_80801370_gcboundDll(*(void **)arg0, *(void **)((u8 *)arg0 + 4), arg3, arg1, arg2);
}

void *func_8080141C_gcboundDll(void *arg0, void *arg1, void *arg2)
{
    return func_80801370_gcboundDll(*(void **)((u8 *)arg0 + 8), *(void **)((u8 *)arg0 + 0xC), arg2, arg1, NULL);
}

void *func_80801450_gcboundDll(void *arg0, void *arg1, void *arg2)
{
    return func_80801370_gcboundDll(*(void **)((u8 *)arg0 + 0x10), *(void **)((u8 *)arg0 + 0x14), arg2, arg1, NULL);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/boundDll/func_80801484_gcboundDll.s")
#else
// NONMATCHING: local vector sits 8 bytes higher (sp+0x44 vs sp+0x3C) and the
// 250000.0f constant lands in .rodata instead of R_808015A0_gcboundDll
s32 func_80801484_gcboundDll(void *arg0, void *arg1, s32 arg2, s16 *arg3, s32 arg4)
{
    f32 sp[3];
    f32 dy;
    u8 *p;
    u8 *end;

    ml_vec3s_to_vec3f(sp, arg3);
    end = (u8 *)func_80800654_gcboundDll(arg0, arg1);
    p = (u8 *)func_80800630_gcboundDll(arg0, arg1);
    for (; (u32)p < (u32)end; p += 0x18) {
        dy = (f32)arg3[1] - *(f32 *)(p + 4);
        if (dy * dy < 250000.0f) {
            if (func_800F0064(sp, (f32)(*(s16 *)(p + 0xC) + arg4), (f32 *)p) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
#endif