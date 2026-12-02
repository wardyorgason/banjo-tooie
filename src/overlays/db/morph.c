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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/db/morph/dbmorph_entrypoint_3.s")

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
