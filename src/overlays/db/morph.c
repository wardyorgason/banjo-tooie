#include "common.h"

typedef struct {
    u8 pad0[2];
    u8 unk2;
    u8 unk3;
    s32 unk4;
    s32 unk8;
} DbMorphEntry;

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/db/morph/dbmorph_entrypoint_4.s")
