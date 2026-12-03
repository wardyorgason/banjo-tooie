#include "common.h"

typedef struct {
    s16 unk0;
    u16 unk2;
    u16 unk4;
    u8 pad6[8];
} GcMapEntry;

extern GcMapEntry D_80800F10_gcmapDll[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/func_80800000_gcmapDll.s")
#else
// NONMATCHING: same loads/branches, but IDO inverts the first test and hoists the loop's `jr ra`
GcMapEntry *func_80800000_gcmapDll(s32 arg0)
{
    GcMapEntry *entry;

    if (D_80800F10_gcmapDll[0].unk0 == 0) {
        return NULL;
    }
    entry = D_80800F10_gcmapDll;
    while (arg0 != entry->unk0) {
        if (entry[1].unk0 == 0) {
            return NULL;
        }
        entry++;
    }
    return entry;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/gcmapDll_entrypoint_0.s")
#else
// NONMATCHING: IDO CSEs the table address into one register pair and hoists the `jr ra`;
// the original materialises it twice and uses beqzl
s32 gcmapDll_entrypoint_0(s32 arg0)
{
    s16 *p;
    s32 v;

    if (D_80800F10_gcmapDll[0].unk0 == 0) {
        return 0;
    }
    p = &D_80800F10_gcmapDll[0].unk0;
    v = *p;
    while (v != arg0) {
        v = p[7];
        p += 7;
        if (v == 0) {
            return 0;
        }
    }
    return 1;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/gcmapDll_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/func_8080045C_gcmapDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/func_808005A8_gcmapDll.s")

void func_800BF744(s32, s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/func_80800668_gcmapDll.s")
#else
// NONMATCHING: only prologue scheduling differs (sw s0/move s0,a1 come before sw s2)
void func_80800668_gcmapDll(s32 arg0, s16 *arg1, s32 arg2)
{
    s32 i;

    for (i = 0; i < arg2; i++, arg1 += 2) {
        func_800BF744(arg1[0], arg1[1]);
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/gcmapDll_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/gcmapDll_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/func_80800A94_gcmapDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/gcmapDll_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/gcmapDll_entrypoint_5.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/gcmapDll_entrypoint_6.s")
