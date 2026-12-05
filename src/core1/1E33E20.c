#include "common.h"

/* Provided by libultra. */
s32 __osDisableInt(void);
void __osRestoreInt(s32);

s32 func_8001C324(void *arg0, void *arg1, void *arg2);

void inflate(s32 *lastBlock);
void inflate_block(s32 *lastBlock);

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
    func_8001C324(NULL, NULL, NULL);
    __osRestoreInt(intState);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/func_8001C324.s")
#else
// NONMATCHING: -O0-style original (0xA90 frame, s-regs saved, every intermediate in the frame, dead
// `j`/`li` tail) plus the hand-written inflate fragments' hidden state: the original sets s7 = arg0+2,
// s6 = arg2 and passes arg1/0.0/clamped-z in $f16/$f17/$f18 to inflate (raw mtc1 bit moves, not C
// values). Same arithmetic, compares (>, >=0 && <), the single inflate call, and the two zero stores
// to D_8003F760[0] and [1] after it.
s32 func_8001C324(void *arg0, void *arg1, void *arg2) {
    s32 err;
    s32 left;
    s32 w;
    s32 z;
    s32 lastBlock;

    err = 0;
    left = 0;
    z = 0x70000000;
    w = (s32)arg0 - (s32)arg1;
    if (w > z) {
        z = w;
    }
    w = (s32)arg2 - (s32)arg1;
    if (w >= 0 && w < z) {
        z = w;
    }
    inflate(&lastBlock);
    D_8003F760[0] = err;
    D_8003F760[1] = left;
    return 0;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate_block.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate_dynamic.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate_stored.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate_fixed.s")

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
