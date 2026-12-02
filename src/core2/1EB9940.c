#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct_1EB9940;

typedef struct {
    s32 unk0;
} Struct_1EB9940_4;

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB9940/func_800E0050.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB9940/func_800E0170.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB9940/func_800E02F8.s")

f32 func_800E0414(Struct_1EB9940* arg0, f32 arg1)
{
    return arg0->unk0 + arg1 * (arg0->unk2 - arg0->unk0);
}

s32 func_800E0440(Struct_1EB9940* arg0)
{
    return arg0->unk2;
}

s32 func_800E0448(Struct_1EB9940* arg0)
{
    return arg0->unk0;
}

s32 func_800E0450(Struct_1EB9940* arg0)
{
    return arg0->unk2 - arg0->unk0 + 1;
}

s32 func_800E0464(Struct_1EB9940* arg0)
{
    return arg0->unk4;
}

f32 func_800E046C(Struct_1EB9940* arg0, s32 arg1)
{
    if (arg1 == arg0->unk2)
    {
        return 0.999999f;
    }
    return (f32)(arg1 - arg0->unk0) / (arg0->unk2 - arg0->unk0);
}

void func_800E04AC(Struct_1EB9940_4 arg0)
{
}
