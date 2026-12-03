#include "core2/1E6A730.h"

typedef struct ba_swim_s {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    f32 unk10;
    f32 unk14;
    f32 unk18[3];
    f32 unk24;
    f32 unk28[3];
} BaSwim;

s32 func_80090E40(void)
{
	return 0x18;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E6A730/func_80090E48.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E6A730/func_80090F38.s")

void func_80091030(PlayerState* self)
{
    ((BaSwim*)self->unk30)->unk8 = 0.0f;
    ((BaSwim*)self->unk30)->unk4 = 0.0f;
    ((BaSwim*)self->unk30)->unkC = 1;
}

void func_80091054(PlayerState* self)
{

}

void func_8009105C(PlayerState* self)
{
    ((BaSwim*)self->unk30)->unkC = 0;
    ((BaSwim*)self->unk30)->unk4 = 2.0f;
    ((BaSwim*)self->unk30)->unkE = 0;
    ((BaSwim*)self->unk30)->unk10 = 0.0f;
    ((BaSwim*)self->unk30)->unk14 = 0.0f;
    ((BaSwim*)self->unk30)->unkF = 1;
    func_800910BC(self, 1);
}

void func_800910BC(PlayerState* self, s32 arg1)
{
    if (((BaSwim*)self->unk30)->unkE == 4) {
        ((BaSwim*)self->unk30)->unk4 = 0.0f;
        ((BaSwim*)self->unk30)->unkC = 0;
        ((BaSwim*)self->unk30)->unk14 = 0.0f;
        ((BaSwim*)self->unk30)->unk10 = ((BaSwim*)self->unk30)->unk14;
    }
    ((BaSwim*)self->unk30)->unkE = arg1;
}

void func_80091104(PlayerState* self, s32 arg1)
{
    ((BaSwim*)self->unk30)->unkF = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E6A730/func_80091110.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E6A730/func_80091290.s")

void func_800914FC(PlayerState* self, f32 arg1, s32 arg2)
{
    func_80091290(self, arg1, arg2, 4);
}
