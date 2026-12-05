#include "common.h"

void func_80020E74(void *);
void func_80020E40(void *, void *);
s32 func_800218C4(s32);

typedef struct Unk800411F4Node {
    struct Unk800411F4Node *unk0;
} Unk800411F4Node;

typedef struct Unk800411F4 {
    u8 pad0[0x2C];
    Unk800411F4Node *unk2C;
} Unk800411F4;

extern Unk800411F4 *D_800411F4;

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80020F70.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021574.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021794.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_800217F4.s")
#else
// NONMATCHING: original (unoptimised-style core1) reloads D_800411F4 with its own lui per load and leaves the jr delay slot empty
void func_800217F4(Unk800411F4Node *arg0)
{
    arg0->unk0 = D_800411F4->unk2C;
    D_800411F4->unk2C = arg0;
}
#endif

void func_80021818(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021820.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021884.s")
#else
// NONMATCHING: -O0 original spills/reloads the argument for each call and has a dead `b; nop` tail
void func_80021884(void *arg0) {
    func_80020E74(arg0);
    func_80020E40(arg0, (u8 *)D_800411F4 + 0x14);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_800218C4.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021928.s")
#else
// NONMATCHING: -O0 original spills/reloads the argument, applies the mask in the branch delay slot and has a dead tail
s32 func_80021928(s32 arg0) {
    return func_800218C4(arg0) & ~0xF;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021960.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021A00.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38AA0/func_80021AD0.s")
