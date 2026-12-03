#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/id/glid_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/id/glid_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/id/glid_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/id/glid_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/id/glid_entrypoint_4.s")

void glid_entrypoint_5(void *arg0, s32 arg1) {
    *(s32 *)((u8 *)arg0 + 0x14) = arg1;
}

void glid_entrypoint_6(void *arg0, s32 arg1) {
    *(s32 *)((u8 *)arg0 + 0x18) = arg1;
}
