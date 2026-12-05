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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/func_8001D1E0.s")
#else
// NONMATCHING: -O0-style original (0xA90 frame with s-regs saved, store loops unrolled by 4, table
// pointers kept in fixed frame slots, dead tail) and different frame slots for l/bl/bd; same four
// fill loops (0x90x8, 0x70x9, 0x18x7, 8x8, then 0x1E x 5), the two huft_build calls with the same
// arguments (0x120/0x101/cplens/cplext then 0x1E/0/cpdist/cpdext), and bl = 7 / bd = 5.
void func_8001D1E0(void) {
    s32 l[0x120];
    HuftEntry *tlp;
    HuftEntry *tdp;
    s32 bl;
    s32 bd;
    s32 i;

    for (i = 0; i < 0x90; i++) {
        l[i] = 8;
    }
    for (i = 0x90; i < 0x100; i++) {
        l[i] = 9;
    }
    for (i = 0x100; i < 0x118; i++) {
        l[i] = 7;
    }
    for (i = 0x118; i < 0x120; i++) {
        l[i] = 8;
    }
    bl = 7;
    huft_build((u32 *)l, 0x120, 0x101, cplens, cplext, &tlp, &bl);
    for (i = 0; i < 0x1E; i++) {
        l[i] = 5;
    }
    bd = 5;
    huft_build((u32 *)l, 0x1E, 0, cpdist, cpdext, &tdp, &bd);
}
#endif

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
