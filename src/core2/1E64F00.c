#include "core2/1E64F00.h"

/* Same object as seen by the callback/update functions: unk0 is a callback, unk10 is passed on as an int. */
typedef struct {
    void (*unk0)(s32, s32);
    s32 unk4;
    u8 unk8;
    u8 pad9;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s32 unk10;
    f32 unk14;
    s16 unk18;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
} Struct_8008C124;

/* Same object as seen by the getters/setters: unk10 is read and written as a float. */
typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 pad9;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    f32 unk10;
    f32 unk14;
    s16 unk18;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
} Struct_8008C124b;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct_80126CC0;

extern struct {
    Struct_80126CC0 *start;
    Struct_80126CC0 *end;
} D_80126CC0;

/* The end pointer, named as the original object does. */
extern Struct_80126CC0 *D_80126CC4;

s32 func_8008B9C4(s16, s32 *);
s32 func_800DFCE8(s16);
s16 func_800DFD10(void);
Struct_80126CC0 *func_8008BAC0(s32 *);
void func_800DFAD0(s32);
void func_8008BBC0(Struct_80126CC0 *, Struct_80126CC0 *);
void func_8008BBF0(Struct_8008C124 *, s32);
s32 func_8008B90C(s16);
s32 func_8008BC6C(Struct_8008C124 *, s32);
s32 func_8008BCEC(Struct_8008C124 *, s32);
s32 func_8008BD1C(Struct_8008C124 *);
void func_800AE290(s16, s32, s32);
void func_800E0170(void *, s32, s32, s32);
void func_800DFD64(s32, s32, s32, f32);
s32 func_8008BD3C(Struct_8008C124 *);
void func_800DFCC0(s16);
void func_8008BD94(Struct_8008C124 *);
void func_8008BEB4(Struct_8008C124 *);
void func_8008B954(s16);

void func_8008B610(void) {
    Struct_80126CC0 *p;
    p = heap_alloc(0x3C);
    D_80126CC0.start = p;
    D_80126CC0.end = p + 10;
    func_8008BBC0(p, p + 10);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008B64C.s")
#else
// NONMATCHING: known unsolved pattern - the original clears D_80126CC4 and D_80126CC0 from one `lui $at` plus two `sw`;
// here each symbol gets its own lui. Also a dead `lui`/branch around the loop-end reload of D_80126CC4.
void func_8008B64C(void) {
    Struct_80126CC0 *p;

    for (p = D_80126CC0.start; p < D_80126CC4; p++) {
        if (p->unk4 != 0) {
            if (p->unk0 != 0) {
                func_800DFCC0(p->unk0);
                p->unk0 = 0;
                p->unk4 = 0;
            } else {
                p->unk4 = 0;
            }
        }
    }
    heap_free(D_80126CC0.start);
    D_80126CC4 = NULL;
    D_80126CC0.start = NULL;
}
#endif

void func_8008B6E0(void) {
    Struct_80126CC0 *p;

    for (p = D_80126CC0.start; p < D_80126CC0.end; p++) {
        if (p->unk4 != 0 && p->unk0 != 0 && p->unk2 < 0x3B) {
            func_800DFCC0(p->unk0);
            p->unk0 = 0;
        }
    }
}

void func_8008B768(void) {
    Struct_80126CC0 *p;
    s32 n;
    n = 0;
    for (p = D_80126CC0.start; p < D_80126CC0.end; p++) {
        if (p->unk4 != 0) {
            p->unk2 = 0;
            func_800DFCC0(p->unk0);
            p->unk0 = 0;
            n = (p - D_80126CC0.start) + 1;
        }
    }
    if (n < 10) {
        n = 10;
    }
    D_80126CC0.start = heap_realloc(D_80126CC0.start, n * sizeof(Struct_80126CC0));
    D_80126CC0.end = D_80126CC0.start + n;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008B850.s")
#else
// NONMATCHING: loop end re-read through a saved base register (s1) where the original reloads the D_80126CC4 symbol with lui/lw; scratch registers and s0/ra slots differ
void func_8008B850(void) {
    Struct_80126CC0 *p;

    for (p = D_80126CC0.start; p < D_80126CC0.end; p++) {
        if (p->unk4 != 0 && p->unk0 != 0) {
            p->unk2 = p->unk2 - 1;
            if (p->unk2 <= 0) {
                func_800DFCC0(p->unk0);
                p->unk0 = 0;
            }
        }
    }
}
#endif

s16 func_8008B8E0(void) {
    s32 sp1C;
    Struct_80126CC0 *p;
    p = func_8008BAC0(&sp1C);
    p->unk2 = 0;
    p->unk0 = 0;
    return sp1C;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008B90C.s")
#else
// NONMATCHING: zero result kept in $v0 instead of $v1, and the original's tail `move v0,v1` is folded away
s32 func_8008B90C(s16 arg0) {
    Struct_80126CC0 *p;
    s32 ret;

    p = &D_80126CC0.start[arg0 - 1];
    ret = 0;
    if (p->unk0 != 0) {
        return 1;
    }
    return ret;
}
#endif

void func_8008B954(s16 arg0) {
    Struct_80126CC0 *p;
    p = &D_80126CC0.start[arg0 - 1];
    if (p->unk0 != 0) {
        func_800DFCC0(p->unk0);
        p->unk0 = 0;
    }
    p->unk4 = 0;
    p->unk2 = p->unk4;
}

s32 func_8008B9C4(s16 arg0, s32 *arg1) {
    Struct_80126CC0 *p;
    p = &D_80126CC0.start[arg0 - 1];
    p->unk2 = 0x3C;
    if (p->unk0 != 0) {
        *arg1 = func_800DFCE8(p->unk0);
        return 0;
    }
    p->unk0 = func_800DFD10();
    *arg1 = func_800DFCE8(p->unk0);
    return 1;
}

void func_8008BA5C(void) {
    s32 n;
    n = D_80126CC0.end - D_80126CC0.start;
    D_80126CC0.start = defrag(D_80126CC0.start);
    D_80126CC0.end = D_80126CC0.start + n;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008BAC0.s")
#else
// NONMATCHING: register allocation (original keeps D_80126CC0 base in t1 and both n copies), loop test and store scheduling only
Struct_80126CC0 *func_8008BAC0(s32 *arg0) {
    Struct_80126CC0 *p;
    Struct_80126CC0 *end;
    s32 n;

    p = D_80126CC0.start;
    end = D_80126CC0.end;
    for (; p < end; p++) {
        if (p->unk4 == 0) {
            break;
        }
    }
    if (p == end) {
        n = D_80126CC0.end - D_80126CC0.start;
        D_80126CC0.start = heap_realloc(D_80126CC0.start, n * 6 + 0x3C);
        D_80126CC4 = (Struct_80126CC0 *)((u8 *)D_80126CC0.start + n * 6 + 0x3C);
        p = (Struct_80126CC0 *)((u8 *)D_80126CC0.start + n * 6);
        func_8008BBC0(p, D_80126CC0.end);
    }
    p->unk4 = 1;
    *arg0 = (p - D_80126CC0.start) + 1;
    return p;
}
#endif

void func_8008BBC0(Struct_80126CC0 *arg0, Struct_80126CC0 *arg1) {
    Struct_80126CC0 *p;
    for (p = arg0; p < arg1; p++) {
        p->unk4 = 0;
        p->unk0 = 0;
        p->unk2 = p->unk4;
    }
}

void func_8008BBF0(Struct_8008C124 *arg0, s32 arg1) {
    s32 sp1C;
    if (!func_8008B9C4((&arg0->unkA)[arg1], &sp1C)) {
        func_800DFAD0(sp1C);
    }
}

void func_8008BC2C(Struct_8008C124 *arg0) {
    func_8008BBF0(arg0, arg0->unk8);
}

void func_8008BC4C(s32 arg0)
{
    func_8008BBF0(arg0,0x2);
}

s32 func_8008BC6C(Struct_8008C124 *arg0, s32 arg1) {
    return func_8008B90C((&arg0->unkA)[arg1]);
}

s32 func_8008BC94(Struct_8008C124 *arg0) {
    return func_8008BC6C(arg0, arg0->unk8);
}

s32 func_8008BCB4(Struct_8008C124 *arg0) {
    return func_8008BC6C(arg0, arg0->unk8 ? 0 : 1);
}

s32 func_8008BCEC(Struct_8008C124 *arg0, s32 arg1) {
    s32 sp1C;
    func_8008B9C4((&arg0->unkA)[arg1], &sp1C);
    return sp1C;
}

s32 func_8008BD1C(Struct_8008C124 *arg0) {
    return func_8008BCEC(arg0, arg0->unk8);
}

s32 func_8008BD3C(Struct_8008C124 *arg0) {
    return func_8008BCEC(arg0, arg0->unk8 ? 0 : 1);
}

s32 func_8008BD74(s32 arg0)
{
    return func_8008BCEC(arg0,0x2);
}

void func_8008BD94(Struct_8008C124 *arg0) {
    if (arg0->unk1B == 1 && func_8008BC94(arg0)) {
        arg0->unk8 = arg0->unk8 ? 0 : 1;
    }
    arg0->unk1B = 0;
    if (arg0->unk14 < 1.0f && func_8008BCB4(arg0)) {
        func_800E0170(asset_load(arg0->unk18), arg0->unk10, arg0->unk1E, func_8008BD1C(arg0));
        func_800DFD64(func_8008BD1C(arg0), func_8008BD3C(arg0), func_8008BD1C(arg0), arg0->unk14);
    } else {
        func_800E0170(asset_load(arg0->unk18), arg0->unk10, arg0->unk1E, func_8008BD1C(arg0));
    }
}

void func_8008BEB4(Struct_8008C124 *arg0) {
    if (arg0->unk1B == 1 && arg0->unk1D == 0) {
        if (func_8008BC94(arg0)) {
            arg0->unk8 = arg0->unk8 ? 0 : 1;
            func_8008BC4C((s32)arg0);
        }
    } else if (arg0->unk1B == 2) {
        func_8008BC2C(arg0);
    }
    arg0->unk1B = 0;
    if ((arg0->unk14 < 1.0f || arg0->unk1A) && func_8008BCB4(arg0) && arg0->unk1D == 0) {
        arg0->unk1A = 0;
        func_800E0170(asset_load(arg0->unk18), arg0->unk10, arg0->unk1E, func_8008BD74((s32)arg0));
        func_800DFD64(func_8008BD1C(arg0), func_8008BD3C(arg0), func_8008BD74((s32)arg0), arg0->unk14);
    } else {
        func_800E0170(asset_load(arg0->unk18), arg0->unk10, arg0->unk1E, func_8008BD1C(arg0));
        if (arg0->unk1D && arg0->unk18) {
            arg0->unk1D = 0;
        }
    }
}

void func_8008C038(Struct_8008C124 *arg0) {
    if (arg0->unk1C == 1) {
        func_8008BEB4(arg0);
    } else {
        func_8008BD94(arg0);
    }
    if (arg0->unk0 != NULL) {
        arg0->unk0(func_8008BD1C(arg0), arg0->unk4);
    }
}

void func_8008C0AC(Struct_8008C124b *arg0)
{
    arg0->unk1B = 1;
}

s32 func_8008C0B8(void)
{
	return 0x20;
}

s32 func_8008C0C0(Struct_8008C124b *arg0)
{
    return arg0->unk18;
}

f32 func_8008C0C8(s32 arg0)
{
    return ((Struct_8008C124b *)arg0)->unk10;
}

f32 func_8008C0D0(Struct_8008C124b *arg0)
{
    return arg0->unk14;
}

void func_8008C0D8(Struct_8008C124 *arg0) {
    func_8008B954(arg0->unkA);
    func_8008B954(arg0->unkC);
    if (arg0->unk1C == 1) {
        func_8008B954(arg0->unkE);
    }
}

void func_8008C1B8(Struct_8008C124b *, s32);
void func_8008C1C0(Struct_8008C124b *, f32);
void func_8008C1E4(Struct_8008C124b *, f32);
void func_8008C1D4(Struct_8008C124b *, s32);
s16 func_8008B8E0();

void func_8008C124(Struct_8008C124b *arg0, s32 arg1)
{
    arg0->unk1C = arg1;
    func_8008C1B8(arg0, 0);
    func_8008C1C0(arg0, 0.0f);
    func_8008C1E4(arg0, 1.0f);
    func_8008C1D4(arg0, 0);
    arg0->unk1B = 0;
    arg0->unk1D = 1;
    arg0->unk1A = 0;
    arg0->unk8 = 0;
    arg0->unkA = func_8008B8E0();
    arg0->unkC = func_8008B8E0();
    if (arg0->unk1C == 1) {
        arg0->unkE = func_8008B8E0();
    }
}

void func_8008C1B8(Struct_8008C124b *arg0, s32 arg1)
{
    arg0->unk18 = arg1;
}

void func_8008C1C0(Struct_8008C124b *arg0, f32 arg1)
{
    arg0->unk10 = arg1;
}

void func_8008C1CC(Struct_8008C124b *arg0, s32 arg1)
{
    arg0->unk1E = arg1;
}

void func_8008C1D4(Struct_8008C124b *arg0, s32 arg1)
{
    arg0->unk0 = arg1;
}

void func_8008C1DC(Struct_8008C124b *arg0, s32 arg1)
{
    arg0->unk4 = arg1;
}

void func_8008C1E4(Struct_8008C124b *arg0, f32 arg1)
{
    arg0->unk14 = arg1;
}

void func_8008C1F0(Struct_8008C124 *arg0, s32 arg1) {
    arg0->unk1A = 1;
}

void func_8008C200(s16 arg0, s32 arg1, Struct_8008C124 *arg2) {
    func_800AE1E8(arg0, arg1, func_8008BD1C(arg2));
}

void func_8008C238(s16 arg0, s32 arg1, Struct_8008C124 *arg2) {
    func_800AE290(arg0, arg1, func_8008BD1C(arg2));
}

void func_8008C270(Struct_8008C124 *arg0) {
    arg0->unk1B = 2;
}

s32 func_8008C27C(Struct_8008C124 *arg0) {
    return func_8008BD1C(arg0);
}
