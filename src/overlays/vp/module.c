#include "common.h"

/* --- prototypes and data used by this overlay --- */
typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s32 unk4;
} VpModuleEntry;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30[1];
} VpModule;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ VpModuleEntry unk8[1];
} VpModuleBlock;

typedef struct {
    /* 0x00 */ s32 (*unk0)(VpModule *, VpModuleEntry *);
    /* 0x04 */ void (*unk4)(s32, VpModule *);
    /* 0x08 */ void (*unk8)(s32);
    /* 0x0C */ void (*unkC)(s32, s32, void *, s32);
    /* 0x10 */ void (*unk10)(void *, s32);
} VpModuleFuncs;

extern VpModuleFuncs D_808008C0_vpmodule[];

extern void *heap_alloc(s32);
extern void heap_free(void *);
extern void aligned8_memcpy(void *, void *, int);
extern s32 func_800E3DC0(s16 *, s16 *);
extern void _dbvpl_entrypoint_1(void *, void *, void *, void *);

s32 func_80800000_vpmodule(s32);
VpModuleBlock *vpmodule_entrypoint_0(VpModule *, void *, void *);
void vpmodule_entrypoint_1(VpModule *, VpModule *);
void vpmodule_entrypoint_2(VpModuleBlock *, VpModule *);
void vpmodule_entrypoint_3(VpModuleBlock *, VpModule *, void *);
s32 vpmodule_entrypoint_4(u8 *, VpModule *, s32, s32);
void func_808005C4_vpmodule(VpModuleBlock *, VpModule *, void *);

s32 func_80800000_vpmodule(s32 arg0) {
    if (arg0 == 0) {
        return 0;
    }
    if ((arg0 >= 0x4B0 && arg0 < 0x6A4) || (arg0 >= 0x834 && arg0 < 0x898)) {
        return 1;
    }
    if (arg0 >= 0xC8 && arg0 < 0x12C) {
        return 2;
    }
    if (arg0 >= 0x1F4 && arg0 < 0x258) {
        return 3;
    }
    if (arg0 >= 0x64 && arg0 < 0xC8) {
        return 4;
    }
    return -1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/module/vpmodule_entrypoint_0.s")
#else
// NONMATCHING: register allocation and scheduling only (loop `sw v0,4(s0)` scheduled before the
// `addiu s0`/`bne` instead of after; $t0/$v0 register choices differ; same ops, same offsets)
VpModuleBlock *vpmodule_entrypoint_0(VpModule *arg0, void *arg1, void *arg2) {
    VpModuleBlock *block;
    VpModuleEntry *e;
    u8 *p;
    u8 *end;
    s32 size;
    s32 count;
    s32 i;
    s32 type;
    s32 off;

    count = arg0->unk2C;
    if (count == 0) {
        return NULL;
    }
    size = (count << 3) + 8;
    while (size & 0xF) {
        size++;
    }
    size += (arg0->unk20 << 4) + (arg0->unk22 << 4);
    block = heap_alloc(size);
    e = block->unk8;
    for (i = 0; i < count; i++) {
        off = arg0->unk30[i];
        p = (u8 *)(off + (s32)arg0);
        type = func_80800000_vpmodule(*(s32 *)p);
        e->unk0 = type;
        e->unk1 = 1;
        e->unk2 = i;
        e->unk4 = D_808008C0_vpmodule[type].unk0(arg0, p);
        e++;
    }
    end = (u8 *)e;
    while ((s32)end & 0xF) {
        end++;
    }
    block->unk0 = end - (u8 *)block;
    _dbvpl_entrypoint_1(arg0, end, arg1, arg2);
    block->unk4 = block->unk0 + (arg0->unk20 << 4);
    func_808005C4_vpmodule(block, arg0, arg1);
    return block;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/module/vpmodule_entrypoint_1.s")
#else
// NONMATCHING: one commutative addu's operands are swapped (addu s1,a0,t8 vs addu s1,t8,a0)
void vpmodule_entrypoint_1(VpModule *arg0, VpModule *arg1) {
    VpModuleEntry *e;
    VpModuleEntry *end;

    end = (VpModuleEntry *)((u8 *)arg0 + (arg1->unk2C << 3) + 8);
    for (e = (VpModuleEntry *)((u8 *)arg0 + 8); e < end; e++) {
        D_808008C0_vpmodule[e->unk0].unk8(e->unk4);
    }
    heap_free(arg0);
}
#endif

void vpmodule_entrypoint_2(VpModuleBlock *arg0, VpModule *arg1) {
    VpModuleEntry *e;
    VpModuleEntry *end;

    end = (VpModuleEntry *)((arg1->unk2C << 3) + (s32)arg0 + 8);
    for (e = (VpModuleEntry *)((u8 *)arg0 + 8); e < end; e++) {
        if (e->unk1 != 0) {
            D_808008C0_vpmodule[e->unk0].unk4(e->unk4, arg1);
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/module/vpmodule_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/module/func_808005C4_vpmodule.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/module/vpmodule_entrypoint_4.s")
#else
// NONMATCHING: register allocation only ($t0/$v0 swapped for the end pointer and loop body base)
s32 vpmodule_entrypoint_4(u8 *arg0, VpModule *arg1, s32 arg2, s32 arg3) {
    VpModuleEntry *e;
    VpModuleEntry *end;
    s32 off;

    end = (VpModuleEntry *)(arg0 + (arg1->unk2C << 3) + 8);
    for (e = (VpModuleEntry *)(arg0 + 8); e < end; e++) {
        off = arg1->unk30[e->unk2];
        if (arg2 == *(s32 *)((u8 *)arg1 + off)) {
            e->unk1 = arg3;
            return 1;
        }
    }
    return 0;
}
#endif
