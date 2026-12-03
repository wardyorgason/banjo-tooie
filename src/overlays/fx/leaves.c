#include "common.h"
#include "vector.h"
#include "core1/heap.h"
#include "core2/1EAF950.h"
#include "core2/1EB5E70.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 unk4[3];
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C[3];
    /* 0x28 */ f32 unk28[3];
    /* 0x34 */ u8 unk34;
} FxLeavesParticle;

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ Vector* unk1C;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ u8 unk22;
    /* 0x24 */ s32 unk24[4];
    /* 0x34 */ u8 unk34;
    /* 0x38 */ f32 unk38;
} FxLeaves;

s32 func_800DF350(void);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/fx/leaves/func_80800000_fxleaves.s")

void func_80800288_fxleaves(FxLeaves* arg0, s32 arg1)
{
    arg0->unk22 = arg1;
}

void fxleaves_entrypoint_0(FxLeaves* arg0)
{
    vector_clear(arg0->unk1C);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/fx/leaves/fxleaves_entrypoint_1.s")

int fxleaves_entrypoint_2(FxLeaves* arg0)
{
    return arg0->unk22 != 1 && vector_size(arg0->unk1C) == 0;
}

void fxleaves_entrypoint_3(FxLeaves* arg0)
{
    vector_free(arg0->unk1C);
    heap_free(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/fx/leaves/fxleaves_entrypoint_4.s")

void fxleaves_entrypoint_5(s32 arg0)
{
    func_80800288_fxleaves(arg0,1);
}

void fxleaves_entrypoint_6(s32 arg0)
{
    func_80800288_fxleaves(arg0,0x2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/fx/leaves/fxleaves_entrypoint_7.s")
