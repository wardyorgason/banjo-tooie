#include "common.h"

s32 func_80800000_idflame(u8 *arg0, s16 arg1)
{
    s32 i;

    for (i = 0; i < arg0[0xA]; i++) {
        if (arg1 < ((s16 *)(arg0 + 0xC))[i]) {
            break;
        }
    }
    return i;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/flame/idflame_entrypoint_0.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/flame/idflame_entrypoint_1.s")
#else
// NONMATCHING: register allocation and scheduling in the shift loop only
typedef struct {
    s16 *unk0;
    s16 *unk4;
} IdFlameList;

extern IdFlameList B_80800560_idflame;

void idflame_entrypoint_1(s32 arg0, s16 *arg1, s32 arg2, s32 arg3)
{
    s16 *end;
    s16 *ptr;
    s16 value;
    s16 *src;
    s16 *dst;

    end = B_80800560_idflame.unk4;
    ptr = B_80800560_idflame.unk0;
    value = *arg1;
    src = end - 1;
    for (; ptr < end; ptr++) {
        if (value < *ptr) {
            break;
        }
    }
    if (ptr == end) {
        *ptr = value;
        B_80800560_idflame.unk4++;
        return;
    }
    dst = end;
    while (ptr < dst) {
        *dst = *src;
        dst--;
        src--;
    }
    *ptr = value;
    B_80800560_idflame.unk4++;
}
#endif

void idflame_entrypoint_2(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/flame/idflame_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/flame/idflame_entrypoint_4.s")
