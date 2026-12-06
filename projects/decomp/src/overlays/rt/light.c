#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u16 unkC;
    u16 unkE;
} RtLightInfo;

typedef struct {
    u16 unk0;
    u16 unk2;
} RtLightEntry;

typedef struct {
    RtLightInfo *unk0;
    u32 unk4;
    f32 unk8;
    u16 unk10;
    s16 unk12;
    s32 unk14;
    RtLightEntry unk18[];
} RtLightData;

#define RT_LIGHT_MAX 0xF

typedef struct {
    u8 unk0[RT_LIGHT_MAX];
    s8 flag;
    s16 lo[3];
    s16 hi[3];
    u16 unk1C;
    u16 unk1E;
} RtLightRec;

typedef struct {
    u16 unk0;
    u16 unk2;
} RtLightRec2;

typedef struct {
    u8 unk0[6];
    s16 unk6;
    u8 unk8[4];
} RtLightRec1;

typedef struct {
    void *unk0;
    s16 unk4;
    u16 unk6;
    f32 unk8;
} RtLightHdr;

typedef struct {
    u8 pad0[0x10];
    u16 unk10;
    s16 unk12;
    s32 unk14;
    u8 unk18[];
} RtLightSrc;

void func_80800000_rtlight(RtLightInfo *arg0, s32 arg1, s32 *arg2);
void *rtlight_entrypoint_1(RtLightSrc *arg0, s32 arg1, s32 arg2);
void func_8080036C_rtlight(RtLightData *arg0, f32 *arg1, f32 arg2, u8 **arg3, s32 *arg4);
void func_80800544_rtlight(s32 arg0, s32 *arg1);
void func_808005AC_rtlight(s32 arg0, s32 *arg1);

extern void *heap_alloc(s32 size);
extern u8 *func_800B2190(s32 arg0);
extern void func_800C8800(s32 arg0, f32 *arg1);
extern void func_800C8898(s32 arg0, f32 *arg1);
extern u8 *D_801357A8;

void func_80800000_rtlight(RtLightInfo *arg0, s32 arg1, s32 *arg2) {
    arg2[2] = arg1 / arg0->unkE;
    arg2[1] = (arg1 % arg0->unkE) / arg0->unkC;
    arg2[0] = (arg1 % arg0->unkE) % arg0->unkC;
    arg2[0] += arg0->unk0;
    arg2[1] += arg0->unk2;
    arg2[2] += arg0->unk4;
}

void rtlight_entrypoint_0(void* arg0) 
{
    heap_free(arg0);
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/rt/light/rtlight_entrypoint_1.s")
#else
// NONMATCHING: register choice, stack slots/frame size (8 too big) and scheduling only
void *rtlight_entrypoint_1(RtLightSrc *arg0, s32 arg1, s32 arg2) {
    RtLightHdr *hdr;
    RtLightRec *start;
    RtLightRec *rec;
    RtLightRec *end;
    RtLightRec1 *rec1;
    RtLightRec1 *rec1End;
    RtLightRec2 *src;
    s16 *src2;
    u8 *tbl;
    s32 coords[3];
    s32 i;
    s32 j;

    hdr = heap_alloc(arg0->unk10 * 0x20 + arg0->unk14 * 0xC + 0xC);
    hdr->unk0 = arg0;
    hdr->unk6 = arg0->unk10;
    hdr->unk4 = arg0->unk12;
    hdr->unk8 = 1.0f / arg0->unk12;
    start = (RtLightRec *)(hdr + 1);
    end = (RtLightRec *)((u8 *)hdr + 0xC + arg0->unk10 * 0x20);
    src = (RtLightRec2 *)(arg0->unk18);
    for (rec = start; rec < end; rec++, src++) {
        if (src->unk2 == 0) {
            rec->flag = -1;
        } else {
            for (i = 0; i < RT_LIGHT_MAX; i++) {
                rec->unk0[i] = 0;
            }
            func_80800000_rtlight(hdr->unk0, ((u8 *)rec - (u8 *)start) >> 5, coords);
            for (i = 0; i < 3; i++) {
                rec->lo[i] = coords[i] * arg0->unk12 - 0x14;
                rec->hi[i] = (coords[i] + 1) * arg0->unk12 + 0x14;
            }
            rec->unk1C = src->unk0;
            rec->flag = 0;
            rec->unk1E = src->unk2;
        }
    }
    rec1 = (RtLightRec1 *)rec;
    rec1End = (RtLightRec1 *)((u8 *)rec + arg0->unk14 * 0xC);
    src2 = (s16 *)src;
    tbl = func_800B2190(arg1);
    for (; rec1 < rec1End; rec1++, src2++) {
        rec1->unk6 = *src2;
        for (j = 0; j < 3; j++) {
            rec1->unk8[j] = tbl[*src2 * 0x10 + 0xC + j];
        }
    }
    return hdr;
}
#endif

typedef struct {
    u8 *items[150];
    u8 **cur;
} RtLightPool;

typedef struct {
    u8 pad0[0x20];
    RtLightPool pool;
} RtLightPoolBase;

extern RtLightPoolBase D_80135530;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/rt/light/func_8080036C_rtlight.s")
#else
// NONMATCHING: frame 104 vs 96, pool addressed by symbol (lui/lw) not a held base register (original names D_80135532+0x1E), scheduling of the clamp loop
void func_8080036C_rtlight(RtLightData *arg0, f32 *arg1, f32 arg2, u8 **arg3, s32 *arg4) {
    RtLightInfo *info;
    RtLightPool *pool;
    u8 **end;
    s32 A[3];
    s32 B[3];
    s32 i;
    s32 o;
    s32 m;
    s32 n;
    f32 f;
    f32 lo;
    f32 hi;
    s32 loI;
    s32 hiI;
    s32 v;
    s32 w;
    u8 *cell;

    info = arg0->unk0;
    for (i = 0; i < 3; i++) {
        f = arg1[i];
        lo = f - arg2;
        hi = f + arg2;
        v = (s32)(arg0->unk8 * lo);
        w = (s32)(arg0->unk8 * hi);
        if (lo < 0.0f) {
            v--;
        }
        if (hi < 0.0f) {
            w--;
        }
        loI = ((s16 *)info)[i];
        hiI = ((s16 *)info)[i + 3];
        if (v < loI) v = loI;
        if (hiI < v) v = hiI;
        A[i] = v - loI;
        if (w < loI) w = loI;
        if (hiI < w) w = hiI;
        B[i] = w - loI;
    }
    pool = &D_80135530.pool;
    end = (u8 **)&D_80135530.pool.cur;
    pool->cur = pool->items;
    for (o = A[2]; o <= B[2]; o++) {
        for (m = A[1]; m <= B[1]; m++) {
            for (n = A[0]; n <= B[0]; n++) {
                cell = (u8 *)arg0 + ((info->unkE * o) << 5) + (n << 5) + ((m * info->unkC) << 5);
                if (((s8 *)cell)[0x1B] >= 0) {
                    if (pool->cur < end) {
                        *pool->cur = cell + 0xC;
                        pool->cur++;
                    }
                }
            }
        }
    }
    *arg3 = (u8 *)pool;
    *arg4 = (s32)pool->cur;
}
#endif

void func_80800544_rtlight(s32 arg0, s32 *arg1) {
    f32 sp1C[3];

    func_800C8800(arg0, sp1C);
    arg1[0] = sp1C[0];
    arg1[1] = sp1C[1];
    arg1[2] = sp1C[2];
}

void func_808005AC_rtlight(s32 arg0, s32 *arg1) {
    f32 sp1C[3];

    func_800C8898(arg0, sp1C);
    arg1[0] = sp1C[0] * 256.0f;
    arg1[1] = sp1C[1] * sp1C[1];
    arg1[2] = sp1C[2] * 16384.0f;
}

typedef struct {
    s16 v[3];
    s16 unk6;
    u8 b[4];
} RtLightRec3;

extern s32 func_800C8760(s32, s32);
extern s32 func_800C878C(s32, s32, s32);
extern void func_800C883C(s32, f32*);
extern void func_800C8900(s32, s32*);
extern s32 func_800E3DC0(s16*, s16*);
extern f32 sqrtf(f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/rt/light/rtlight_entrypoint_2.s")
#else
// NONMATCHING: register allocation (rec/end/e0 spilled vs held, loop constants hoisted), frame size, multu operand order
void rtlight_entrypoint_2(RtLightHdr *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    RtLightRec *start;
    RtLightRec *end;
    RtLightRec *rec;
    RtLightRec3 *e;
    RtLightRec3 *e0;
    RtLightRec3 *e1;
    u8 **cur;
    u8 **endp;
    u8 *tbl;
    u8 *pb;
    s16 *q;
    f32 spCC[2];
    f32 spD4[3];
    s32 v9C[3];
    s32 v90[3];
    s32 v84[3];
    s32 id;
    s32 i;
    s32 j;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 d2;
    s32 a3;
    s32 mul;
    u8 *d;
    s32 val;

    start = (RtLightRec *)(arg0 + 1);
    end = start + *(s16 *)&arg0->unk6;
    for (id = func_800C8760(2, 2); id != 0; id = func_800C878C(id, 2, 2)) {
        for (rec = start; rec < end; rec++) {
            if (rec->flag >= 0) {
                for (i = 0; i < RT_LIGHT_MAX; i++) {
                    if (rec->unk0[i] == id) {
                        rec->unk0[i] = 0;
                        rec->flag = arg3;
                        break;
                    }
                }
            }
        }
        func_800C8800(id, spD4);
        func_800C883C(id, spCC);
        func_8080036C_rtlight((RtLightData *)arg0, spD4, spCC[1], (u8 **)&cur, (s32 *)&endp);
        for (; cur < endp; cur++) {
            for (i = 0; i < RT_LIGHT_MAX; i++) {
                if ((*cur)[i] == 0) {
                    (*cur)[i] = id;
                    (*cur)[0xF] = arg3;
                    break;
                }
            }
        }
    }
    tbl = func_800B2190(arg1);
    for (rec = start; rec < end; rec++) {
        if (rec->flag > 0) {
            if (func_800E3DC0(rec->lo, rec->hi) != 0) {
                for (j = 0, pb = rec->unk0; j != RT_LIGHT_MAX; j++, pb++) {
                    if (*pb != 0) {
                        break;
                    }
                }
                e0 = (RtLightRec3 *)((u8 *)end + *(s16 *)&rec->unk1C * 12);
                e1 = e0 + *(s16 *)&rec->unk1E;
                if (j == RT_LIGHT_MAX) {
                    for (e = e0; e < e1; e++) {
                        d = tbl + e->unk6 * 16;
                        d[0xC] = e->b[0];
                        d[0xD] = e->b[1];
                        d[0xE] = e->b[2];
                    }
                } else {
                    for (e = e0; e < e1; e++) {
                        e->v[0] = e->b[0];
                        e->v[1] = e->b[1];
                        e->v[2] = e->b[2];
                    }
                    for (; j < RT_LIGHT_MAX; j++, pb++) {
                        if (*pb != 0) {
                            func_80800544_rtlight(*pb, v9C);
                            func_808005AC_rtlight(*pb, v90);
                            func_800C8900(*pb, v84);
                            for (e = e0; e < e1; e++) {
                                q = (s16 *)(tbl + e->unk6 * 16);
                                dx = v9C[0] - q[0];
                                dy = v9C[1] - q[1];
                                dz = v9C[2] - q[2];
                                d2 = dx * dx + dy * dy + dz * dz;
                                if (d2 < v90[1]) {
                                    a3 = d2;
                                    if (d2 != 0) {
                                        a3 = (s32)(sqrtf((f32)d2) * 256.0f);
                                    }
                                    mul = 0x10000;
                                    if (v90[0] < a3) {
                                        mul = (0x4000 - ((v90[2] * (a3 - v90[0])) >> 8)) << 2;
                                    }
                                    e->v[0] += (v84[0] * mul) >> 16;
                                    e->v[1] += (v84[1] * mul) >> 16;
                                    e->v[2] += (v84[2] * mul) >> 16;
                                }
                            }
                        }
                    }
                    for (e = e0; e < e1; e++) {
                        d = tbl + e->unk6 * 16;
                        val = e->v[0];
                        if (val >= 0x100) {
                            val = 0xFF;
                        }
                        d[0xC] = val;
                        val = e->v[1];
                        if (val >= 0x100) {
                            val = 0xFF;
                        }
                        d[0xD] = val;
                        val = e->v[2];
                        if (val >= 0x100) {
                            val = 0xFF;
                        }
                        d[0xE] = val;
                    }
                }
                rec->flag--;
            }
        }
    }
}
#endif