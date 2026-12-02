#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/move/thrust/func_80800000_bamovethrust.s")

void bamovethrust_entrypoint_0(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/move/thrust/bamovethrust_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/move/thrust/bamovethrust_entrypoint_2.s")

typedef struct {
    u8 pad0[0x84];
    f32 unk84;
    u8 pad88[4];
    f32 unk8C;
} Struct_bamovethrust_C8;

typedef struct {
    u8 pad0[0xC8];
    Struct_bamovethrust_C8 *unkC8;
} Struct_bamovethrust_PS;

void bamovethrust_entrypoint_3(Struct_bamovethrust_PS *self, f32 arg1) {
    self->unkC8->unk8C = arg1;
}

void bamovethrust_entrypoint_4(Struct_bamovethrust_PS *self, f32 arg1) {
    self->unkC8->unk84 = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/move/thrust/bamovethrust_entrypoint_5.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/move/thrust/bamovethrust_entrypoint_6.s")
