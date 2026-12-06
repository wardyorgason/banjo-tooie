#define func_800D731C func_800D731C_header_proto
#define func_800D62E4 func_800D62E4_header_proto
#define func_8001B710 func_8001B710_header_proto
#include "core2/1EAF950.h"
#undef func_800D731C
#undef func_800D62E4
#undef func_8001B710

/* The header declares this void; the original's result is used (realloc). */
void *func_8001B710(s16, s32);

/* The header declares a u16 parameter; the original passes $a0 through unextended. */
u8 func_800D731C(s32);

/* Old-style definition: the original only uses $a0 (no argument home slots). */
void func_800D62E4();

typedef struct {
    u8 pad0[0x184];
    s16 unk184;
    s16 unk186;
    s32 unk188;
    s32 unk18C;
    f32 unk190;
    f32 unk194;
    s32 unk198;
    s32 unk19C;
    s32 unk1A0;
    s32 unk1A4;
    u8 unk1A8;
} GlSplineState;

extern GlSplineState D_8012BE70;
extern f32 D_8012C000;
extern s16 D_8011B910;
extern s16 D_8012BE64;
extern s32 D_8012BFFC;
extern s32 D_8012BF70[];
extern u8 *D_8012C014;

typedef struct {
    u8 unk0;
    u8 pad[11];
} unk12;

typedef struct {
    s8 unk0;
    u8 pad[11];
} unkByte;

typedef struct {
    u16 unk0;
    u8 pad[10];
} unk12u16;

extern u8 D_8012B80A[];
extern s16 D_8012BFF4;
extern s16 D_8012BFF6;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
} unkD7DE8;

void *func_80105494(Actor *);

s32 func_800D6550(unkD_8012B800 *);
s32 func_800D56C4(void *);
void *func_800D5804(void *, s32);
void func_800D5E54(void *);
s32 func_800D5E94(void *);
extern s16 D_8012BE60;

s32 func_800D6254(s32);
s32 func_800D8070(s32, s32, s32, s32);
void _glsplinecs_entrypoint_1(void *, s32);
s32 func_800D5950(s32);
s32 func_800D5EB4(s32, ModelBin *, s32);
s32 func_8001211C(void);
void func_800D7050(s32, s32);
void func_800D7184(s32, s32);
f32 _glintrosyncDll_entrypoint_5(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D6060.s")
#else
// NONMATCHING: register allocation (hi/lo in a1/a2), frame 40 vs 32, branch inversion/layout of the hi<0 test
s32 func_800D6060(s32 arg0)
{
    s32 count;
    s32 hi;
    s32 lo;
    s32 mid;

    count = D_8012BE62;
    hi = count - 1;
    lo = 0;
    mid = 0;
    if (hi >= 0) {
        do {
            mid = (hi + lo) >> 1;
            if ((s32)D_8012B800[mid].id < arg0) {
                lo = mid + 1;
                if (lo < count) {
                    if (arg0 < (s32)D_8012B800[lo].id) {
                        mid = lo;
                        break;
                    }
                }
                else {
                    mid = count;
                    break;
                }
            }
            else {
                hi = mid - 1;
                if (hi < 0) {
                    mid = 0;
                    break;
                }
                if ((s32)D_8012B800[hi].id < arg0) {
                    break;
                }
            }
        } while (hi >= lo);
    }
    if (mid < 0) {
        mid = 0;
    }
    else if (mid > count) {
        mid = count;
    }
    if (mid < count) {
        aligned4_memmove(&D_8012B800[mid + 1], &D_8012B800[mid], (count - mid) * 12);
    }
    return mid;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D61B4.s")
#else
// NONMATCHING: identical instructions; the lhu comes after lw ra and addiu sp before jr ra (scheduling only)
void func_800D61B4(unkD_8012B800 *arg0)
{
    unkD_8012B800 *p;
    s32 count;

    count = (D_8012BE62 - (arg0 - D_8012B800)) - 1;
    if (count > 0) {
        aligned4_memmove(arg0, arg0 + 1, count * 12);
    }
    D_8012BE62--;
    p = &D_8012B800[D_8012BE62];
    *(u8 *)((u8 *)p + 3) &= 0xFFE1;
    *(u16 *)((u8 *)p + 8) |= 0xFFFC;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D6254.s")
#else
// NONMATCHING: only the lo/hi register assignment differs ($v0 and $v1 swapped throughout)
s32 func_800D6254(s32 arg0)
{
    s32 lo;
    s32 hi;
    s32 mid;
    s32 id;

    lo = 0;
    hi = D_8012BE62 - 1;
    if (hi >= 0) {
        do {
            mid = (hi + lo) >> 1;
            id = D_8012B800[mid].id;
            if (id < arg0) {
                lo = mid + 1;
            }
            else if (arg0 < id) {
                hi = mid - 1;
            }
            else {
                return mid;
            }
        } while (hi >= lo);
    }
    return -1;
}
#endif

void func_800D62E4(s32 arg0)
{
    s32 idx;
    unkD_8012B800 *p;

    if (D_8012BE64 == 0) {
        return;
    }
    idx = func_800D6254(arg0);
    p = &D_8012B800[idx];
    if (p->unk0_1 == 2 && p->unk8_17 && !p->unk8_16) {
        p->unk8_17 = 0;
    }
    D_8012BE64 = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D6378.s")
#else
// NONMATCHING: jump table label (.rodata vs jtbl_) only
s32 func_800D6378(unkD_8012B800 *arg0)
{
    s32 ret = 0; // original returns an uninitialised stack slot in the case-1/default path; only caller ignores it

    switch (arg0->unk0_1) {
        case 2:
            ret = func_800D56C4(arg0->unk4);
            if (arg0->unk8_0 != 0) {
                func_800DBB9C(arg0->unk8_0);
                arg0->unk8_0 = 0;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            ret = func_800D56C4(arg0->unk4);
            break;
        case 1:
        default:
            break;
    }
    func_800D61B4(arg0);
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D6408.s")
#else
// NONMATCHING: jump table label and offset (.rodata vs jtbl_) only
s32 func_800D6408(unkD_8012B800 *arg0)
{
    s32 ret;

    switch (arg0->unk0_1) {
        case 6:
        case 7:
            if ((s32)(arg0->unk0_5 + 1) < func_8001211C()) {
                ret = func_800D56C4(arg0->unk4);
            }
            else {
                func_800D5E54(arg0->unk4);
                ret = -1;
            }
            break;
        case 2:
            if ((s32)(arg0->unk0_5 + 1) < func_8001211C()) {
                ret = func_800D56C4(arg0->unk4);
            }
            else if (!arg0->unk8_17 && !arg0->unk8_16 && !arg0->unk0_0) {
                ret = func_800D56C4(arg0->unk4);
            }
            else {
                func_800D5E54(arg0->unk4);
                ret = -1;
            }
            if (arg0->unk8_0 != 0) {
                func_800DBB9C(arg0->unk8_0);
                arg0->unk8_0 = 0;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 8:
        case 9:
            ret = func_800D56C4(arg0->unk4);
            break;
        case 1:
        default:
            break;
    }
    func_800D61B4(arg0);
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D6550.s")
#else
// NONMATCHING: jump table label; an extra "move v0,zero" hoisted to the entry and the final return-0 tail merged (same values returned)
s32 func_800D6550(unkD_8012B800 *arg0)
{
    switch (arg0->unk0_1) {
        case 1:
        case 9:
            return 0;
        case 3:
        case 4:
        case 5:
        case 8:
            if (func_800D5E94(arg0->unk4) == 0) {
                arg0->unk4 = func_800D5804(arg0->unk4, 1);
            }
            return 1;
        case 6:
        case 7:
            if ((s32)(arg0->unk0_5 + 1) < func_8001211C()) {
                arg0->unk4 = func_800D5804(arg0->unk4, 1);
                return 1;
            }
            return 0;
        case 2:
            if ((s32)(arg0->unk0_5 + 1) < func_8001211C()) {
                if (func_800D5E94(arg0->unk4) == 0) {
                    arg0->unk4 = func_800D5804(arg0->unk4, 1);
                }
            }
            else if (!arg0->unk8_17 && !arg0->unk8_16 && !arg0->unk0_0) {
                if (func_800D5E94(arg0->unk4) == 0) {
                    arg0->unk4 = func_800D5804(arg0->unk4, 1);
                }
                return 1;
            }
            return 0;
        default:
            return 0;
    }
}
#endif

void func_800D66AC(void) {
    s32 i;

    for (i = 0; i < 136; i++) {
        D_8012B800[i].unk0_1 = 0;
        D_8012B800[i].id = 0x3FFF;
        D_8012B800[i].unk4 = NULL;
    }
    D_8011B910 = -1;
    D_8012BE62 = 0;
}

void* asset_load(s32 id) {
    s32 index; // sp34
    u32 sp30;
    unkD_8012B800* sp2C;
    void* sp28;
    void* sp24;

    index = func_800D6254(id);
    // If the asset is already loaded, return it.
    if (index != -1) {
        D_8011B910 = index;
        D_8012BE64 = id;
        sp2C = &D_8012B800[index];
        if (sp2C->unk0_1 == 2) {
            if (func_8001211C() == sp2C->unk0_5) {
                if (sp2C->unk8_17) {
                    sp2C->unk8_16 = 1;
                }
                else {
                    sp2C->unk8_17 = 1;
                }
            }
            else {
                if (func_8001211C() == sp2C->unk0_5 + 1) {
                    sp2C->unk0_0 = sp2C->unk8_17 || sp2C->unk8_16;
                }
                sp2C->unk8_17 = 1;
                sp2C->unk8_16 = 0;
            }
        }
        sp2C->unk0_5 = func_8001211C();
        return sp2C->unk4;
    }
    // Otherwise, try to load the asset.
    else {
        // No free asset slots, so the asset can't be loaded.
        if (D_8012BE62 >= (u32)ARRLEN(D_8012B800) - 1) {
            return NULL;
        }
        sp30 = func_800D58FC(id);
        sp28 = func_800D5B34(id);
        if (sp28 == 0) {
            D_8012BE64 = 0;
            return NULL;
        }
        index = func_800D6060(id);
        sp2C = &D_8012B800[index];
        D_8012BE62++;
        D_8011B910 = index;
        sp2C->unk0_5 = func_8001211C();
        sp2C->unk4 = sp28;
        sp2C->unk8_12 = 0;
        sp2C->unk8_8 = 0;
        sp2C->id = id;
        D_8012BE64 = id;
        switch (sp30) {
        case 0:
            sp2C->unk0_1 = 2;
            sp2C->unk8_17 = 1;
            sp2C->unk8_16 = 0;
            sp2C->unk8_0 = 0;
            if (sp2C->unk4->unk2C != 0) {
                sp24 = (u8*)sp2C->unk4 + sp2C->unk4->unk2C;
            }
            else {
                sp24 = NULL;
            }
            if (sp24 != NULL) {
                sp2C->unk8_0 = func_800DBA84();
                func_800DBBF8(sp2C->unk8_0, sp24);
            }
            break;
        case 1:
            sp2C->unk0_1 = 1;
            break;
        case 3:
        case 10:
            sp2C->unk0_1 = 4;
            break;
        case 5:
            sp2C->unk0_1 = 3;
            break;
        case 6:
            sp2C->unk0_1 = 5;
            break;
        case 7:
            sp2C->unk0_1 = 6;
            break;
        case 8:
            sp2C->unk0_1 = 7;
            break;
        case 2:
            sp2C->unk0_1 = 8;
            break;
        case 9:
            sp2C->unk0_1 = 9;
            break;
        }
        return sp28;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D6B0C.s")
#else
// NONMATCHING: frame 40 vs 32 and register numbers only
void *func_800D6B0C(s32 arg0)
{
    unkD_8012B800 *p;
    s32 idx;

    idx = func_800D6254(arg0);
    if (idx != -1) {
        D_8012BE64 = arg0;
        if (D_8012B800[idx].unk0_1 == 2) {
            if (func_8001211C() == (s32)D_8012B800[idx].unk0_5) {
                if (D_8012B800[idx].unk8_17) {
                    *(u8 *)((u8 *)&D_8012B800[idx] + 9) |= 1;
                }
                else {
                    *(u8 *)((u8 *)&D_8012B800[idx] + 9) |= 2;
                }
            }
            else {
                *(u8 *)((u8 *)&D_8012B800[idx] + 9) |= 2;
            }
        }
        p = &D_8012B800[idx];
        p->unk0_5 = func_8001211C();
        return p->unk4;
    }
    return NULL;
}
#endif

s32 func_800D6C34(s32 arg0)
{
    if (func_800D6254(arg0) != -1) {
        return 1;
    }
    return 0;
}

s32 func_800D6408(unkD_8012B800 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D6C64.s")
#else
// NONMATCHING: original materialises D_8012B800 in two registers (t7 for the pointer, s1 for the loop bound); ours reuses s1
void func_800D6C64(void)
{
    s32 i;
    unkD_8012B800 *p;

    i = D_8012BE62 - 1;
    if (i < 0) {
        return;
    }
    p = &D_8012B800[i];
    do {
        if ((s32)p->id < 0x1DDD || (s32)p->id >= 0x1ED8) {
            func_800D6408(p);
        }
        p--;
    } while (p >= D_8012B800);
}
#endif

s32 func_800D6CEC(s32 arg0)
{
    s32 i;

    i = func_800D6254(arg0);
    if (i != -1) {
        if (D_8012B800[i].unk8_12) {
            return 1;
        }
        return func_800D6408(&D_8012B800[i]);
    }
    return 2;
}

void func_800D6D68(void)
{
    s32 i;
    s32 count;
    unkD_8012B800 *p;

    i = 0;
    count = 0;
    do {
        p = &D_8012B800[D_8012BE60];
        if ((s32)p->id != 0x3FFF && (*(u8 *)((u8 *)p + 0xA) & 0xF) == 0) {
            func_800D6550(p);
            count++;
        }
        D_8012BE60++;
        if (D_8012BE60 >= D_8012BE62) {
            D_8012BE60 = 0;
        }
        i++;
    } while (i < 32 && count < 8);
}

extern s32 D_8011B914;
s32 func_800A9F14(s32);
s32 func_800A9F30(void);
s32 func_800D6378(unkD_8012B800 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D6E54.s")
#else
// NONMATCHING: register numbers, a2 spill slot 64 vs 68, branch-likely loop back-edge, .rodata vs D_ labels
void func_800D6E54(s32 arg0)
{
    s32 a2;
    s32 i;
    s32 t1;
    unkD_8012B800 *p;

    if (!(0.85f < (f32)D_8012BE62 * 0.0073529412f)) {
        if (func_800A9F30() != 0 && arg0 == 1) {
            return;
        }
    }
    a2 = func_8001211C() - func_800A9F14(arg0);
    if (arg0 == 1) {
        i = 8;
    }
    else {
        i = D_8012BE62 - 1;
    }
    if (i < 0) {
        return;
    }
    do {
        p = &D_8012B800[D_8011B914];
        t1 = p->unk0_1;
        if (t1 != 0 && ((u32)*(u16 *)((u8 *)p + 0xA) >> 12) == 0) {
            if ((s32)(*(u32 *)p >> 5) < a2
                || (arg0 == 3
                    && (t1 == 1 || t1 == 2 || t1 == 6 || t1 == 7 || t1 == 5 || t1 == 8))) {
                func_800D6378(p);
                if (D_8011B914 > 0) {
                    D_8011B914--;
                }
            }
        }
        i--;
        if (D_8011B914 < D_8012BE62 - 1) {
            D_8011B914++;
        }
        else {
            D_8011B914 = 0;
        }
    } while (i >= 0);
}
#endif

void func_800D7050(s32 arg0, s32 arg1)
{
    if (arg1 != 0) {
        D_8012B800[arg0].unk8_12++;
    }
    else {
        D_8012B800[arg0].unk8_12--;
    }
}

void func_800D70D0(s32 arg0)
{
    func_800D7050(D_8011B910, arg0);
}

s32 func_800D70F8(s32 arg0, s32 arg1)
{
    s32 i;

    i = func_800D6254(arg0);
    if (i != -1) {
        func_800D7050(i, arg1);
        return 1;
    }
    return 0;
}

s32 func_800D7138(s32 arg0)
{
    s32 i;

    i = func_800D6254(arg0);
    if (i != -1) {
        return (u32)*(u16 *)(D_8012B80A + i * 12) >> 12;
    }
    return -1;
}

void func_800D7184(s32 arg0, s32 arg1)
{
    if (arg1 != 0) {
        D_8012B800[arg0].unk8_8++;
    }
    else {
        D_8012B800[arg0].unk8_8--;
    }
}

void func_800D71F4(s32 arg0)
{
    func_800D7184(D_8011B910, arg0);
}

s32 func_800D721C(s32 arg0, s32 arg1)
{
    s32 i;

    i = func_800D6254(arg0);
    if (i != -1) {
        func_800D7184(i, arg1);
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D725C.s")
#else
// NONMATCHING: only the frame size (48 vs 40) and stack slot offsets differ
void *func_800D725C(s32 arg0)
{
    s32 idx;
    unkD_8012B800 *p;
    s32 t;

    idx = func_800D6254(arg0);
    if (idx == -1) {
        return asset_load(arg0);
    }
    D_8011B910 = idx;
    p = &D_8012B800[idx];
    p->unk0_5 = func_8001211C();
    t = func_800D5950(arg0);
    if (func_800D5EB4(arg0, p->unk4, t) != 0) {
        return p->unk4;
    }
    return NULL;
}
#endif

u8 func_800D731C(s32 arg0)
{
    s32 i;

    i = func_800D6254(arg0);
    if (i != -1 && D_8012B800[i].unk0_1 == 2) {
        return D_8012B800[i].unk8_0;
    }
    return 0;
}

s32 func_800D738C(s32 arg0)
{
    return func_800D58FC(arg0);
}

void func_800D73AC()
{
    func_800D59C0();
}

s32 func_800D73CC(s32 arg0)
{
    s32 ret;

    if (func_800D6254(arg0) == -1) {
        ret = 0;
    }
    else {
        ret = 1;
    }
    return ret;
}

void *func_800D7400(void)
{
    return &D_8012BE70;
}

void func_800D740C(void)
{
    D_8012BFFC = 0;
}

void func_800D7418()
{
    _glsplineDll_entrypoint_0(&D_8012BE70);
}

void func_800D743C()
{
    _glsplineDll_entrypoint_1(&D_8012BE70);
}

void func_800D7460()
{
    func_800D743C();
    func_800D7418();
}

s32 func_800D7488(s16 arg0, s16 arg1)
{
    s16 *p0;
    s16 *p1;

    D_8012BE70.unk188++;
    p0 = func_8001B710(D_8012BE70.unk184, D_8012BE70.unk188 * 2);
    p1 = func_8001B710(D_8012BE70.unk186, D_8012BE70.unk188 * 2);
    p0[D_8012BE70.unk188 - 1] = arg0;
    p1[D_8012BE70.unk188 - 1] = arg1;
    return D_8012BE70.unk188 - 1;
}

void *func_800D7520(s32 arg0)
{
    void *ret;
    s32 idx;

    if (arg0 == -1) {
        return NULL;
    }
    idx = arg0;
    ret = func_8001B798(D_8012BFF4);
    return func_8001B798(*(s16 *)((u8 *)ret + idx * 2));
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D7570.s")
#else
// NONMATCHING: register choice and branch direction for the final select
void *func_800D7570(s32 arg0)
{
    void *ret;
    s16 *tbl;
    u8 *p;
    s32 idx;

    idx = arg0;
    tbl = func_8001B798(D_8012BFF6);
    if (idx == -1) {
        ret = NULL;
    }
    else {
        p = func_8001B798(tbl[idx]);
        ret = (*(s32 *)p != 0) ? p + 4 : NULL;
    }
    return ret;
}
#endif

void *func_8001B798(s16);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D75DC.s")
#else
// NONMATCHING: same walk (p=base+4, stride 0x14, end=base+count*0x14+4, accepts *p<arg or arg==1&&*p==1) and the same two calls to func_8001B798, but the loop guard is a while at the top instead of the original's bottom test with bc1tl branch-likely, 1.0f is materialised once rather than re-lui'd, and addu operands / registers differ.
s32 func_800D75DC(s32 arg0, f32 arg1)
{
    u8 *tbl;
    u8 *base;
    s32 count;
    f32 *p;
    f32 *end;
    s32 i;
    f32 cur;

    tbl = func_8001B798(D_8012BFF6);
    if (arg0 == -1) {
        return 0;
    }
    base = func_8001B798(*(s16 *)(tbl + arg0 * 2));
    count = *(s32 *)base;
    if (count == 0) {
        return 0;
    }
    p = (f32 *)(base + 4);
    end = (f32 *)(base + count * 0x14 + 4);
    i = 0;
    while (p < end) {
        if (*p < arg1 || (arg1 == 1.0f && *p == 1.0f)) {
            p = (f32 *)((u8 *)p + 0x14);
            i++;
        }
        else {
            break;
        }
    }
    return i;
}
#endif

f32 func_800C7AE4(void *, f32, f32);

f32 func_800D7708(s32 arg0, f32 arg1, s32 arg2)
{
    return func_800C7AE4(func_800D7520(arg0), arg1, 1.0f) / ((f32)arg2 / 4);
}

typedef struct {
    u8 pad0[0x26];
    /* 0x26 */ u8 unk26;
    u8 pad27[4];
    /* 0x2B */ u8 unk2B;
} SplineFlags_1EAF950;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D7754.s")
#else
// NONMATCHING: jump table label (.rodata vs jtbl_80125CD0), temp register rotation, and the u8 clear emitted as andi 0xC0 where the -O0 original keeps the unwidened andi 0xFFC0
void func_800D7754(Actor *arg0, s32 arg1)
{
    SplineFlags_1EAF950 *p = func_80105494(arg0);

    switch (arg1) {
    case 1:
        *(u16 *)&p->unk26 &= 0xFE3F;
        p->unk2B &= 0xC0;
        p->unk26 |= 0x20;
        p->unk26 |= 0x80;
        p->unk26 |= 0x40;
        break;
    case 2:
        *(u16 *)&p->unk26 &= 0xFE3F;
        p->unk2B &= 0xC0;
        p->unk26 &= ~0x20;
        p->unk26 &= ~0x80;
        break;
    case 3:
        *(u16 *)&p->unk26 &= 0xFE3F;
        p->unk2B &= 0xC0;
        p->unk26 &= ~0x20;
        p->unk26 |= 0x80;
        break;
    case 4:
        *(u16 *)&p->unk26 &= 0xFE3F;
        p->unk2B &= 0xC0;
        p->unk26 &= ~0x20;
        p->unk26 &= ~0x40;
        break;
    case 5:
        *(u16 *)&p->unk26 &= 0xFE3F;
        p->unk2B &= 0xC0;
        p->unk26 &= ~0x20;
        p->unk26 |= 0x40;
        break;
    case 6:
        *(u16 *)&p->unk26 &= 0xFE3F;
        p->unk2B &= 0xC0;
        p->unk26 &= ~0x20;
        p->unk26 &= ~0x80;
        p->unk26 &= ~0x40;
        break;
    case 7:
        *(u16 *)&p->unk26 &= 0xFE3F;
        p->unk2B &= 0xC0;
        p->unk26 &= ~0x20;
        p->unk26 |= 0x80;
        p->unk26 |= 0x40;
        break;
    }
}
#endif

void func_800D7900(s32 arg0) 
{
}
void func_800D7908(f32 *arg0, f32 *arg1)
{
    f32 sp1C[3];

    func_800A516C(sp1C, arg1, arg0 + 1);
    arg0[0x15] = sp1C[1];
    arg0[0x14] = sp1C[0];
}

typedef struct {
    u32 unk0;
    u8 pad4[0x8];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    u8 pad18[0xC];
    u32 unk24;
    u32 unk28;
    u8 pad2C[0x4];
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    u32 unk40;
    u32 unk44;
} SplineActorState_1EAF950;

void func_800C810C(void *, f32, f32 *, f32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D7948.s")
#else
// NONMATCHING: register numbers, stack slot offsets, and scheduling of the strided position loops
void func_800D7948(Actor *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    SplineActorState_1EAF950 *p;
    f32 sp54[3];
    f32 sp64[3];
    f32 sp70[3];
    f32 sp40[3];
    f32 frac;
    f32 cur;
    s32 i;
    u32 u;
    s16 *src;

    p = func_80105494(arg0);
    if (arg1 & 0x300) {
        func_800C810C(func_800D7520(((s32)p->unk0 << 21) >> 22), p->unkC, sp70, sp64);
        if (arg1 & 1) {
            if (arg1 & 0x100) {
                arg0->unk54 = sp64[1];
            }
            if (arg1 & 0x200) {
                arg0->unk50 = sp64[0];
            }
        }
        else {
            if (arg1 & 0x100) {
                if (180.0f <= sp64[1]) {
                    arg0->unk54 = sp64[1] - 180.0f;
                }
                else {
                    arg0->unk54 = sp64[1] + 180.0f;
                }
            }
            if (arg1 & 0x200) {
                arg0->unk50 = 360.0f - sp64[0];
            }
        }
    }
    u = (p->unk24 << 23) >> 29;
    if (u != 0) {
        src = (s16 *)(D_8012C014 + (u - 1) * 12);
        if (*(u32 *)src & 0x40000000) {
            for (i = 0; i < 3; i++) {
                sp54[i] = (f32)src[i + 1];
            }
        }
        else {
            for (i = 0; i < 3; i++) {
                sp54[i] = (f32)*(s16 *)(**(s32 **)((u8 *)src + 8) + i * 2 + 4);
            }
        }
        func_800D7908((f32 *)arg0, sp54);
    }
    else if ((p->unk28 & 0x3F) != 0) {
        func_800D7908((f32 *)arg0,
                      (f32 *)((u8 *)func_80106790((Unk80132ED0 *)D_8012BF70[p->unk28 & 0x3F]) + 4));
    }
    else if (p->unk24 & 0x2000) {
        activePlayer_getCoords(sp40);
        func_800D7908((f32 *)arg0, sp40);
    }
    else {
        cur = (p->unk44 >> 31) ? D_8012C000 : p->unkC;
        if (p->unk38 <= cur && cur < p->unk3C) {
            frac = (cur - p->unk38) / (p->unk3C - p->unk38);
            if (((p->unk44 << 1) >> 30) & 1) {
                if (arg1 & 0x800) {
                    arg0->unk54 = ml_normalizeAngle_f(
                        func_800F1DCC((f32)(p->unk40 >> 23), (f32)((p->unk40 << 9) >> 23)) * frac
                        + (f32)((p->unk40 << 9) >> 23));
                }
                if (arg1 & 0x1000) {
                    arg0->unk50 = ml_normalizeAngle_f(
                        func_800F1DCC((f32)((p->unk44 << 3) >> 23), (f32)((p->unk40 << 18) >> 23)) * frac
                        + (f32)((p->unk40 << 18) >> 23));
                }
            }
            if (((p->unk44 << 1) >> 30) & 2) {
                p->unk14 = (p->unk34 - p->unk30) * frac + p->unk30;
            }
        }
        else if (p->unk38 != 0.0f || p->unk3C != 0.0f) {
            p->unk38 = 0.0f;
            *(u8 *)((u8 *)p + 0x44) &= 0xFF7F;
            p->unk3C = 0.0f;
        }
    }
    func_800D7900((s32)arg0);
    arg0->rotation[1] = arg0->unk54;
    arg0->rotation[0] = arg0->unk50;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D7DE8.s")
#else
// NONMATCHING: first select's constant is emitted before the bgez instead of in its delay slot
s32 func_800D7DE8(Actor *arg0)
{
    unkD7DE8 *p;
    s32 a;
    s32 b;

    p = func_80105494(arg0);
    a = (*(s16 *)((u8 *)p + 0x26) < 0) ? 0x800 : 0x100;
    b = ((p->unk24 << 17) < 0) ? 0x1000 : 0x200;
    return a + b;
}
#endif

extern s32 D_8011B920;
s32 _glsplinenode_entrypoint_1(void *, Actor *, void *, void *);

typedef struct {
    u8 pad0[0xC];
    f32 unkC;
    u8 pad10[0x28];
    f32 unk38;
    f32 unk3C;
} SplineNodeState_1EAF950;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D7E38.s")
#else
// NONMATCHING: frame size 104 vs 120, stack slots, registers, .rodata vs D_80125CEC label
s32 func_800D7E38(Actor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    SplineNodeState_1EAF950 *state;
    u8 *tbl;
    u8 *base;
    u8 *p;
    u8 *end;
    s32 count;
    s32 start;
    s32 stop;
    s32 stride;
    s32 ret;
    f32 saved;
    f32 cur;

    tbl = func_8001B798(D_8012BFF6);
    ret = 0;
    state = func_80105494(arg0);
    base = func_8001B798(*(s16 *)(tbl + arg1 * 2));
    count = *(s32 *)base;
    if (count == 0) {
        return 0;
    }
    if (arg2 == -0x270F) {
        start = count - 1;
    }
    else {
        start = arg2;
    }
    stride = arg5 * 0x14;
    p = base + start * 0x14 + 4;
    if (arg3 == -0x270F) {
        stop = count + arg4;
    }
    else {
        stop = arg3;
    }
    end = base + stop * 0x14 + 4;
    if (p != end) {
        do {
            if (((stride >= 0x14) && !(*(u32 *)(p + 0x10) & 1))
                || ((stride < 0) && ((*(u32 *)(p + 0x10) & 1) == 1))) {
                if (D_8011B920 == 1) {
                    saved = state->unkC;
                }
                ret = _glsplinenode_entrypoint_1(&D_8012BE70, arg0, p, base);
                cur = state->unk38;
                if ((cur != 0.0f || state->unk3C != 0.0f)
                    && (!(cur <= state->unkC) || !(state->unkC < state->unk3C))) {
                    state->unk38 = 0.0f;
                    state->unk3C = 0.0f;
                }
            }
            p += stride;
        } while (p != end && ret != 1);
    }
    if (D_8011B920 == 1 && ret == 1) {
        state->unkC = 0.00001f + saved;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D8070.s")
#else
// NONMATCHING: stack slots (locals 4 bytes lower), registers, and the common tail merged (arg1 spilled) instead of duplicated
typedef struct {
    s32 unk0;
    u8 pad4[8];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    u32 unk18;
    u8 pad1C[4];
    f32 unk20;
    u32 unk24;
    u32 unk28;
    f32 unk2C;
} SplineActorState_800D8070;

s32 func_800D75DC(s32, f32);
f32 func_800C7E28(void *);
f32 func_800C8070(void *, f32, f32, s32 *);
s32 _seqdefine_entrypoint_0(s32);
s32 _capod_entrypoint_16(void);
extern u8 D_8012BE6F[];

s32 func_800D8070(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    SplineActorState_800D8070 *p;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    f32 delta;
    void *sp48;
    s32 sp40;
    f32 t;
    s32 v;

    sp54 = 0;
    p = func_80105494((Actor *)arg0);
    delta = p->unk14;
    if ((((s32)p->unk0 << 21) >> 22) == -1) {
        return 0;
    }
    p->unk10 = p->unkC;
    sp5C = func_800D75DC(((s32)p->unk0 << 21) >> 22, p->unkC);
    if (p->unk20 == 0.0f && ((p->unk24 << 19) >> 28) == 0 && ((u32) * (u16 *)((u8 *)p + 0x2A) >> 7) == 0
        && ((p->unk28 << 6) >> 24) == 0 && p->unk2C == 0.0f) {
        sp48 = func_8001B798(((s16 *)func_8001B798(D_8012BFF4))[((s32)p->unk0 << 21) >> 22]);
        p->unkC = func_800C8070(sp48, p->unkC, delta, &sp54);
        func_800C7A68(sp48, p->unkC, arg0 + 4);
    }
    else {
        if (p->unk20 != 0.0f) {
            if ((s32)(p->unk18 << 1) < 0) {
                t = _glintrosyncDll_entrypoint_5();
            }
            else {
                t = time_getDelta();
            }
            p->unk20 = p->unk20 - t;
            if (p->unk20 < 0.0f) {
                p->unk20 = 0.0f;
            }
        }
        if (((u32) * (u16 *)((u8 *)p + 0x2A) >> 7) != 0) {
            if (flag_getValue(_seqdefine_entrypoint_0(((u32) * (u16 *)((u8 *)p + 0x2A) >> 7) - 1))) {
                if ((s32)(p->unk28 << 25) < 0) {
                    *(u8 *)((u8 *)p + 0x2B) &= 0xBF;
                    flag_setValueFalse(_seqdefine_entrypoint_0(((u32) * (u16 *)((u8 *)p + 0x2A) >> 7) - 1));
                }
                *(u16 *)((u8 *)p + 0x2A) &= 0x7F;
            }
        }
        if (((p->unk28 << 6) >> 24) != 0) {
            if (D_8012BE6F[(p->unk28 << 6) >> 24] == 0) {
                *(u16 *)((u8 *)p + 0x28) &= 0xFC03;
            }
        }
        if (p->unk2C > 0.0f) {
            if (_capod_entrypoint_16()) {
                p->unk2C = 0.0f;
            }
        }
    }
    sp58 = func_800D75DC(((s32)p->unk0 << 21) >> 22, p->unkC);
    if ((p->unk0 & 1) == 0) {
        *(u8 *)((u8 *)p + 3) |= 1;
        ((Actor *)arg0)->rotation[1] = ((Actor *)arg0)->unk54;
        ((Actor *)arg0)->rotation[0] = ((Actor *)arg0)->unk50;
    }
    if (sp5C == sp58 && sp54 == 0) {
        func_800D7948((Actor *)arg0, arg1, arg2, arg3);
        return 1;
    }
    sp40 = func_800D7DE8((Actor *)arg0);
    if (delta > 0.0f) {
        if (sp54 == 0) {
            if (func_800D7E38((Actor *)arg0, ((s32)p->unk0 << 21) >> 22, sp5C, sp58, 0, 1) == 2) {
                D_8012BFFC = 1;
            }
        }
        else {
            if (func_800D7E38((Actor *)arg0, ((s32)p->unk0 << 21) >> 22, sp5C, -0x270F, 0, 1) == 0) {
                func_800D7E38((Actor *)arg0, ((s32)p->unk0 << 21) >> 22,
                              func_800D75DC(((s32)p->unk0 << 21) >> 22, func_800C7E28(func_800D7520(((s32)p->unk0 << 21) >> 22))), sp58, 0, 1);
            }
        }
    }
    else if (delta < 0.0f) {
        if (sp54 == 0) {
            func_800D7E38((Actor *)arg0, ((s32)p->unk0 << 21) >> 22, sp5C - 1, sp58 - 1, 0, -1);
        }
        else {
            if (func_800D7E38((Actor *)arg0, ((s32)p->unk0 << 21) >> 22, sp5C - 1, -1, 0, -1) == 0) {
                func_800D7E38((Actor *)arg0, ((s32)p->unk0 << 21) >> 22, -0x270F, sp58 - 1, 0, -1);
            }
        }
    }
    v = func_800D7DE8((Actor *)arg0);
    if (sp40 != v && sp40 == (arg1 & 0x3F00)) {
        arg1 = (arg1 & ~0x3F00) | (v & 0x3F00);
    }
    func_800D7948((Actor *)arg0, arg1, arg2, arg3);
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D8588.s")
#else
// NONMATCHING: loop-back branch emitted beqzl+b instead of bnezl (branch-likely inversion), sw v0 scheduling
s32 func_800D8588(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 total;
    u8 *p;
    s32 ret;

    total = 0;
    p = func_80105494((Actor *)arg0);
    D_8012BE70.unk18C = 0;
    for (;;) {
        total += func_800D8070(arg0, arg1, arg2, arg3);
        if (D_8012BE70.unk18C != 0) {
            D_8012BE70.unk18C = 0;
        } else {
            break;
        }
    }
    if (*p != 0) {
        _glsplinecs_entrypoint_1(&D_8012BE70, arg0);
    }
    if (total != 0) {
        ret = 1;
    }
    else {
        ret = 0;
    }
    return ret;
}
#endif

void func_800D8648(s32 arg0, f32 *arg1)
{
    ml_vec3f_copy(((f32 *)func_800D7520(arg0)) + 5, arg1);
}

void func_800D8674(void)
{
    s32 p;
    s32 i;

    p = D_8012BE70.unk1A4;
    if (p != 0) {
        D_8012BE70.unk1A4 = (s32)defrag((void *)p);
    }
    for (i = 0; i < D_8012BE70.unk188; i++) {
    }
    p = D_8012BE70.unk19C;
    if (p != 0) {
        D_8012BE70.unk19C = (s32)defrag((void *)p);
    }
}

void func_800D86F0(s32 arg0, f32 arg1, f32 *arg2)
{
    s16 *tbl;
    s32 idx;

    idx = arg0;
    tbl = func_8001B798(D_8012BFF4);
    func_800C7A68(func_8001B798(tbl[idx]), arg1, (s32)arg2);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAF950/func_800D8744.s")
#else
// NONMATCHING: same instructions and order; only the float register numbers differ ($f6/$f8/$f10 rotate)
void func_800D8744(void)
{
    f32 delta;

    D_8012BE70.unk194 = D_8012BE70.unk190;
    if (D_8012BE70.unk1A8 != 0) {
        delta = _glintrosyncDll_entrypoint_5();
    }
    else {
        delta = time_getDelta();
    }
    D_8012C000 = D_8012BE70.unk190 + delta * 60.0f;
}
#endif

void func_800D87B0()
{
    _glsplineDll_entrypoint_2(&D_8012BE70);
}

void func_800D87D4(s32 *arg0, s32 arg1)
{
    D_8012BF70[arg1] = *arg0;
}

s32 func_800D87EC(s32 arg0)
{
    return D_8012BF70[arg0];
}

void func_800D8800(void) {
}

void func_800D8808(s32 arg0)
{
    if (arg0 != 0) {
        ((unkByte *)D_8012C014)[arg0 - 1].unk0 &= 0xFF7F;
    }
}
