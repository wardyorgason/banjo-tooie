#include "common.h"

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    s16 unk4;
    s16 unk6;
    s32 unk8;
} DbMorphEntry;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flags;
    u8 pad8[8];
} DbMorphVtx;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} DbMorphVec3s;

typedef struct {
    u8 pad0[0x16];
    u16 unk16;
} DbMorphModel;

u8 *func_800B2190(void *);
DbMorphVec3s *func_80100480(s32, s32, void *);
s32 func_800ADE2C(s32, s32);
void func_80116568(s32, DbMorphVec3s *, DbMorphVec3s *, s32);

typedef struct {
    s16 unk0;
    s16 unk2;
    DbMorphEntry entries[1];
} DbMorphHeader;

DbMorphEntry *func_80800000_dbmorph(DbMorphHeader *arg0, s32 arg1)
{
    DbMorphEntry *entry;
    s32 i;

    entry = arg0->entries;
    for (i = 0; i < arg0->unk0; i++)
    {
        if (arg1 == entry->unk2)
        {
            return entry;
        }
        entry = (DbMorphEntry *)((u8 *)entry + entry->unk8);
    }
    return NULL;
}

s32 dbmorph_entrypoint_0(DbMorphHeader *arg0)
{
    return arg0->unk2;
}

s32 dbmorph_entrypoint_1(DbMorphHeader *arg0)
{
    return arg0->unk0;
}

s32 dbmorph_entrypoint_2(DbMorphHeader *arg0, s32 arg1)
{
    return func_80800000_dbmorph(arg0, arg1)->unk3;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/db/morph/dbmorph_entrypoint_3.s")
#else
// NONMATCHING: register allocation (entry/arg1/changed spilled vs saved regs), branch sense on the zero-weight test, align tail duplicated instead of merged
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flags;
    s16 u;
    s16 v;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} DbMorphVtx2;

void aligned4_memcpy(void *, void *, int);

void dbmorph_entrypoint_3(DbMorphHeader *arg0, DbMorphModel *arg1, void *arg2, s32 arg3, f32 *arg4)
{
    DbMorphEntry *entry;
    u8 *base;
    u8 *dstbuf;
    DbMorphVtx2 *src;
    DbMorphVtx2 *dst;
    DbMorphVtx2 *d;
    u32 changed;
    s32 count;
    s32 i;
    s32 n;
    s32 idx;
    s16 *p;
    u8 *rec;
    f32 w;
    s16 dx;
    s16 dy;
    s16 dz;
    s16 du;
    s16 dv;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    changed = arg1->unk16 & 1;
    entry = func_80800000_dbmorph(arg0, arg3);
    base = func_800B2190(arg2);
    dstbuf = func_800B2190(arg1);
    src = (DbMorphVtx2 *)(base + entry->unk4 * 0x10);
    dst = (DbMorphVtx2 *)(dstbuf + entry->unk4 * 0x10);
    if (changed) {
        n = entry->unk6;
        if (n != 0) {
            for (; n != 0; src++, dst++) {
                if (src->flags & 0x4000) {
                    aligned4_memcpy(dst, src, 0x10);
                    n--;
                }
            }
        }
        changed = 0;
    }
    rec = (u8 *)entry + 0xC;
    count = entry->unk3;
    for (i = 0; i < count; i++) {
        w = arg4[i];
        if (w == 0.0f) {
            p = (s16 *)(rec + *(s16 *)rec * 16 + 4);
            while (*p++ != -2) {
            }
            if ((u32)p & 3) {
                p++;
            }
            rec = (u8 *)p;
        } else {
            d = (DbMorphVtx2 *)(rec + 4);
            dx = (f32)d->x * w;
            dy = (f32)d->y * w;
            dz = (f32)d->z * w;
            du = (f32)d->u * w;
            dv = (f32)d->v * w;
            cr = d->r;
            cg = d->g;
            cb = d->b;
            ca = d->a;
            changed = 1;
            p = (s16 *)(rec + *(s16 *)rec * 16 + 4);
            idx = *p;
            while (idx >= -1) {
                if (idx == -1) {
                    d++;
                    dx = (f32)d->x * w;
                    dy = (f32)d->y * w;
                    dz = (f32)d->z * w;
                    du = (f32)d->u * w;
                    dv = (f32)d->v * w;
                    cr = d->r;
                    cg = d->g;
                    cb = d->b;
                    ca = d->a;
                } else {
                    dst = (DbMorphVtx2 *)(dstbuf + idx * 0x10);
                    src = (DbMorphVtx2 *)(base + idx * 0x10);
                    dst->x += dx;
                    dst->y += dy;
                    dst->z += dz;
                    dst->u += du;
                    dst->v += dv;
                    dst->r = (u32)((f32)(u32)dst->r + (f32)(cr - src->r) * w);
                    dst->g = (u32)((f32)(u32)dst->g + (f32)(cg - src->g) * w);
                    dst->b = (u32)((f32)(u32)dst->b + (f32)(cb - src->b) * w);
                    dst->a = (u32)((f32)(u32)dst->a + (f32)(ca - src->a) * w);
                }
                p++;
                idx = *p;
            }
            p++;
            if ((u32)p & 3) {
                p++;
            }
            rec = (u8 *)p;
        }
    }
    *((u8 *)arg1 + 0x17) = (changed & 1) | (*((u8 *)arg1 + 0x17) & 0xFFFE);
}
#endif

void dbmorph_entrypoint_4(DbMorphHeader *arg0, DbMorphModel *arg1, void *arg2, s32 arg3, s32 arg4)
{
    s32 n;
    DbMorphVec3s *out;
    DbMorphVec3s *buf;
    s32 count;
    u8 *sp2C;
    DbMorphVtx *vtx;
    DbMorphEntry *entry;

    entry = func_80800000_dbmorph(arg0, arg3);
    count = entry->unk6;
    sp2C = func_800B2190(arg1);
    if (arg1->unk16 & 1)
    {
        vtx = (DbMorphVtx *)(sp2C + entry->unk4 * 0x10);
    }
    else
    {
        vtx = (DbMorphVtx *)(func_800B2190(arg2) + entry->unk4 * 0x10);
    }
    buf = func_80100480(4, count, vtx);
    out = buf;
    for (n = count; n != 0; vtx++)
    {
        if (vtx->flags & 0x4000)
        {
            out->x = vtx->x;
            out->y = vtx->y;
            out->z = vtx->z;
            out++;
            n--;
        }
    }
    n = count;
    func_80116568(func_800ADE2C(arg4, entry->unk0), buf, buf, count);
    out = buf;
    vtx = (DbMorphVtx *)(sp2C + entry->unk4 * 0x10);
    for (; n != 0; vtx++)
    {
        if (vtx->flags & 0x4000)
        {
            vtx->x = out->x;
            vtx->y = out->y;
            vtx->z = out->z;
            out++;
            n--;
        }
    }
}
