#include "common.h"

void func_800B2324(void *arg0, u8 **arg1, u8 **arg2);

s32 dbvpl_entrypoint_0(s32 *arg0, s32 arg1) {
    s32 i;
    s32 *p;

    for (i = 0; i < arg0[0xB]; i++) {
        p = (s32 *)((u8 *)arg0 + arg0[i + 0xC]);
        if (arg1 == *p) {
            return (s32)p;
        }
    }
    return NULL;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/db/vpl/dbvpl_entrypoint_1.s")
#else
// NONMATCHING: sp slot of &start is sp+0x50 not sp+0x4C; register names differ.
void dbvpl_entrypoint_1(s32 arg0, u8 *arg1, void *arg2, s32 *arg3) {
    u8 *start;
    u8 *end;
    u8 *p;
    u8 *dst;
    s32 i;
    s32 idx;

    func_800B2324(arg2, &start, &end);
    for (p = start; p < end; p += 0x10) {
        idx = *(u16 *)(p + 6) & 0x7FFF;
        if (idx == 0x7FFF) {
            continue;
        }
        if (arg3[0] != 0xFF || arg3[1] != 0xFF || arg3[2] != 0xFF) {
            for (i = 0; i < 3; i++) {
                p[0xC + i] = (s32)(p[0xC + i] * arg3[i]) >> 8;
            }
        }
        dst = arg1 + (idx << 4);
        aligned8_memcpy(dst, p, 0x10);
        i = *(u16 *)(dst + 6) & 0x8000;
        *(u16 *)(dst + 6) = i;
        *(u16 *)(dst + 6) = i | (((s32)(p - start) >> 4) & 0x7FFF);
    }
}
#endif
