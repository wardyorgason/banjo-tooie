#include "common.h"
#include "core1/1E32FE0.h"
#include "core1/mlmtx.h"
#include "memory.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ void *unk8;
    /* 0x0C */ s16 unkC;
    /* 0x10 */ MtxF unk10;
} Unk800ADF98;

void func_800E0A50(void *);
void func_800E0A70(s16);
void *func_800E0A98(void *);
void *func_800E0A28(s16);
Unk800ADF98 *func_800AE080(s16 arg0);

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E875C0/func_800ADCD0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E875C0/func_800ADD80.s")

MtxF *func_800ADE2C(Unk800ADF98 *arg0, s32 arg1) {
    if (arg1 == -1) {
        return &arg0->unk10;
    }
    return (MtxF *)((u8 *)arg0 + arg1 * 0x40 + 0x50);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E875C0/func_800ADE50.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E875C0/func_800ADEC4.s")

void func_800ADF5C(Unk800ADF98 *arg0) {
    if (arg0->unk8 != NULL) {
        func_800E0A50(arg0->unk8);
    }
    heap_free(arg0);
}

Unk800ADF98 *func_800ADF98(void) {
    Unk800ADF98 *p = heap_alloc(0x50);

    p->unk0 = 0;
    p->unk4 = 0;
    p->unk8 = NULL;
    p->unkC = 0;
    func_80019CD4();
    mlMtxGet(&p->unk10);
    return p;
}

void func_800ADFE0(s16 arg0) {
    Unk800ADF98 *p = func_800AE080(arg0);

    if (p->unkC != 0) {
        func_800E0A70(p->unkC);
    }
    func_8001B754(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E875C0/func_800AE020.s")

Unk800ADF98 *func_800AE080(s16 arg0) {
    if (arg0 == 0) {
        return NULL;
    }
    return func_8001B798(arg0);
}

s32 func_800AE0B8(Unk800ADF98 *arg0) {
    if (arg0 != NULL) {
        return arg0->unk0;
    }
    return 1;
}

s32 func_800AE0D0(Unk800ADF98 *arg0) {
    if (arg0 != NULL) {
        return arg0->unk0;
    }
    return 0;
}

s32 func_800AE0E8(s16 arg0) {
    if (arg0 != 0) {
        return func_800AE080(arg0)->unk0;
    }
    return 1;
}

s32 func_800AE124(s16 arg0) {
    if (arg0 != 0) {
        return func_800AE080(arg0)->unk0;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E875C0/func_800AE160.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E875C0/func_800AE1E8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E875C0/func_800AE290.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E875C0/func_800AE40C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E875C0/func_800AE598.s")

void *func_800AE5F0(Unk800ADF98 *arg0) {
    if (arg0->unk8 != NULL) {
        arg0->unk8 = func_800E0A98(arg0->unk8);
    }
    return defrag(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E875C0/func_800AE630.s")

void *func_800AE6BC(Unk800ADF98 *arg0) {
    if (arg0->unkC != 0) {
        return func_800E0A28(arg0->unkC);
    }
    return arg0->unk8;
}

void func_800AE6FC(Unk800ADF98 *arg0, s16 arg1) {
    arg0->unkC = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E875C0/func_800AE708.s")
