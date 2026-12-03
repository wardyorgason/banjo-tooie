#include "common.h"

f32 func_80028B74(s32 arg0);
extern f32 D_80041D18;
extern f32 D_80041D1C;

typedef struct {
    f32 pad0[4];
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} Unk1E3EDE0;

f32 func_800287FC(Unk1E3EDE0* arg0, s32 arg1);

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_800272B0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80027AF0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80028010.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80028328.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80028520.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_800286FC.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_800287FC.s")
#else
// NONMATCHING: scheduling, branch-likely and register names only
f32 func_800287FC(Unk1E3EDE0* arg0, s32 arg1)
{
    volatile f32 sp4;
    f32 t;

    arg0->unk14 = arg0->unk14 + arg0->unk10 * (f32)arg1;
    if (arg0->unk14 > 2.0f)
    {
        arg0->unk14 = arg0->unk14 - 4.0f;
    }
    else
    {
        arg0->unk14 = arg0->unk14;
    }
    t = arg0->unk14;
    sp4 = t;
    t = sp4;
    if (t < 0.0f)
    {
        sp4 = -t;
    }
    sp4 = sp4 - 1.0f;
    return arg0->unk1C * sp4;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_800288C0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80028A24.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80028B74.s")
#else
// NONMATCHING: if/else arms emitted in the other order, branch-likely, registers and delay slots
f32 func_80028B74(s32 arg0)
{
    volatile f32 sp4;
    volatile f32 sp0;

    sp0 = 1.0f;
    if (arg0 < 0)
    {
        sp4 = D_80041D1C;
        arg0 = -arg0;
    }
    else
    {
        sp4 = D_80041D18;
    }
    while (arg0 != 0)
    {
        if (arg0 & 1)
        {
            sp0 *= sp4;
        }
        sp4 *= sp4;
        arg0 >>= 1;
    }
    return sp0;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80028C04.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_80028DF0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3EDE0/func_800293B4.s")
