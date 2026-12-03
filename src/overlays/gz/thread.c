#include "common.h"

extern u8* D_80800380_gzthread[];

void gzthread_entrypoint_0(s32 arg0, u8* arg1)
{
    u8* src = D_80800380_gzthread[arg0];

    while ((*arg1++ = *src++) != 0)
        ;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002B0_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002B4_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002BC_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002C4_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002D0_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002D8_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002E4_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002EC_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002F0_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002F8_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/gzthread_entrypoint_1.s")
