#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} DbTexEntry;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    DbTexEntry entries[1];
} DbTexHeader;

void *heap_alloc_sided(s32 size, s32 alloc_side);
void heap_free(void *mem);
void rare_memcpy(void *dst, void *src, int length);
void func_800E6950(s32, s32, u8 *);
s32 func_800D5944(void);

DbTexHeader *dbtex_entrypoint_0(DbTexHeader *arg0) {
    DbTexHeader *new;
    DbTexEntry *p;
    DbTexEntry *end;
    u8 *dst;
    s32 size;

    if (arg0 == NULL) {
        return NULL;
    }
    if (!(arg0->unk6 & 0x100)) {
        return NULL;
    }
    size = arg0->unk4 * 8 + 8;
    new = heap_alloc_sided(arg0->unk0 + size, 1);
    rare_memcpy(new, arg0, size);
    end = new->unk4 + new->entries;
    dst = (u8 *)end;
    for (p = new->entries; p < end; p++) {
        func_800E6950(p->unk0 + 0x1EF6, 0, dst);
        dst += func_800D5944();
    }
    return new;
}

void dbtex_entrypoint_1(void *arg0) {
    if (arg0 != NULL) {
        heap_free(arg0);
    }
}
