#include "common.h"
#include "core1/1E32FE0.h"
#include "core1/heap.h"

void func_800A56A4(void);
u32 func_800A57EC(s32 arg0);
void heap_free(void *mem);

void cadbmgrDll_entrypoint_0(void **arg0, s32 arg1) {
    s32 a;
    s32 b;

    *arg0 = heap_alloc(arg1 * 2 + 0x40);
    for (a = 2, b = 4; b != 0x24; a += 8, b += 0x10) {
        *(s16 *)((u8 *)*arg0 + a + 0x1E) = 0;
        *(s32 *)((u8 *)*arg0 + b - 4) = 0;
        *(s16 *)((u8 *)*arg0 + a + 0x20) = 0;
        *(s32 *)((u8 *)*arg0 + b) = 0;
        *(s16 *)((u8 *)*arg0 + a + 0x22) = 0;
        *(s32 *)((u8 *)*arg0 + b + 4) = 0;
        *(s16 *)((u8 *)*arg0 + a + 0x24) = 0;
        *(s32 *)((u8 *)*arg0 + b + 8) = 0;
    }
    *(s32 *)((u8 *)*arg0 + 0x38) = arg1;
    func_800A56A4();
}

void cadbmgrDll_entrypoint_1(void *arg0) {
    func_800A56A4();
    heap_free(*(void **)arg0);
    *(void **)arg0 = NULL;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ca/dbmgrDll/func_808000F4_cadbmgrDll.s")

/*
 * Result of the best free slot: s32 (it is loaded from an s32 table when no
 * slot is found, and no sign/zero extension follows the call).
 */
s32 func_808004C4_cadbmgrDll(u8 *arg0, s32 arg1, s32 arg2);
s32 func_808003D8_cadbmgrDll(u8 *arg0, s32 arg1, s32 arg2);
void func_80800528_cadbmgrDll(u8 *arg0, s32 arg1, s32 arg2);
void func_808000F4_cadbmgrDll(s32 arg0);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ca/dbmgrDll/cadbmgrDll_entrypoint_2.s")
#else
// NONMATCHING: frame 64 vs 48 and register choice (s0/s1 vs a3/s0); same loads/stores/constants
s32 cadbmgrDll_entrypoint_2(u8 *arg0, s32 arg1, s32 arg2)
{
    s32 best;
    s32 n;
    s32 i;

    if (arg0[arg2 * 2 + 0x3C] != 0) {
        return 0;
    }
    best = func_808004C4_cadbmgrDll(arg0, arg1, arg2);
    n = *(s32 *)(arg0 + 0x38);
    i = 0;
    if (n > 0) {
        do {
            i++;
            if (arg1 == arg0[i * 2 + 0x3A]) {
                u8 v = arg0[i * 2 + 0x3B];

                if (v >= best) {
                    arg0[i * 2 + 0x3B] = v + 1;
                    n = *(s32 *)(arg0 + 0x38);
                }
            }
        } while (i < n);
    }
    arg0[arg2 * 2 + 0x3C] = arg1;
    arg0[arg2 * 2 + 0x3D] = best;
    func_808003D8_cadbmgrDll(arg0, arg1, ((s32 *)arg0)[arg1 - 1] + 1);
    if (best < ((s32 *)arg0)[arg1 - 1] - 1) {
        func_80800528_cadbmgrDll(arg0, arg1, best);
    }
    func_808000F4_cadbmgrDll(arg2);
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ca/dbmgrDll/func_808003D8_cadbmgrDll.s")
#else
// NONMATCHING: one stack spill slot (v0 spilled to 44(sp) vs 40(sp)); frame and code otherwise equal
typedef struct {
    /* 0x00 */ u8 unk0[0x1E];
    /* 0x1E */ s16 unk1E[0x11];
} cadbmgrDll_Local2;

s32 func_808003D8_cadbmgrDll(u8 *arg0, s32 arg1, s32 arg2)
{
    s32 *p = (s32 *)arg0 + arg1;

    if (arg2 != 0) {
        if (p[-1] != 0) {
            func_8001B710(((cadbmgrDll_Local2 *)arg0)->unk1E[arg1],
                          func_800A57EC(arg1) * arg2);
        } else {
            ((cadbmgrDll_Local2 *)arg0)->unk1E[arg1] =
                func_8001B668(0, func_800A57EC(arg1));
        }
    } else if (p[-1] != 0) {
        func_8001B754(((cadbmgrDll_Local2 *)arg0)->unk1E[arg1]);
        ((cadbmgrDll_Local2 *)arg0)->unk1E[arg1] = 0;
    }
    p[-1] = arg2;
    *(s32 *)(arg0 + 0x30) = -1;
    *(s32 *)(arg0 + 0x34) = 0;
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ca/dbmgrDll/func_808004C4_cadbmgrDll.s")
#else
// NONMATCHING: only the operand order of one addu differs (addu a2,a0,t8 vs addu a2,t8,a0)
s32 func_808004C4_cadbmgrDll(u8 *arg0, s32 arg1, s32 arg2)
{
    s32 i = *(s32 *)(arg0 + 0x38) - 1;
    s32 best = ((s32 *)arg0)[arg1 - 1];

    for (; i >= 0; i--) {
        if (arg1 == arg0[i * 2 + 0x3C]) {
            if (arg2 < i) {
                u8 v = arg0[i * 2 + 0x3D];
                if (best >= v) {
                    best = v;
                }
            }
        }
    }
    return best;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ca/dbmgrDll/func_80800528_cadbmgrDll.s")
#else
// NONMATCHING: register choice only (addiu s1,s0,-1 / move a2,s1 vs addiu a2,s0,-1 / move s1,a2)
void func_80800528_cadbmgrDll(s32 *arg0, s32 arg1, s32 arg2)
{
    s32 j;
    s32 i = arg0[arg1 - 1] - 1;

    while (arg2 < i) {
        j = i - 1;
        func_808005AC_cadbmgrDll(arg0, arg1, j, i);
        i = j;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ca/dbmgrDll/func_808005AC_cadbmgrDll.s")
#else
// NONMATCHING: only the operand order of the two pointer adds differs (addu a0,v0,t1 vs addu a0,t1,v0)
void func_808005AC_cadbmgrDll(s32 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    u32 size = func_800A57EC(arg1);
    u8 *base = func_8001B798(((s16 *)arg0)[arg1 + 15]);

    rare_memcpy(base + arg3 * size, base + arg2 * size, size);
}
#endif
