#include "common.h"

typedef struct {
    u8 pad0[0x1C];
} Unk800B3310Elem;

typedef struct {
    u8 pad0[0x10];
    Unk800B3310Elem *unk10;
    Unk800B3310Elem *unk14;
    Unk800B3310Elem unk18[1];
} Unk800B3310;

void func_800B36C0(Unk800B3310 *, f32 *, f32 *, f32);
void func_800C8960(f32 *, f32 *);

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8CC00/func_800B3310.s")

void func_800B3370(void* arg0) 
{
    heap_free(arg0);
}
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8CC00/func_800B3390.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8CC00/func_800B3494.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8CC00/func_800B36C0.s")

void func_800B3748(Unk800B3310 *arg0)
{
    f32 sp24[3];
    f32 sp18[3];

    func_800C8960(sp18, sp24);
    func_800B36C0(arg0, sp24, sp18, 500.0f);
}

s32 func_800B3784(Unk800B3310 *arg0)
{
    return arg0->unk10 - arg0->unk18;
}

void func_800B37A4(Unk800B3310 *arg0, Unk800B3310Elem **arg1, Unk800B3310Elem **arg2)
{
    *arg1 = arg0->unk18;
    *arg2 = arg0->unk10;
}

void func_800B37B8(s32 *arg0, s32 *arg1)
{
    ml_vec3i_copy(arg1, arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8CC00/func_800B37E4.s")

void func_800B388C(Unk800B3310 *arg0, s32 arg1)
{
    arg0->unk14 = &arg0->unk18[arg1];
}

void func_800B38A8()
{
    ml_vec3i_copy();
}

void func_800B38C8()
{
    func_800C87B8();
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8CC00/func_800B38E8.s")
