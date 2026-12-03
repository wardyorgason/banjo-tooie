#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80020F70.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021574.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021794.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_800217F4.s")
#else
// NONMATCHING: original (unoptimised-style core1) reloads D_800411F4 with its own lui per load and leaves the jr delay slot empty
typedef struct Unk800411F4Node {
    struct Unk800411F4Node *unk0;
} Unk800411F4Node;

typedef struct Unk800411F4 {
    /* 0x00 */ u8 pad0[0x2C];
    /* 0x2C */ Unk800411F4Node *unk2C;
} Unk800411F4;

extern Unk800411F4 *D_800411F4;

void func_800217F4(Unk800411F4Node *arg0)
{
    arg0->unk0 = D_800411F4->unk2C;
    D_800411F4->unk2C = arg0;
}
#endif

void func_80021818(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021820.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021884.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_800218C4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021928.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021960.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021A00.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021AD0.s")
