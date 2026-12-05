#include "common.h"

/* Provided by libultra. */
s32 __osDisableInt(void);
void __osRestoreInt(s32);

s32 func_8001C324(void);

extern u32 D_8007D158[];
extern u32 D_8003F760[];
extern u32 D_8003F764[];

extern u32 D_8007C714[];
extern u32 D_8007D0D8[];
s32 inflate_codes(u32*, u32*, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/func_8001C2F0.s")
#else
// NONMATCHING: frame 32 vs 16 bytes, stack slots and instruction order
void func_8001C2F0(void) {
    s32 intState;

    intState = __osDisableInt();
    func_8001C324();
    __osRestoreInt(intState);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/func_8001C324.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate_block.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate_dynamic.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate_stored.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate_fixed.s")
#else
// NONMATCHING: -O0 fragment of the hand-written inflate routine: saves $ra/$s6 into the caller's frame, uses $s6 as implicit state for inflate_codes; same jal and args
s32 inflate_fixed(void)
{
    inflate_codes(D_8007C714, D_8007D0D8, 7, 5);
    return 0;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/huft_build.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate_codes.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/func_8001D1E0.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/func_8001D30C.s")
#else
// NONMATCHING: same load; IDO folds the +0 into lw so the lui+addiu address materialisation is missing
u32 func_8001D30C(void)
{
    return D_8007D158[0];
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/func_8001D31C.s")
#else
// NONMATCHING: same load; IDO folds the +0 into lw so the lui+addiu address materialisation is missing
u32 func_8001D31C(void)
{
    return D_8003F760[0];
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/func_8001D32C.s")
#else
// NONMATCHING: same load; IDO folds the +0 into lw so the lui+addiu address materialisation is missing
u32 func_8001D32C(void)
{
    return D_8003F764[0];
}
#endif
