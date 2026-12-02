#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/crc/func_80800000_glcrc.s")

s32 glcrc_entrypoint_0(u8 *, s32);
s32 glcrc_entrypoint_1(u8 *, s32);

s32 glcrc_entrypoint_0(u8 *arg0, s32 arg1)
{
    u32 *p;

    p = (u32 *)(arg0 + arg1 - 8);
    func_80800000_glcrc(arg0, (u8 *)p, p);
    return *p;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/crc/glcrc_entrypoint_1.s")

