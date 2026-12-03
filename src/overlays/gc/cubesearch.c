#include "gc/cubesearch.h"

s32 func_80800590_gccubesearch(f32*, s32, s32, f32 (*)(f32*, f32*));
s32 gccubesearch_entrypoint_7(s32*, s32*, s32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_3.s")

s32 func_80800160_gccubesearch(s32 arg0, s32 arg1, s32 arg2)
{
    return (arg0 * arg0) + (arg1 * arg1) + (arg2 * arg2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_4.s")

void gccubesearch_entrypoint_5(s32 arg0, s32 arg1)
{
    gccubesearch_entrypoint_4(arg0, arg1, 0);
}

void gccubesearch_entrypoint_6(s32 arg0,s32 arg1)
{
    gccubesearch_entrypoint_4(arg0,arg1,0x1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_7.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_8.s")

s32 gccubesearch_entrypoint_9(s32 arg0, s32 arg1, s32 arg2)
{
    s32 sp18[2];

    sp18[0] = arg0;
    sp18[1] = -1;
    return gccubesearch_entrypoint_7(sp18, arg1, arg2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_10.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_11.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/func_80800590_gccubesearch.s")

s32 gccubesearch_entrypoint_12(f32* arg0, s32 arg1, s32 arg2)
{
    return func_80800590_gccubesearch(arg0, arg1, arg2, ml_vec3f_distance_sq);
}

s32 gccubesearch_entrypoint_13(f32* arg0, s32 arg1, s32 arg2)
{
    return func_80800590_gccubesearch(arg0, arg1, arg2, func_800EFC7C);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_14.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_15.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_16.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_17.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubesearch/gccubesearch_entrypoint_18.s")
