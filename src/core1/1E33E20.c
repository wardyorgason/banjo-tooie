#include "common.h"

/* Provided by libultra. */
s32 __osDisableInt(void);
void __osRestoreInt(s32);

s32 func_8001C324(void);
u8* func_8001D30C(void);
u32 func_8001D31C(void);
u32 func_8001D32C(void);

/* Declared as arrays: IDO materialises the base (lui+addiu) then loads at offset 0. */
extern u32 D_8007D158[];
extern u32 D_8003F760[];
extern u32 D_8003F764[];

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

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate_fixed.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/huft_build.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate_codes.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/func_8001D1E0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/func_8001D30C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/func_8001D31C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/func_8001D32C.s")
