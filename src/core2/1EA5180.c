#include "common.h"
#include "memory.h"

extern s32 D_8012AE80;
extern u8 D_8012AE98[];

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad1[4];
} Unk1C;

extern Unk1C *D_8012AE8C;
extern Unk1C *D_8012AE94;

typedef struct {
    u32 unk0;
    u8 pad[24];
} Unk84a;

typedef struct {
    u8 pad0[3];
    u8 unk3;
    u8 pad1[24];
} Unk84b;

extern Unk84a *D_8012AE84;

extern void *D_8012AF60;
extern void *func_800B42A0(void *arg0, s16 *arg1);

void _gcboundDll_entrypoint_3(void *, s32, s32, s32, s32, s32, s32, s32);
void _gcboundDll_entrypoint_4(void *, s32, s32, s32, s32, s32);
void _gcboundDll_entrypoint_5(void *, s32, s32, s32, s32, s32, s32);
s32 func_800CBC3C(f32 *);
s32 func_800CC4D4(s32, s32);
void func_800CD08C(s32, f32 *);
void *func_800CB910(void *);
void *func_800CB8F0(void *);
s32 func_800CBDD4(f32 *, s32, s32);
s32 func_800CCAB0(s32, s32, s32, s32, s32);
f32 func_800EFC7C(f32 *, f32 *);

typedef struct {
    u8 pad0[2];
    u8 unk2;
    u8 pad3[1];
    f32 unk4;
    u8 pad8[8];
    f32 unk10;
    u32 unk14;
    u8 pad18[4];
} GcboundElem;

typedef struct {
    f32 unk0;
    f32 unk4;
    u8 pad8[6];
    s16 unkE;
    f32 unk10;
    u32 unk14_0:17;
    u32 unk14_17:3;
    u32 unk14_20:12;
} GcboundSub;

typedef struct {
    s32 unk0;
    u8 *unk4;
    s32 unk8;
    GcboundElem *unkC;
} GcboundDllState;

void *func_800CB890(void *arg0)
{
    return func_800B42A0(D_8012AF60, (s16 *)((u8 *)arg0 + 0x18));
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA5180/func_800CB8BC.s")
#else
// NONMATCHING: addu operand order is swapped (addu v0,v0,t8 vs addu v0,t8,v0)
void *func_800CB8BC(arg0)
void *arg0;
{
    return (u8 *)func_800CB890(arg0) + *(s16 *)((u8 *)arg0 + 0x1A) * 24;
}
#endif

void *func_800CB8F0(void *arg0)
{
    return func_800CB890(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA5180/func_800CB910.s")
#else
// NONMATCHING: register allocation / addu operand order only (addu v0,v0,t9 vs addu v0,t9,v0)
extern void *func_800CB8F0();

void *func_800CB910(void *arg0)
{
    return (u8 *)func_800CB8F0(arg0) + (*(u32 *)arg0 >> 9) * 24;
}
#endif

void *func_800CB948(void *arg0)
{
    return func_800CB910(arg0);
}

void *func_800CB968(void *arg0)
{
    return func_800CB8BC(arg0);
}

void func_800CB988()
{
    _gcboundDll_entrypoint_0(&D_8012AE80);
}

void func_800CB9AC(void) {
}

void func_800CB9B4()
{
    _gcboundDll_entrypoint_1(&D_8012AE80);
}

void func_800CB9D8()
{
    _gcboundDll_entrypoint_2(&D_8012AE80);
}

void func_800CB9FC()
{
    _gcboundDll_entrypoint_6(&D_8012AE80);
}

void func_800CBA20()
{
    _gcboundDll_entrypoint_7(&D_8012AE80);
}

void func_800CBA44()
{
    _gcboundDll_entrypoint_8(&D_8012AE80);
}

void func_800CBA68(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    _gcboundDll_entrypoint_3(&D_8012AE80, arg0, arg1, arg2, arg3, arg4, arg5, arg6);
}

void func_800CBAC8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    _gcboundDll_entrypoint_4(&D_8012AE80, arg0, arg1, arg2, arg3, arg4);
}

void func_800CBB18(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    _gcboundDll_entrypoint_5(&D_8012AE80, arg0, arg1, arg2, arg3, arg4, arg5);
}

void func_800CBB70(s32 arg0, s32 arg1)
{
    D_8012AE98[arg0] = arg1;
}

typedef struct {
    u8 pad0[2];
    u8 unk2;
} Unk800CBB80;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA5180/func_800CBB80.s")
#else
// NONMATCHING: temporary register numbers only (t8/t9/t0/t1 vs t9/t0/t1/t2)
void func_800CBB80(s32 arg0, s32 arg1)
{
    Unk800CBB80 *p;

    p = (Unk800CBB80 *)&D_8012AE8C[arg0];
    if (!arg1) {
        p->unk2 &= 0xFFFE;
        return;
    }
    p->unk2 |= 1;
}
#endif

s32 func_800CBBC0(s32 arg0)
{
    Unk1C *p;

    p = &D_8012AE8C[arg0];
    return p->unk14;
}

s32 func_800CBBE0(s32 arg0)
{
    Unk1C *p;

    p = &D_8012AE94[arg0];
    return p->unk14;
}

s32 func_800CBC00(s32 arg0)
{
    return *(u16 *)((u8 *)func_800CB8F0(&D_8012AE94[arg0]) + 0x14) & 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA5180/func_800CBC3C.s")
#else
// NONMATCHING: register allocation and store scheduling only
s32 func_800CBC3C(f32 *arg0)
{
    GcboundDllState *d = (GcboundDllState *)&D_8012AE80;
    GcboundElem *elem;
    GcboundSub *sub;
    GcboundSub *subend;

    for (elem = (GcboundElem *)d->unk4; elem < (GcboundElem *)d->unk4 + d->unk0; elem++) {
        subend = (GcboundSub *)func_800CB910(elem);
        for (sub = (GcboundSub *)func_800CB8F0(elem); sub < subend; sub++) {
            if (sub->unk4 - (f32)sub->unkE < arg0[1] &&
                arg0[1] < sub->unk4 + (f32)sub->unkE &&
                func_800EFC7C((f32 *)sub, arg0) < sub->unk10) {
                return elem - (GcboundElem *)d->unk4;
            }
        }
    }
    return -1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA5180/func_800CBD84.s")
#else
// NONMATCHING: frame 0x20 vs 0x18; arg0 spilled / first result kept in a1 instead of a stack slot
s32 func_800CBD84(s32 arg0)
{
    s32 ret;

    ret = func_800CBC3C(arg0);
    if (ret != -1) {
        ret = func_800CC4D4(arg0, ret);
        if (ret != -1) {
            ret = -1;
        }
    }
    return ret;
}
#endif

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
} GcboundSubRaw;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA5180/func_800CBDD4.s")
#else
// NONMATCHING: frame 0x48 vs 0x40 (extra saved s6/s7), stride*0x1C built as multu (orig sll/subu/sll), the return
// re-lui's D_8012AE80 instead of reusing s5, and the loop-end tests are plain bc1f instead of bc1fl (registers only
// otherwise); calls and their order identical
s32 func_800CBDD4(f32 *arg0, s32 arg1, s32 arg2)
{
    GcboundDllState *d = (GcboundDllState *)&D_8012AE80;
    GcboundElem *elem;
    GcboundSub *end;
    GcboundSub *sub;
    f32 hi;
    f32 lo;
    u32 kind;

    hi = arg0[1] + (f32)arg1 * 0.5f;
    lo = arg0[1] - (f32)arg1 * 0.5f;
    for (elem = d->unkC; elem < d->unkC + d->unk8; elem++) {
        if (elem->unk2 & 1) {
            if (func_800EFC7C((f32 *)elem + 1, arg0) < elem->unk10) {
                end = (GcboundSub *)func_800CB910(elem);
                if (*(u8 *)((u8 *)d + elem->unk14 + 0x18) != 0) {
                    if (arg2 & 1) {
                        for (sub = (GcboundSub *)func_800CB8F0(elem); sub < end; sub++) {
                            kind = (((GcboundSubRaw *)sub)->unk14 << 12) >> 29;
                            if ((kind & arg2) != 0 && sub->unk4 <= hi && lo < sub->unk4 &&
                                func_800EFC7C((f32 *)sub, arg0) < sub->unk10) {
                                return elem - d->unkC;
                            }
                        }
                    } else {
                        for (sub = (GcboundSub *)func_800CB8F0(elem); sub < end; sub++) {
                            kind = (((GcboundSubRaw *)sub)->unk14 << 12) >> 29;
                            if ((kind & arg2) != 0) {
                                if ((kind & 2) != 0 ||
                                    (sub->unk4 - (f32)sub->unkE <= arg0[1] &&
                                     arg0[1] < sub->unk4 + (f32)sub->unkE)) {
                                    if (func_800EFC7C((f32 *)sub, arg0) < sub->unk10) {
                                        return elem - d->unkC;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return -1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA5180/func_800CC078.s")
#else
// NONMATCHING: register allocation only (s7 vs v1 for the global base, t2 vs t3), the
// stride*28 comes out as shifts instead of `multu t6,s8`, and the return expression
// reloads D_8012AE80 instead of reusing the base register
typedef struct {
    u8 pad0[0x10];
    u32 unk10;
    GcboundElem *unk14;
} GcboundList800CC078;

s32 func_800CC078(f32 *arg0)
{
    GcboundList800CC078 *d = (GcboundList800CC078 *)&D_8012AE80;
    GcboundElem *elem;
    GcboundSub *sub;
    GcboundSub *subEnd;
    u32 stride;
    u32 kind;

    stride = 0x1C;
    for (elem = d->unk14;
         elem < (GcboundElem *)((u8 *)d->unk14 + d->unk10 * stride);
         elem++) {
        if (!(func_800EFC7C((f32 *)((u8 *)elem + 4), arg0) < elem->unk10)) {
            continue;
        }
        subEnd = (GcboundSub *)func_800CB910(elem);
        sub = (GcboundSub *)func_800CB8F0(elem);
        for (; sub < subEnd; sub++) {
            kind = (((GcboundSubRaw *)sub)->unk14 << 12) >> 29;
            switch (kind) {
            case 0:
                if (func_800EFC7C((f32 *)sub, arg0) < sub->unk10) {
                    return elem - d->unk14;
                }
                break;
            case 1:
                if (sub->unk4 - (f32)sub->unkE < arg0[1] &&
                    arg0[1] < sub->unk4 + (f32)sub->unkE &&
                    func_800EFC7C((f32 *)sub, arg0) < sub->unk10) {
                    return elem - d->unk14;
                }
                break;
            case 2:
                if (sub->unk4 - (f32)sub->unkE < arg0[1] &&
                    func_800EFC7C((f32 *)sub, arg0) < sub->unk10) {
                    return elem - d->unk14;
                }
                break;
            case 3:
                if (arg0[1] < sub->unk4 + (f32)sub->unkE &&
                    func_800EFC7C((f32 *)sub, arg0) < sub->unk10) {
                    return elem - d->unk14;
                }
                break;
            }
        }
    }
    return -1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA5180/func_800CC338.s")
#else
// NONMATCHING: stack frame size / slot offsets only (frame 0x30 vs 0x38)
s32 func_800CC338(f32 *arg0, s32 arg1, s32 arg2)
{
    GcboundElem *elem;
    GcboundSub *first;
    GcboundSub *sub;
    GcboundSub *end;

    elem = (GcboundElem *)&D_8012AE84[arg1];
    if (func_800CC4D4((s32)arg0, arg1) != -1) {
        return -1;
    }
    first = (GcboundSub *)func_800CB8F0(elem);
    sub = first + arg2;
    if (sub->unk4 - (f32)sub->unkE < arg0[1] &&
        arg0[1] < sub->unk4 + (f32)sub->unkE &&
        func_800EFC7C((f32 *)sub, arg0) < sub->unk10) {
        return arg2;
    }
    end = (GcboundSub *)func_800CB910(elem);
    for (sub = first; sub < end; sub++) {
        if (sub->unk4 - (f32)sub->unkE < arg0[1] &&
            arg0[1] < sub->unk4 + (f32)sub->unkE &&
            func_800EFC7C((f32 *)sub, arg0) < sub->unk10) {
            return sub - first;
        }
    }
    return -1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA5180/func_800CC4D4.s")
#else
// NONMATCHING: stack frame size only (0x30 vs 0x38)
s32 func_800CC4D4(s32 arg0, s32 arg1)
{
    GcboundElem *elem;
    GcboundSub *first;
    GcboundSub *sub;
    GcboundSub *end;

    elem = (GcboundElem *)&D_8012AE84[arg1];
    if (!*(u8 *)((u8 *)elem + 3)) {
        return -1;
    }
    first = (GcboundSub *)func_800CB948(elem);
    end = (GcboundSub *)func_800CB968(elem);
    for (sub = first; sub < end; sub++) {
        if (sub->unk4 - (f32)sub->unkE < *(f32 *)(arg0 + 4) &&
            *(f32 *)(arg0 + 4) < sub->unk4 + (f32)sub->unkE &&
            func_800EFC7C((f32 *)sub, (f32 *)arg0) < sub->unk10) {
            return sub - first;
        }
    }
    return -1;
}
#endif

s32 func_800CC5E8()
{
    return D_8012AE80;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA5180/func_800CC5F4.s")
#else
// NONMATCHING: register allocation only (addu v1 vs addu t8; srl target t8 vs t9)
s32 func_800CC5F4(s32 arg0)
{
    Unk84a *p;

    p = &D_8012AE84[arg0];
    return p->unk0 >> 9;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA5180/func_800CC61C.s")
#else
// NONMATCHING: register allocation only (base in v1 vs t8; global in t6 vs t7)
u8 func_800CC61C(s32 arg0)
{
    Unk84b *p;

    p = &((Unk84b *)D_8012AE84)[arg0];
    return p->unk3;
}
#endif

void *func_800CC63C(arg0, arg1)
s32 arg0;
s32 arg1;
{
    Unk84a *p = &D_8012AE84[arg0];

    return (u8 *)func_800CB8F0(p) + arg1 * 24;
}

void *func_800CC684(arg0, arg1)
s32 arg0;
s32 arg1;
{
    Unk84a *p = &D_8012AE84[arg0];

    return (u8 *)func_800CB948(p) + arg1 * 24;
}

s32 func_800CC6CC(s32 arg0)
{
    return *(u16 *)((u8 *)func_800CC63C(arg0) + 0x14) & 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA5180/func_800CC6F4.s")
#else
// NONMATCHING: the cached first-sub pointer spills to sp+0x28 instead of sp+0x24 (one slot only)
s32 func_800CC6F4(s32 arg0, s32 arg1, s32 arg2)
{
    GcboundElem *elem;
    GcboundSub *first;
    GcboundSub *sub;
    GcboundSub *end;
    u32 kind;

    elem = (GcboundElem *)&D_8012AE94[arg1];
    first = (GcboundSub *)func_800CB8F0(elem);
    sub = first + arg2;
    kind = (((GcboundSubRaw *)sub)->unk14 << 12) >> 29;
    switch (kind) {
    case 0:
        if (func_800EFC7C((f32 *)sub, (f32 *)arg0) < sub->unk10) {
            return arg2;
        }
        break;
    case 1:
        if (sub->unk4 - (f32)sub->unkE < *(f32 *)(arg0 + 4) &&
            *(f32 *)(arg0 + 4) < sub->unk4 + (f32)sub->unkE &&
            func_800EFC7C((f32 *)sub, (f32 *)arg0) < sub->unk10) {
            return arg2;
        }
        break;
    case 2:
        if (sub->unk4 - (f32)sub->unkE < *(f32 *)(arg0 + 4) &&
            func_800EFC7C((f32 *)sub, (f32 *)arg0) < sub->unk10) {
            return arg2;
        }
        break;
    case 3:
        if (*(f32 *)(arg0 + 4) < sub->unk4 + (f32)sub->unkE &&
            func_800EFC7C((f32 *)sub, (f32 *)arg0) < sub->unk10) {
            return arg2;
        }
        break;
    }
    end = (GcboundSub *)func_800CB910(elem);
    for (sub = first; sub < end; sub++) {
        kind = (((GcboundSubRaw *)sub)->unk14 << 12) >> 29;
        switch (kind) {
        case 0:
            if (func_800EFC7C((f32 *)sub, (f32 *)arg0) < sub->unk10) {
                return sub - first;
            }
            break;
        case 1:
            if (sub->unk4 - (f32)sub->unkE < *(f32 *)(arg0 + 4) &&
                *(f32 *)(arg0 + 4) < sub->unk4 + (f32)sub->unkE &&
                func_800EFC7C((f32 *)sub, (f32 *)arg0) < sub->unk10) {
                return sub - first;
            }
            break;
        case 2:
            if (sub->unk4 - (f32)sub->unkE < *(f32 *)(arg0 + 4) &&
                func_800EFC7C((f32 *)sub, (f32 *)arg0) < sub->unk10) {
                return sub - first;
            }
            break;
        case 3:
            if (*(f32 *)(arg0 + 4) < sub->unk4 + (f32)sub->unkE &&
                func_800EFC7C((f32 *)sub, (f32 *)arg0) < sub->unk10) {
                return sub - first;
            }
            break;
        }
    }
    return -1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA5180/func_800CCAB0.s")
#else
// NONMATCHING: frame 0x48 vs 0x60 and no $s1..$s5 save order match; hi/lo (0.5f * arg3) are re-materialised in each
// branch instead of computed once before the branch, the compare against the sub y uses the y local, `move v1,kind`
// appears where the original keeps the kind in $t3, and loop ends use bc1fl like the original; calls and order identical
s32 func_800CCAB0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    GcboundDllState *d = (GcboundDllState *)&D_8012AE80;
    GcboundElem *elem;
    GcboundSub *first;
    GcboundSub *sub;
    GcboundSub *end;
    f32 y;
    f32 hi;
    f32 lo;
    u32 mask;
    u32 kind;

    elem = &d->unkC[arg1];
    if (!(elem->unk2 & 1)) {
        return -1;
    }
    if (*(u8 *)((u8 *)d + elem->unk14 + 0x18) == 0) {
        return -1;
    }
    first = (GcboundSub *)func_800CB8F0(elem);
    y = *(f32 *)(arg0 + 4);
    mask = arg4;
    sub = first + arg2;
    hi = y + (f32)arg3 * 0.5f;
    lo = y - (f32)arg3 * 0.5f;
    if (mask & 1) {
        kind = (((GcboundSubRaw *)sub)->unk14 << 12) >> 29;
        if ((kind & mask) != 0 && sub->unk4 <= hi && lo < sub->unk4 &&
            func_800EFC7C((f32 *)sub, (f32 *)arg0) < sub->unk10) {
            return arg2;
        }
        end = (GcboundSub *)func_800CB910(elem);
        for (sub = first; sub < end; sub++) {
            kind = (((GcboundSubRaw *)sub)->unk14 << 12) >> 29;
            if ((kind & mask) != 0 && sub->unk4 <= hi && lo < sub->unk4 &&
                func_800EFC7C((f32 *)sub, (f32 *)arg0) < sub->unk10) {
                return sub - first;
            }
        }
    } else {
        kind = (((GcboundSubRaw *)sub)->unk14 << 12) >> 29;
        if ((kind & mask) != 0) {
            if ((kind & 2) != 0 ||
                (sub->unk4 - (f32)sub->unkE <= y &&
                 y < sub->unk4 + (f32)sub->unkE)) {
                if (func_800EFC7C((f32 *)sub, (f32 *)arg0) < sub->unk10) {
                    return arg2;
                }
            }
        }
        end = (GcboundSub *)func_800CB910(elem);
        for (sub = first; sub < end; sub++) {
            kind = (((GcboundSubRaw *)sub)->unk14 << 12) >> 29;
            if ((kind & mask) != 0) {
                if ((kind & 2) != 0 ||
                    (sub->unk4 - (f32)sub->unkE <= *(f32 *)(arg0 + 4) &&
                     *(f32 *)(arg0 + 4) < sub->unk4 + (f32)sub->unkE)) {
                    if (func_800EFC7C((f32 *)sub, (f32 *)arg0) < sub->unk10) {
                        return sub - first;
                    }
                }
            }
        }
    }
    return -1;
}
#endif

s32 func_800CCDF4(s32 arg0, s32 *arg1, s32 *arg2, s32 arg3, s32 arg4)
{
    s32 v;

    if (*arg1 == -1) {
        v = func_800CBDD4((f32 *)arg0, arg3, arg4);
        *arg1 = v;
        if (v == -1) {
            *arg2 = -1;
            return 0;
        }
    }
    v = func_800CCAB0(arg0, *arg1, (*arg2 == -1) ? 0 : *arg2, arg3, arg4);
    *arg2 = v;
    if (v >= 0) {
        return 1;
    }
    v = func_800CBDD4((f32 *)arg0, arg3, arg4);
    *arg1 = v;
    if (v == -1) {
        *arg2 = -1;
        return 0;
    }
    v = func_800CCAB0(arg0, *arg1, 0, arg3, arg4);
    *arg2 = v;
    if (v >= 0) {
        return 1;
    }
    *arg1 = -1;
    return 0;
}

s32 func_800CCEF4(s32 arg0, s32 *arg1, s32 *arg2, s32 arg3)
{
    s32 v;

    if (*arg1 == -1) {
        v = func_800CC078((f32 *)arg0);
        *arg1 = v;
        if (v == -1) {
            *arg2 = -1;
            return 0;
        }
    }
    v = func_800CC6F4(arg0, *arg1, (*arg2 == -1) ? 0 : *arg2);
    *arg2 = v;
    if (v >= 0) {
        return 1;
    }
    v = func_800CC078((f32 *)arg0);
    *arg1 = v;
    if (v == -1) {
        *arg2 = -1;
        return 0;
    }
    v = func_800CC6F4(arg0, *arg1, 0);
    *arg2 = v;
    if (v >= 0) {
        return 1;
    }
    *arg1 = -1;
    return 0;
}

typedef struct {
    u8 pad0[4];
    u8 *unk4;
    u8 pad8[4];
    u8 *unkC;
    u8 pad10[4];
    u8 *unk14;
    u8 pad18[0xC8];
    u8 *unkE0;
} GcboundDefrag;

void func_800CCFEC(void)
{
    if (((GcboundDefrag *)&D_8012AE80)->unk4) {
        ((GcboundDefrag *)&D_8012AE80)->unk4 = defrag(((GcboundDefrag *)&D_8012AE80)->unk4);
    }
    if (((GcboundDefrag *)&D_8012AE80)->unkC) {
        ((GcboundDefrag *)&D_8012AE80)->unkC = defrag(((GcboundDefrag *)&D_8012AE80)->unkC);
    }
    if (((GcboundDefrag *)&D_8012AE80)->unk14) {
        ((GcboundDefrag *)&D_8012AE80)->unk14 = defrag(((GcboundDefrag *)&D_8012AE80)->unk14);
    }
    if (((GcboundDefrag *)&D_8012AE80)->unkE0) {
        ((GcboundDefrag *)&D_8012AE80)->unkE0 = defrag(((GcboundDefrag *)&D_8012AE80)->unkE0);
    }
}

typedef struct {
    f32 unk0[3];
    s16 unkC;
    s16 unkE;
    u8 pad10[8];
} GcboundElem800CD08C; /* size 0x18 */

extern s32 rand_iBounded(s32, s32);
extern f32 rand_fBounded(f32, f32);
extern void ml_vec3f_copy(f32 *, f32 *);
extern void ml_translateAngleDist(f32 *, f32, f32);

void func_800CD08C(s32 arg0, f32 *arg1)
{
    Unk84a *p;
    GcboundElem800CD08C *elem;
    void *base;
    s32 n;
    f32 angle;

    p = &D_8012AE84[arg0];
    n = p->unk0 >> 9;
    base = func_800CB8F0(p);
    do {
        elem = (GcboundElem800CD08C *)((u8 *)base + rand_iBounded(0, n) * 24);
        ml_vec3f_copy(arg1, elem->unk0);
        angle = rand_fBounded(0.0f, 359.0f);
        ml_translateAngleDist(arg1, angle, rand_fBounded(0.0f, (f32)(elem->unkC - 5)));
        arg1[1] += rand_fBounded((f32)(5 - elem->unkE), (f32)(elem->unkE - 5));
    } while (func_800CC4D4((s32)arg1, arg0) != -1);
}

void func_800CD1E0(s32 arg0, u32 *arg1, f32 arg2)
{
    f32 *p = (f32 *)arg1;

    func_800CD08C(arg0, p);
    if (p[1] < arg2) {
        p[1] = arg2;
    }
}
