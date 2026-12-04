#include "common.h"

s32 gldialog_entrypoint_0(void)
{
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/dialog/gldialog_entrypoint_1.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/dialog/gldialog_entrypoint_2.s")
#else
// NONMATCHING: +0x20 kept in the addiu %lo addend (addiu 32 / sw 0,0(v0)) vs folded into the store offsets
extern u32 D_801275E0[];

void gldialog_entrypoint_2(void) {
    u32 *p = D_801275E0 + 8;

    p[0] = 0;
    p[1] = -1;
}
#endif

void gldialog_entrypoint_3(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/dialog/gldialog_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/dialog/gldialog_entrypoint_5.s")
