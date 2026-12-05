#include "common.h"

typedef struct {
    s16 id;
    s16 val;
} GlSplineTable;

typedef struct {
    u8 pad0[4];
    u32 unk4;
    u32 unk8;
    u32 unkC;
} GlSplineUnk;

typedef struct {
    u8 pad0[0x184];
    s16 unk184;
    s16 unk186;
    s32 unk188;
    u8 pad18C[0xC];
    s32 unk198;
    s32 unk19C;
    s32 unk1A0;
    s32 unk1A4;
} GlSplineFindUnk;

extern u8 D_8012762C;
extern GlSplineTable D_80800FC8_glsplineDll[];
s32 _gspropctrl_entrypoint_6(void *);
s16 *func_8001B798(s16);
void func_8001B754(s16);
void *heap_alloc(s32);
void heap_free(void *);
void *asset_load(s32);

s32 func_80800000_glsplineDll(s32 *arg0, s32 *arg1, s32 *arg2, s32 *arg3,
                              s32 *arg4, s32 *arg5, s32 *arg6, GlSplineUnk *arg7) {
    u32 v;

    v = arg7->unk4;
    if (!(v & 1)) {
        if (((v << 25) >> 26) == 0xB) {
            *arg0 = (u32)(arg7->unk8 << 22) >> 31;
            *arg1 = ((u8 *)arg7)[0xA] & 1;
            *arg2 = (u32)(arg7->unkC << 18) >> 22;
            *arg3 = (u32)(arg7->unk8 << 18) >> 31;
            *arg4 = arg7->unkC >> 23;
            *arg5 = (u32)(arg7->unkC << 9) >> 23;
            *arg6 = _gspropctrl_entrypoint_6(arg7);
            return 1;
        }
    }
    return 0;
}

typedef struct {
    s16 next;
    s16 x;
    s16 y;
    s16 z;
    u8 fa : 1;
    u8 fb : 1;
    u8 fc : 1;
    u16 f10 : 10;
    u8 g2 : 1;
    u8 g1 : 1;
    u8 g0 : 1;
    s16 id;
    u8 f6 : 6;
    u16 c9 : 9;
    u16 e9 : 9;
    u8 e5 : 5;
    u8 padF : 2;
} GlSplineNode;

typedef struct {
    f32 key;
    u8 pad4[7];
    u8 unkB;
    u8 pad[8];
} GlSplineEntry;

typedef struct {
    s32 count;
    GlSplineEntry e[1];
} GlSplineEntries;

typedef struct {
    s16 id;
    u8 cnt;
    u8 z3;
    u8 b4;
    u8 pad5[3];
    f32 f8;
    f32 fC;
    s16 h10;
} GlSplineBuf2;

typedef struct {
    s8 f : 1;
    u8 pad[0xB];
} GlSplineSlot;

typedef struct {
    u8 pad0[0x184];
    s16 unk184;
    s16 unk186;
    s32 unk188;
    u8 pad18C[4];
    f32 unk190;
    f32 unk194;
    s32 unk198;
    s32 unk19C;
    s32 unk1A0;
    GlSplineSlot *unk1A4;
    u8 unk1A8;
} GlSplineCtx;

u8 func_800E6A00(void);
s32 _gccubeDll_entrypoint_7(void);
s32 _gccubesearch_entrypoint_18(s32, s32 *, s32 *, s32 *, s32 *, s32 *, GlSplineUnk **);
GlSplineEntry *_gccubesearch_entrypoint_17(s32, s32);
s16 func_8001B668(s32, s32);
void func_800E9EE8(s32);
void *func_800D7570(s32);
void *func_800D7520(s32);
void func_800C84A4(void *, s32);
void func_800D7488(s16, s16);
void func_800D87B0(void);
void rare_memcpy(void *, void *, s32);
extern s32 D_80800FC0_glsplineDll[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/Dll/glsplineDll_entrypoint_0.s")
#else
// NONMATCHING: register allocation (node array pointer spilled instead of in s8), frame size, instruction scheduling, loop-guard form (cnt*3 vs cnt*12+0x14), constant-folded slot offsets
void glsplineDll_entrypoint_0(GlSplineCtx *arg0) {
    GlSplineNode *nodes;
    GlSplineNode *p;
    GlSplineNode *q;
    GlSplineBuf2 *buf2;
    GlSplineEntries *buf3;
    GlSplineEntry *e;
    GlSplineEntry *last;
    GlSplineEntry *first;
    GlSplineEntry *ent;
    GlSplineEntry tmp;
    GlSplineUnk *p110;
    GlSplineUnk *w;
    s32 *buf1;
    u8 *data;
    s32 n;
    s32 i;
    s32 k;
    s32 s;
    s32 cnt0;
    s32 cnt1;
    s32 cnt;
    s32 kk;
    s32 jj;
    s32 swapped;
    s32 off;
    s32 pos[3];
    s32 v128;
    s32 v124;
    s32 v118[3]; /* cube-scan position (x, y, z), filled by _gccubesearch_entrypoint_18 */
    s32 v114;
    s32 b10C;
    s32 b108;
    s32 b104;
    s32 b100;
    s32 bFC;
    s32 bF8;
    s32 bF4;
    s32 *a0p;
    s16 h1;
    s16 h2;
    s16 h3;

    arg0->unk1A8 = func_800E6A00();
    arg0->unk184 = func_8001B668(0, 0);
    arg0->unk186 = func_8001B668(0, 0);
    arg0->unk188 = 0;
    n = _gccubeDll_entrypoint_7() + 1;
    if (n >= 2) {
        nodes = heap_alloc(n * 16);
        for (i = 0; i < n; i++) {
            nodes[i].next = -1;
        }
        _gccubesearch_entrypoint_18(0, pos, &v128, &v124, v118, &v114, &p110);
        do {
            s = _gccubesearch_entrypoint_18(1, pos, &v128, &v124, v118, &v114, &p110);
            if (s >= 0) {
                p = &nodes[s];
                p->id = s;
                p->next = v128;
                p->fc = v124 & 1;
                p->x = pos[0];
                p->y = pos[1];
                p->z = pos[2];
                if (func_80800000_glsplineDll(&b10C, &b108, &b104, &b100, &bFC, &bF8, &bF4, p110)) {
                    p->f6 = 0xB;
                    p->g1 = b10C;
                    p->g0 = b108;
                    p->f10 = b104;
                    p->g2 = b100;
                    p->c9 = bFC;
                    p->e9 = bF8;
                    p->e5 = bF4;
                } else {
                    p->f6 = 0;
                }
            }
        } while (s >= 0);

        for (i = 1; i < n; i++) {
            p = &nodes[i];
            p->fa = 0;
            if (p->next >= n || p->next == -1) {
                p->next = 0;
            }
        }
        for (i = 1; i < n; i++) {
            k = nodes[i].next;
            if (k > 0) {
                nodes[k].fa = 1;
            }
        }
        for (i = 1; i < n; i++) {
            p = &nodes[i];
            if (p->fc == 1) {
                if (p->fa == 0 && p->next > 0) {
                    continue;
                }
                if (p->fa == 1 && p->next > 0) {
                    continue;
                }
                if (p->fa == 1 && p->next == 0) {
                    continue;
                }
                func_800E9EE8(i);
                p->next = -1;
                p->fc = 0;
            }
        }
        for (i = 1; i < n; i++) {
            p = &nodes[i];
            if (p->next > 0 && !p->fa && !p->fc) {
                for (k = 1; k < n; k++) {
                    nodes[k].fb = 0;
                }
                cnt0 = 0;
                cnt1 = 1;
                kk = 5;
                jj = 0;
                q = p;
                while (q->next != 0 && !q->fb) {
                    q->fb = 1;
                    cnt1 += !q->fc;
                    cnt0 += q->fc;
                    q = &nodes[q->next];
                }
                h1 = func_8001B668(0, cnt1 * 4);
                buf1 = (s32 *)func_8001B798(h1);
                h2 = func_8001B668(0, cnt1 * 12 + 0x14);
                buf2 = (GlSplineBuf2 *)func_8001B798(h2);
                buf2->z3 = 0;
                buf2->cnt = cnt1;
                buf2->f8 = 0.0f;
                buf2->fC = 0.0f;
                h3 = func_8001B668(0, cnt0 * 20 + 4);
                buf3 = (GlSplineEntries *)func_8001B798(h3);
                buf3->count = cnt0;
                ent = buf3->e;
                cnt = cnt0;
                k = i;
                while (cnt != 0) {
                    q = &nodes[k];
                    if (q->fc == 1) {
                        e = _gccubesearch_entrypoint_17(k, 0);
                        e->unkB = arg0->unk188;
                        rare_memcpy(ent, e, 0x14);
                        ent++;
                        cnt--;
                    }
                    k = q->next;
                }
                first = buf3->e;
                last = &buf3->e[buf3->count - 1];
                do {
                    swapped = 0;
                    for (e = first; e < last; e++) {
                        if (e[1].key < e->key) {
                            rare_memcpy(&tmp, e, 0x14);
                            rare_memcpy(e, e + 1, 0x14);
                            rare_memcpy(e + 1, &tmp, 0x14);
                            swapped++;
                        }
                    }
                } while (swapped != 0);
                buf2->id = p->id;
                buf2->b4 = arg0->unk1A8;
                buf2->h10 = h1;
                cnt = cnt1;
                k = i;
                while (cnt != 0) {
                    q = &nodes[k];
                    if (!q->fc) {
                        ((f32 *)buf2)[kk] = q->x;
                        ((f32 *)buf2)[kk + 1] = q->y;
                        ((f32 *)buf2)[kk + 2] = q->z;
                        buf1[jj] = q->id;
                        kk += 3;
                        jj++;
                        cnt--;
                    }
                    k = q->next;
                }
                func_800D7488(h2, h3);
            }
        }
        heap_free(nodes);
    }
    arg0->unk198 = 0;
    arg0->unk19C = 0;
    arg0->unk1A0 = 0;
    arg0->unk190 = 0.0f;
    arg0->unk194 = 0.0f;
    func_800D87B0();
    if (arg0->unk19C != 0) {
        data = asset_load(arg0->unk198);
        if (arg0->unk188 > 0) {
            for (i = 0; i < arg0->unk188; i++) {
                w = func_800D7570(i);
                if (w != 0 && (w->unk4 & 1) && (w->unkC & 1)) {
                    off = ((u8 *)w)[0xC];
                    if (off != 0) {
                        a0p = (s32 *)(data + ((s32 *)arg0->unk19C)[off - 1]);
                        if (a0p[1] == D_80800FC0_glsplineDll[0] && a0p[2] == D_80800FC0_glsplineDll[1]) {
                            func_800C84A4(func_800D7520(i), 1);
                        }
                    }
                }
            }
        }
    }
    arg0->unk1A4 = heap_alloc(0x54);
    arg0->unk1A4[0].f = 0;
    arg0->unk1A4[1].f = 0;
    arg0->unk1A4[2].f = 0;
    arg0->unk1A4[3].f = 0;
    arg0->unk1A4[4].f = 0;
    arg0->unk1A4[5].f = 0;
    arg0->unk1A4[6].f = 0;
}
#endif

s32 func_80800C70_glsplineDll(void) {
    s32 i;

    i = 0;
    while (D_8012762C != D_80800FC8_glsplineDll[i].id && D_80800FC8_glsplineDll[i].id != -1) {
        i++;
    }
    return D_80800FC8_glsplineDll[i].val;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/Dll/glsplineDll_entrypoint_1.s")
#else
// NONMATCHING: one spill slot only: the saved p0 sits at sp+0x2C instead of sp+0x28
void glsplineDll_entrypoint_1(GlSplineFindUnk *arg0) {
    s16 *p0;
    s16 *p1;
    s32 i;

    p0 = func_8001B798(arg0->unk184);
    p1 = func_8001B798(arg0->unk186);
    for (i = 0; i < arg0->unk188; i++) {
        func_8001B754(*(s16 *)((u8 *)func_8001B798(p0[i]) + 0x10));
        func_8001B754(p0[i]);
        func_8001B754(p1[i]);
    }
    func_8001B754(arg0->unk184);
    func_8001B754(arg0->unk186);
    arg0->unk184 = 0;
    arg0->unk186 = 0;
    heap_free((void *)arg0->unk1A4);
    arg0->unk188 = 0;
    arg0->unk1A4 = 0;
    arg0->unk198 = 0;
    heap_free((void *)arg0->unk19C);
    arg0->unk19C = 0;
    arg0->unk1A0 = 0;
}
#endif

s32 func_80800C70_glsplineDll(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/Dll/glsplineDll_entrypoint_2.s")
#else
// NONMATCHING: register allocation, frame size (original reuses ra as a temp) and a few temporaries only
void glsplineDll_entrypoint_2(GlSplineFindUnk *arg0) {
    s32 id;
    s32 *p;
    s32 *data;
    s32 state;
    s32 off;
    s32 n;

    id = func_80800C70_glsplineDll();
    if (id != 0) {
        arg0->unk198 = id;
        data = asset_load(id);
        arg0->unk1A0 = 0;
        state = 0;
        p = data;
        do {
            if (state == 2) {
                state = (p[0] == 3) ? 3 : 0;
            }
            if (state == 1) {
                state = (p[0] == 2) ? 2 : 0;
            }
            if (state == 0) {
                state = (p[0] == 0) ? 1 : 0;
            }
            if (p[0] == 0x10005 || p[0] == 0x10006) {
                arg0->unk1A0++;
            }
            p++;
        } while (state != 3);
        arg0->unk19C = (s32)heap_alloc(arg0->unk1A0 * 4);
        p = data;
        state = 4;
        n = 0;
        off = 0;
        do {
            if (state == 2) {
                if (p[0] == 3) {
                    state = 3;
                } else {
                    state = (p[0] == 0x10005 || p[0] == 0x10006) ? 4 : 0;
                }
            }
            if (state == 1) {
                state = (p[0] == 2) ? 2 : 0;
            }
            if (state == 0) {
                state = (p[0] == 0) ? 1 : 0;
            }
            if (state == 4) {
                state = 0;
                ((s32 *)arg0->unk19C)[n] = off;
                n++;
            }
            p++;
            off += 4;
        } while (state != 3);
        while (*p != 4) {
            ((u8 *)arg0)[(*p >> 16) & 0x7F] = *p;
            ((u8 *)arg0)[0x80 + ((*p >> 16) & 0x7F)] = *p;
            p++;
        }
    }
}
#endif
