#include "common.h"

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/db/vpl/dbvpl_entrypoint_1.s")
