#include "common.h"
#include "core2/1ECBB80.h"

void func_80800000_dbshift(f32* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4)
{
    f32 sp24;
    f32 sp1C[2];

    sp24 = func_800F2290(arg1, arg3);
    func_800F2388(sp1C, arg2, arg0);
    arg4[0] = func_800F2290(sp1C, arg3) / sp24;
    arg4[1] = func_800F2290(sp1C, arg1) / sp24;
}

s32 dbshift_entrypoint_0(void* arg0)
{
    return *(s32*)arg0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/db/shift/dbshift_entrypoint_1.s")
