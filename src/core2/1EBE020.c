#include "core2/1EBE020.h"

extern s32 D_8012D560[];
extern void* D_8012D570;
extern u8 D_801275E0;

typedef struct {
    void *unk0;
    u8 pad4[0x24];
    void *unk28;
    u8 pad2C[8];
    void *unk34;
    u8 pad38[2];
    s16 unk3A;
} Struct8012D560;

extern Struct8012D560 *D_8012D564;
extern Struct8012D560 *D_8012D568;
extern Struct8012D560 *D_8012D56C;

s32 func_800E4730(arg0)
    s32 arg0;
{
    if (D_8012D560[0] && ((Struct8012D560 *)D_8012D560[0])->unk3A == arg0) {
        return 0;
    }
    if (D_8012D564 && D_8012D564->unk3A == arg0) {
        return 1;
    }
    if (D_8012D568 && D_8012D568->unk3A == arg0) {
        return 2;
    }
    if (D_8012D56C && D_8012D56C->unk3A == arg0) {
        return 3;
    }
    return -1;
}

s32 func_800E47CC(void)
{
    if (D_8012D560[0] == 0) {
        return 0;
    }
    if (((Struct8012D560 *)D_8012D560[0])->unk3A == -1) {
        return 0;
    }
    if (D_8012D564 == NULL) {
        return 1;
    }
    if (D_8012D564->unk3A == -1) {
        return 1;
    }
    if (D_8012D568 == NULL) {
        return 2;
    }
    if (D_8012D568->unk3A == -1) {
        return 2;
    }
    if (D_8012D56C == NULL) {
        return 3;
    }
    if (D_8012D56C->unk3A == -1) {
        return 3;
    }
    return -1;
}

typedef struct {
    u8 *unk0;
    s32 unk4;
    u8 *unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    void *unk18;
    void *unk1C;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2C;
    u32 unk30;
    u8 pad34[5];
    u8 unk39;
    u8 pad3A[2];
    s16 unk3C;
} Struct800E4D28;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBE020/func_800E488C.s")
#else
// NONMATCHING: frame 0x28 vs 0x38; dead local (sw zero,0x24(sp) / reload / spill in case 2) not reproducible; scheduling of lw/sw around unk4; jump-table label
typedef struct {
    u32 *unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 pad18[0x10];
    void *unk28;
    s32 unk2C;
    u8 *unk30;
    void *unk34;
    u8 unk38;
    u8 unk39;
    s16 unk3A;
    s16 unk3C;
} Struct800E488C;

u32 func_800E4D28(Struct800E4D28 *);
s32 func_800E5EC0(Struct800E4D28 *);
s32 func_800E6728(Struct800E4D28 *);
s32 func_800E659C(Struct800E4D28 *);
s32 func_800E4E54(Struct800E4D28 *);
s32 func_800D5A6C(s32);
void func_8001311C(void *, u32);

s32 func_800E488C(s32 arg0)
{
    s32 idx;
    Struct800E488C *p;

    idx = func_800E4730(arg0);
    if (idx == -1) {
        idx = func_800E47CC();
        if (idx < 0) {
            return 0;
        }
        D_8012D560[idx] = (s32)heap_alloc(0x40);
        ((Struct800E488C *)D_8012D560[idx])->unk38 = 1;
        ((Struct800E488C *)D_8012D560[idx])->unk3A = arg0;
        ((Struct800E488C *)D_8012D560[idx])->unk3C = 0x9C4;
    }
    p = (Struct800E488C *)D_8012D560[idx];
    if (p->unk38 == 0) {
        return 1;
    }
    switch (p->unk38) {
    case 1:
        p->unk34 = NULL;
        p->unkC = 0;
        p->unk10 = 0;
        p->unk14 = 0;
        p->unk28 = heap_alloc(0x2800);
        p->unk30 = (u8 *)func_800D5A6C(p->unk3A);
        p->unk0 = heap_alloc(0x1800);
        func_8001311C(p->unk0, (u32)p->unk30);
        p->unk30 += 0x1800;
        p->unk4 = 2;
        p->unk34 = heap_alloc((*p->unk0 >> 16) << 4);
        if (p->unk34 == NULL) {
            func_800E4B1C(idx);
            return 0;
        }
        p->unk38 = 2;
        p->unk8 = (s32)p->unk34;
        return 0;
    case 2:
        p->unk2C = 0;
        switch (func_800E4D28((Struct800E4D28 *)p)) {
        case 2:
            func_800E5EC0((Struct800E4D28 *)p);
            p->unk38 = 3;
            return 0;
        case 0:
            func_800E6728((Struct800E4D28 *)p);
            p->unk38 = 4;
            return 0;
        case 1:
            func_800E659C((Struct800E4D28 *)p);
            p->unk38 = 4;
            break;
        }
        return 0;
    case 3:
        if (func_800E4E54((Struct800E4D28 *)p) == 0) {
            p->unk38 = 4;
        }
        return 0;
    case 4:
        if (p->unk39 != 0) {
            if (p->unk28 != NULL) {
                heap_free(p->unk28);
                p->unk28 = NULL;
            }
            if (p->unk0 != NULL) {
                heap_free(p->unk0);
                p->unk0 = NULL;
            }
            p->unk38 = 0;
            osWritebackDCache(p->unk34, p->unk14);
            return 1;
        }
        p->unk38 = 2;
        return 0;
    case 0:
        return 1;
    default:
        return 0;
    }
}
#endif

s32 func_800E4AF0(void)
{
    if (func_800E4730() < 0)
    {
        return 0;
    }
    return 1;
}

void func_800E4B1C(s32 arg0)
{
#define P (((Struct8012D560 **)D_8012D560)[arg0])
    if (P) {
        if (P->unk34) {
            heap_free(P->unk34);
        }
        if (P->unk0) {
            heap_free(P->unk0);
        }
        if (P->unk28) {
            heap_free(P->unk28);
        }
        heap_free(P);
        P = NULL;
    }
#undef P
}

s32 func_800E4BB8(void)
{
    s32 temp_v0;

    temp_v0 = func_800E4730();
    if (temp_v0 < 0)
    {
        return 0;
    }
    func_800E4B1C(temp_v0);
    return 1;
}

s32 func_800E488C(s32);

s32 func_800E4BF4(s32 arg0)
{
    s32 idx;
    s32 ret;

    idx = func_800E4730();
    if (idx == -1) {
        return 0;
    }
    while (!func_800E488C(arg0)) {
    }
    ret = *(s32 *)(D_8012D560[idx] + 0x34);
    heap_free((void *)D_8012D560[idx]);
    D_8012D560[idx] = 0;
    return ret;
}

void func_800E4C7C(void)
{
    s32 index;
    s32 var_s0;

    var_s0 = &D_8012D560;
    for (index = 0; index < 4; index++)
    {
        var_s0 = D_8012D560[index];
        if (var_s0 != NULL)
        {
            D_8012D560[index] = defrag(var_s0);
        }
    }
    D_8012D570 = defrag(D_8012D570);
}

void func_800E4CE8(void)
{
    s32 var_s0;
    for (var_s0 = 0; var_s0 < 4; var_s0++)
    {
        func_800E4B1C(var_s0);
    }
}

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    union {
        u32 sub;
        u16 val;
    } unk4;
} HuffEntry;

extern u16 D_801232C0[];

void func_8001311C(void *arg0, u32 arg1);

u32 func_800E4D28(Struct800E4D28 *arg0)
{
    u32 b;
    u32 k;
    u32 ret;

    b = arg0->unkC;
    k = arg0->unk10;
    while (k < 1) {
        if (arg0->unk4 >= 0x1800) {
            arg0->unk4 = 0;
            func_8001311C(arg0->unk0, arg0->unk30);
            arg0->unk30 += 0x1800;
        }
        b |= arg0->unk0[arg0->unk4++] << k;
        k += 8;
    }
    arg0->unk39 = b & 1;
    b >>= 1;
    k -= 1;
    while (k < 2) {
        if (arg0->unk4 >= 0x1800) {
            arg0->unk4 = 0;
            func_8001311C(arg0->unk0, arg0->unk30);
            arg0->unk30 += 0x1800;
        }
        b |= arg0->unk0[arg0->unk4++] << k;
        k += 8;
    }
    ret = b & 3;
    b >>= 2;
    k -= 2;
    arg0->unkC = b;
    arg0->unk10 = k;
    return ret;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBE020/func_800E4E54.s")
#else
// NONMATCHING: byte-copy loop keeps outpos/dist as indices where the original also
// keeps running pointers (extra addiu/offsets); frame 0x68 vs 0x80, register numbers
#define NEEDBITS_4E54(n)                        \
    while (bits < (u32)(n)) {                   \
        if (arg0->unk4 >= 0x1800) {             \
            arg0->unk4 = 0;                     \
            func_8001311C(arg0->unk0, arg0->unk30); \
            arg0->unk30 += 0x1800;              \
        }                                       \
        hold |= arg0->unk0[arg0->unk4++] << bits; \
        bits += 8;                              \
    }

s32 func_800E4E54(Struct800E4D28 *arg0)
{
    u8 *out;
    u8 *lencode;
    u8 *distcode;
    u32 hold;
    u32 bits;
    u32 outpos;
    u32 lenmask;
    u32 distmask;
    u32 sym;
    u32 n;
    u32 len;
    u32 dist;
    u32 op;
    u32 end;
    u32 count;
    u8 *entry;

    out = arg0->unk8;
    lencode = arg0->unk18;
    distcode = arg0->unk1C;
    hold = arg0->unkC;
    bits = arg0->unk10;
    outpos = arg0->unk14;
    lenmask = D_801232C0[arg0->unk20];
    distmask = D_801232C0[arg0->unk24];
    count = 0;
    do {
        NEEDBITS_4E54(arg0->unk20);
        entry = lencode + (hold & lenmask) * 8;
        sym = entry[0];
        while (sym >= 0x11) {
            n = entry[1];
            sym -= 0x10;
            bits -= n;
            hold >>= n;
            NEEDBITS_4E54(sym);
            entry = (u8 *)*(u32 *)(entry + 4) + (D_801232C0[sym] & hold) * 8;
            sym = entry[0];
        }
        n = entry[1];
        hold >>= n;
        bits -= n;
        if (sym == 0x10) {
            out[outpos++] = *(u16 *)(entry + 4);
            continue;
        }
        if (sym == 0x0F) {
            break;
        }
        NEEDBITS_4E54(sym);
        len = (D_801232C0[sym] & hold) + *(u16 *)(entry + 4);
        hold >>= sym;
        bits -= sym;
        NEEDBITS_4E54(arg0->unk24);
        entry = distcode + (hold & distmask) * 8;
        sym = entry[0];
        while (sym >= 0x11) {
            n = entry[1];
            sym -= 0x10;
            bits -= n;
            hold >>= n;
            NEEDBITS_4E54(sym);
            entry = (u8 *)*(u32 *)(entry + 4) + (D_801232C0[sym] & hold) * 8;
            sym = entry[0];
        }
        n = entry[1];
        bits -= n;
        hold >>= n;
        NEEDBITS_4E54(sym);
        dist = outpos - (*(u16 *)(entry + 4) + (D_801232C0[sym] & hold));
        hold >>= sym;
        bits -= sym;
        op = len & 3;
        if (op != 0) {
            end = len - op;
            do {
                out[outpos++] = out[dist++];
            } while (--len != end);
            if (len == 0) {
                goto copied;
            }
        }
        do {
            out[outpos++] = out[dist++];
            out[outpos++] = out[dist++];
            out[outpos++] = out[dist++];
            out[outpos++] = out[dist++];
            len -= 4;
        } while (len != 0);
    copied:
        count++;
        if (count > arg0->unk3C) {
            arg0->unk14 = outpos;
            arg0->unkC = hold;
            arg0->unk10 = bits;
            return 1;
        }
    } while (1);
    arg0->unk14 = outpos;
    arg0->unkC = hold;
    arg0->unk10 = bits;
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBE020/func_800E5390.s")
#else
// NONMATCHING: byte-copy loop keeps outpos/dist as indices where the original also
// keeps running pointers; frame 0x68 vs 0x78, register numbers
#define NEEDBITS_5390(n)                        \
    while (bits < (u32)(n)) {                   \
        if (arg0->unk4 >= 0x1800) {             \
            arg0->unk4 = 0;                     \
            func_8001311C(arg0->unk0, arg0->unk30); \
            arg0->unk30 += 0x1800;              \
        }                                       \
        hold |= arg0->unk0[arg0->unk4++] << bits; \
        bits += 8;                              \
    }

s32 func_800E5390(Struct800E4D28 *arg0)
{
    u8 *out;
    u8 *lencode;
    u8 *distcode;
    u32 hold;
    u32 bits;
    u32 outpos;
    u32 lenmask;
    u32 distmask;
    u32 sym;
    u32 n;
    u32 len;
    u32 dist;
    u32 op;
    u32 end;
    u8 *entry;

    out = arg0->unk8;
    lencode = arg0->unk18;
    distcode = arg0->unk1C;
    hold = arg0->unkC;
    bits = arg0->unk10;
    outpos = arg0->unk14;
    lenmask = D_801232C0[arg0->unk20];
    distmask = D_801232C0[arg0->unk24];
    for (;;) {
        NEEDBITS_5390(arg0->unk20);
        entry = lencode + (hold & lenmask) * 8;
        sym = entry[0];
        while (sym >= 0x11) {
            n = entry[1];
            sym -= 0x10;
            bits -= n;
            hold >>= n;
            NEEDBITS_5390(sym);
            entry = (u8 *)*(u32 *)(entry + 4) + (D_801232C0[sym] & hold) * 8;
            sym = entry[0];
        }
        n = entry[1];
        hold >>= n;
        bits -= n;
        if (sym == 0x10) {
            out[outpos++] = *(u16 *)(entry + 4);
            continue;
        }
        if (sym == 0x0F) {
            break;
        }
        NEEDBITS_5390(sym);
        len = (D_801232C0[sym] & hold) + *(u16 *)(entry + 4);
        hold >>= sym;
        bits -= sym;
        NEEDBITS_5390(arg0->unk24);
        entry = distcode + (hold & distmask) * 8;
        sym = entry[0];
        while (sym >= 0x11) {
            n = entry[1];
            sym -= 0x10;
            bits -= n;
            hold >>= n;
            NEEDBITS_5390(sym);
            entry = (u8 *)*(u32 *)(entry + 4) + (D_801232C0[sym] & hold) * 8;
            sym = entry[0];
        }
        n = entry[1];
        bits -= n;
        hold >>= n;
        NEEDBITS_5390(sym);
        dist = outpos - (*(u16 *)(entry + 4) + (D_801232C0[sym] & hold));
        hold >>= sym;
        bits -= sym;
        op = len & 3;
        if (op != 0) {
            end = len - op;
            do {
                out[outpos++] = out[dist++];
            } while (--len != end);
            if (len == 0) {
                goto copied;
            }
        }
        do {
            out[outpos++] = out[dist++];
            out[outpos++] = out[dist++];
            out[outpos++] = out[dist++];
            out[outpos++] = out[dist++];
            len -= 4;
        } while (len != 0);
    copied:;
    }
    arg0->unk14 = outpos;
    arg0->unkC = hold;
    arg0->unk10 = bits;
    return 0;
}
#endif

typedef struct HuftNode {
    u8 e;
    u8 b;
    union {
        u16 n;
        struct HuftNode *t;
    } v;
} HuftNode;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBE020/func_800E589C.s")
#else
// NONMATCHING: registers (n in s4/k in s3 swapped), stack slots of c/x/u/v/r (same 0x5F8 frame), one beqz vs beqzl in the return tail
s32 func_800E589C(u32 *b, u32 n, u32 s, u16 *d, u8 *e, HuftNode **t, s32 *m, Struct800E4D28 *ss)
{
    u32 c[17];
    HuftNode r;
    HuftNode *u[16];
    u32 v[288];
    u32 x[17];
    u32 a;
    u32 f;
    s32 g;
    s32 h;
    u32 i;
    u32 j;
    s32 k;
    s32 l;
    u32 *p;
    HuftNode *q;
    s32 w;
    u32 *xp;
    s32 y;
    u32 z;

    bzero(c, sizeof(c));
    p = b;
    i = n;
    do {
        c[*p]++;
        p++;
    } while (--i);
    if (c[0] == n) {
        *t = NULL;
        *m = 0;
        return 0;
    }
    l = *m;
    for (j = 1; j <= 16; j++) {
        if (c[j]) {
            break;
        }
    }
    k = j;
    if ((u32)l < j) {
        l = j;
    }
    for (i = 16; i; i--) {
        if (c[i]) {
            break;
        }
    }
    g = i;
    if ((u32)l > i) {
        l = i;
    }
    *m = l;
    for (y = 1 << j; j < i; j++, y <<= 1) {
        y -= c[j];
    }
    y -= c[i];
    c[i] += y;
    x[1] = j = 0;
    p = c + 1;
    xp = x + 2;
    while (--i) {
        *xp++ = (j += *p++);
    }
    p = b;
    i = 0;
    do {
        if ((j = *p++) != 0) {
            v[x[j]++] = i;
        }
    } while (++i < n);
    x[0] = i = 0;
    p = v;
    h = -1;
    w = -l;
    u[0] = NULL;
    q = NULL;
    z = 0;
    for (; k <= g; k++) {
        a = c[k];
        while (a--) {
            while (k > w + l) {
                h++;
                w += l;
                z = g - w;
                z = z > (u32)l ? l : z;
                if ((f = 1 << (j = k - w)) > a + 1) {
                    f -= a + 1;
                    xp = c + k;
                    while (++j < z) {
                        if ((f <<= 1) <= *++xp) {
                            break;
                        }
                        f -= *xp;
                    }
                }
                z = 1 << j;
                q = (HuftNode *)ss->unk28 + ss->unk2C;
                ss->unk2C += z + 1;
                *t = q + 1;
                *(t = &q->v.t) = NULL;
                u[h] = ++q;
                if (h) {
                    x[h] = i;
                    r.b = l;
                    r.e = 16 + j;
                    r.v.t = q;
                    j = i >> (w - l);
                    u[h - 1][j] = r;
                }
            }
            r.b = k - w;
            if (p >= v + n) {
                r.e = 99;
            } else if (*p < s) {
                r.e = (*p < 256 ? 16 : 15);
                r.v.n = *p++;
            } else {
                r.e = e[*p - s];
                r.v.n = d[*p++ - s];
            }
            f = 1 << (k - w);
            for (j = i >> w; j < z; j += f) {
                q[j] = r;
            }
            for (j = 1 << (k - 1); i & j; j >>= 1) {
                i ^= j;
            }
            i ^= j;
            while ((i & ((1 << w) - 1)) != x[h]) {
                h--;
                w -= l;
            }
        }
    }
    return y != 0 && g != 1;
}
#endif

extern u8 D_801231F0[];
extern u16 D_80123204[];
extern u8 D_80123244[];
extern u16 D_80123264[];
extern u8 D_801232A0[];
s32 func_800E589C(u32 *, u32, u32, u16 *, u8 *, HuftNode **, s32 *, Struct800E4D28 *);

#define NEEDBITS_5EC0(n)                            \
    while (k < (u32)(n)) {                          \
        if (arg0->unk4 >= 0x1800) {                 \
            arg0->unk4 = 0;                         \
            func_8001311C(arg0->unk0, arg0->unk30); \
            arg0->unk30 += 0x1800;                  \
        }                                           \
        b |= arg0->unk0[arg0->unk4++] << k;         \
        k += 8;                                     \
    }

s32 func_800E5EC0(Struct800E4D28 *arg0)
{
    s32 i;
    u32 j;
    u32 l;
    u32 m;
    u32 n;
    HuftNode *tl;
    HuftNode *td;
    s32 bl;
    s32 bd;
    u32 nb;
    u32 nl;
    u32 nd;
    u32 ll[316];
    register u32 b;
    register u32 k;

    bl = arg0->unk20;
    bd = arg0->unk24;
    tl = arg0->unk18;
    td = arg0->unk1C;
    k = arg0->unk10;
    b = arg0->unkC;
    NEEDBITS_5EC0(5)
    nl = 257 + (b & 0x1F);
    b >>= 5;
    k -= 5;
    NEEDBITS_5EC0(5)
    nd = 1 + (b & 0x1F);
    b >>= 5;
    k -= 5;
    NEEDBITS_5EC0(4)
    nb = 4 + (b & 0xF);
    b >>= 4;
    k -= 4;
    for (j = 0; j < nb; j++) {
        NEEDBITS_5EC0(3)
        ll[D_801231F0[j]] = b & 7;
        b >>= 3;
        k -= 3;
    }
    for (; j < 19; j++) {
        ll[D_801231F0[j]] = 0;
    }
    bl = 7;
    func_800E589C(ll, 19, 19, NULL, NULL, &tl, &bl, arg0);
    n = nl + nd;
    m = D_801232C0[bl];
    i = l = 0;
    while ((u32)i < n) {
        NEEDBITS_5EC0((u32)bl)
        td = tl + (b & m);
        j = td->b;
        b >>= j;
        k -= j;
        j = td->v.n;
        if (j < 16) {
            ll[i++] = l = j;
        } else if (j == 16) {
            NEEDBITS_5EC0(2)
            j = 3 + (b & 3);
            b >>= 2;
            k -= 2;
            while (j--) {
                ll[i++] = l;
            }
        } else if (j == 17) {
            NEEDBITS_5EC0(3)
            j = 3 + (b & 7);
            b >>= 3;
            k -= 3;
            while (j--) {
                ll[i++] = 0;
            }
            l = 0;
        } else {
            NEEDBITS_5EC0(7)
            j = 11 + (b & 0x7F);
            b >>= 7;
            k -= 7;
            while (j--) {
                ll[i++] = 0;
            }
            l = 0;
        }
    }
    arg0->unkC = b;
    arg0->unk10 = k;
    bl = 9;
    func_800E589C(ll, nl, 257, D_80123204, D_80123244, &tl, &bl, arg0);
    bd = 6;
    func_800E589C(ll + nl, nd, 0, D_80123264, D_801232A0, &td, &bd, arg0);
    arg0->unk20 = bl;
    arg0->unk24 = bd;
    arg0->unk18 = tl;
    arg0->unk1C = td;
    return 0;
}

extern u16 D_80123204[];
extern u8 D_80123244[];
extern u16 D_80123264[];
extern u8 D_801232A0[];

s32 func_800E589C(u32 *, u32, u32, u16 *, u8 *, HuftNode **, s32 *, Struct800E4D28 *);
s32 func_800E5390(Struct800E4D28 *);

s32 func_800E659C(Struct800E4D28 *arg0)
{
    s32 i;
    HuftNode *tl;
    HuftNode *td;
    s32 bl;
    s32 bd;
    u32 l[288];

    for (i = 0; i < 144; i++) {
        l[i] = 8;
    }
    for (; i < 256; i++) {
        l[i] = 9;
    }
    for (; i < 280; i++) {
        l[i] = 7;
    }
    for (; i < 288; i++) {
        l[i] = 8;
    }
    bl = 7;
    func_800E589C(l, 288, 257, D_80123204, D_80123244, &tl, &bl, arg0);
    for (i = 0; i < 30; i++) {
        l[i] = 5;
    }
    bd = 5;
    func_800E589C(l, 30, 0, D_80123264, D_801232A0, &td, &bd, arg0);
    ((s32 *)arg0)[8] = bl;
    ((s32 *)arg0)[9] = bd;
    ((void **)arg0)[6] = tl;
    ((void **)arg0)[7] = td;
    func_800E5390(arg0);
    return 0;
}

#define NEEDBITS_800E6728(n)     while (k < (n)) {         if (arg0->unk4 >= 0x1800) {             arg0->unk4 = 0;             func_8001311C(arg0->unk0, arg0->unk30);             arg0->unk30 += 0x1800;         }         b |= arg0->unk0[arg0->unk4++] << k;         k += 8;     }

s32 func_800E6728(Struct800E4D28 *arg0)
{
    u32 b;
    u32 k;
    u32 w;
    u32 n;
    u8 *slide;

    slide = arg0->unk8;
    k = arg0->unk10;
    b = arg0->unkC;
    w = arg0->unk14;
    n = k & 7;
    b >>= n;
    k -= n;
    NEEDBITS_800E6728(16);
    n = b & 0xFFFF;
    b >>= 16;
    k -= 16;
    NEEDBITS_800E6728(16);
    b >>= 16;
    k -= 16;
    while (n--) {
        NEEDBITS_800E6728(8);
        slide[w++] = b;
        b >>= 8;
        k -= 8;
    }
    arg0->unk14 = w;
    arg0->unkC = b;
    arg0->unk10 = k;
    return 0;
}

void func_800E692C(void) {
    D_8012D570 = heap_alloc(0x40);
}
s32 func_800D5A6C(s32);
void rom_read_word(u32, void *);
void func_800D5FDC(s32);
s32 func_800D5950(s32);
void func_80117248(s32, s32, void *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBE020/func_800E6950.s")
#else
// NONMATCHING: size spilled to the stack where the original keeps it in s1
void *func_800E6950(s32 arg0, s32 arg1, void *arg2)
{
    void *dest;
    s32 addr;
    register s32 size;
    u32 word;

    addr = func_800D5A6C(arg0);
    rom_read_word(addr, &word);
    size = word = (word >> 16) << 4;
    func_800D5FDC(size);
    if (arg2 == NULL) {
        dest = heap_alloc_sided(size, arg1);
        if (dest == NULL) {
            return NULL;
        }
    } else {
        dest = arg2;
    }
    func_80117248(addr, func_800D5950(arg0), dest);
    osWritebackDCache(dest, size);
    return dest;
}
#endif

s32 func_800E6A00(void) {
    return D_801275E0;
}