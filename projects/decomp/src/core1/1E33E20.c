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
void func_8001C2F0(void *arg0, void *arg1, void *arg2) {
    s32 intState;

    intState = __osDisableInt();
    func_8001C324(arg0, arg1, arg2);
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

/* Original inflate tables, read by the hand-written inflate fragments (kept in asm/data). */
extern u16 cplens[];
extern u8 cplext[];
extern u16 cpdist[];
extern u8 cpdext[];
extern u32 D_8007C710[];

/* Layout of the 0x120-entry table huft_build fills (each entry 4 bytes: u8 e, u8 b, u16 n/t). */
typedef struct {
    /* 0x0 */ u8 e;
    /* 0x1 */ u8 b;
    /* 0x2 */ u16 n;
} HuftEntry;

void huft_build(u32 *b, u32 n, u32 s, u16 *d, u8 *e, HuftEntry **t, s32 *m);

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
