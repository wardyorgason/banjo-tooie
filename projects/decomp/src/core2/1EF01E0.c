#include "core2/1EF01E0.h"

extern s32 D_8000E800;
extern s32 D_80011000;
extern s32* D_80124A80;
extern s32* D_80124A8C;

void func_801168F0(void)
{
    D_80124A8C = &D_80011000;
    D_80124A80 = &D_8000E800;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EF01E0/func_80116914.s")
#else
// NONMATCHING: register allocation (g and n spilled to stack in the original, kept in saved regs here)
typedef struct Huft80116914 {
    u8 e;
    u8 b;
    union {
        u16 n;
        struct Huft80116914 *t;
    } v;
} Huft80116914;

extern s32 D_80137388;

/* inflate huft_build: builds a Huffman decoding table (void here, no error returns) */
void func_80116914(u32 *b, u32 n, u32 s, u16 *d, u8 *e, Huft80116914 **t, s32 *m)
{
    u32 a;
    u32 c[17];
    u32 f;
    s32 g;
    s32 h;
    u32 i;
    u32 j;
    s32 k;
    s32 l;
    u32 *p;
    Huft80116914 *q;
    Huft80116914 r;
    Huft80116914 *u[16];
    u32 v[288];
    s32 w;
    u32 x[17];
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
        return;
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
        j += *p++;
        *xp++ = j;
    }
    p = b;
    i = 0;
    do {
        j = *p++;
        if (j != 0) {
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
                z = (z > (u32)l) ? (u32)l : z;
                j = k - w;
                f = 1 << j;
                if (f > a + 1) {
                    f -= a + 1;
                    xp = c + k;
                    while (++j < z) {
                        f <<= 1;
                        if (f <= *++xp) {
                            break;
                        }
                        f -= *xp;
                    }
                }
                z = 1 << j;
                q = (Huft80116914 *)((u8 *)D_80124A80 + D_80137388 * 8);
                D_80137388 += z + 1;
                *t = q + 1;
                t = &q->v.t;
                *t = NULL;
                q++;
                u[h] = q;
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
                r.e = (*p < 256) ? 16 : 15;
                r.v.n = *p;
                p++;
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
}
#endif
