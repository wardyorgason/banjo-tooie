#include "common.h"
#include "core2/1ECE0B0.h"
#include "core2/1E77A20.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/radar/func_80800000_scradar.s")

void func_8080074C_scradar(void* arg0, u8 arg1, u8 arg2, u8 arg3)
{
    ((u8*)arg0)[0] = arg1;
    ((u8*)arg0)[1] = arg2;
    ((u8*)arg0)[2] = arg3;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/radar/func_80800768_scradar.s")
#else
// NONMATCHING: bnel vs beq for the transform==6 test and the order of the li constants
s32 func_80800768_scradar(s32 arg0)
{
    s32 t;

    t = character_getTransform(arg0);
    if (t == 6) {
        return 4;
    }
    if (t == 12) {
        return 3;
    }
    if (func_8009E674(character_getPlayerState(arg0), 0x20)) {
        return 2;
    }
    return 1;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/radar/func_808007D4_scradar.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/radar/scradar_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/radar/scradar_entrypoint_1.s")
