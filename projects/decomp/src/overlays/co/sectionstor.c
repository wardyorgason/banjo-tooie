#include "co/sectionstor.h"

typedef struct
{
    void* unk0[0x10B];
    u8 unk42C;
} UNKD_80127194;

extern UNKD_80127194 D_80127194;

void cosectionstor_entrypoint_0(void)
{
    s32 i;
    for (i = 1; i < 0x10B; i += 1)
    {
        D_80127194.unk0[i] = 0;
    }
}

void cosectionstor_entrypoint_1(void) {
    s32 i;

    for (i = 1; i < 0x10B; i++) 
    {
        if (D_80127194.unk0[i] != NULL) 
        {
            heap_free(D_80127194.unk0[i]);
            D_80127194.unk0[i] = NULL;
        }
    }
}

void cosectionstor_entrypoint_2(void) {
    s32 i;

    for (i = 1; i < 0x10B; i++)
    {
        if (D_80127194.unk0[i] != NULL)
        {
            D_80127194.unk0[i] = defrag(D_80127194.unk0[i]);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/co/sectionstor/cosectionstor_entrypoint_3.s")
#else
// NONMATCHING: 0x20>>5 folds to li 1 (orig keeps li 32/sra 5); heap_alloc result spilled at 0x30 instead of stored before the call, so sp28 sits at sp+0x2C not sp+0x28
void func_800FF44C(void);
s32 func_800DAA1C(void);
void *_gccollectDll_entrypoint_6(void*, s32*);
void *_subaddiestore_entrypoint_0(void*, void*);

void cosectionstor_entrypoint_3(s32 arg0) {
    void** slots;
    s32* sp2C;
    s32 sp28;

    slots = &D_80127194.unk0[1];
    if (arg0 >= 0xA0) {
        arg0 -= 0xA0;
        func_800FF44C();
        if (slots[arg0] != NULL) {
            heap_free(slots[arg0]);
        }
        sp2C = heap_alloc(0x10);
        slots[arg0] = sp2C;
        *sp2C = func_800DAA1C();
        sp28 = 0x20 >> 5;
        slots[arg0] = _gccollectDll_entrypoint_6(slots[arg0], &sp28);
        slots[arg0] = _subaddiestore_entrypoint_0(slots[arg0], (u8*)slots[arg0] + ((((sp28 << 5) + 0x7F) >> 7) << 4));
    }
}
#endif

extern void func_800DAA28(s32);
extern void* _gccollectDll_entrypoint_7(void*, s32*);
extern void* _subaddiestore_entrypoint_1(void*, void*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/co/sectionstor/cosectionstor_entrypoint_4.s")
#else
// NONMATCHING: sp24 at sp+0x28 not sp+0x24; the slots[arg0] load is CSE'd into one lw; 0x20>>5 folded to li 1
void cosectionstor_entrypoint_4(s32 arg0)
{
    void** slots;
    s32 sp24;

    slots = &D_80127194.unk0[1];
    if (arg0 >= 0xA0) {
        arg0 -= 0xA0;
        if (slots[arg0] != NULL) {
            func_800DAA28(*(s32*)slots[arg0]);
            sp24 = 0x20 >> 5;
            slots[arg0] = _gccollectDll_entrypoint_7(slots[arg0], &sp24);
            _subaddiestore_entrypoint_1(slots[arg0], (u8*)slots[arg0] + ((((sp24 << 5) + 0x7F) >> 7) << 4));
            heap_free(slots[arg0]);
            slots[arg0] = NULL;
        }
    }
}
#endif
