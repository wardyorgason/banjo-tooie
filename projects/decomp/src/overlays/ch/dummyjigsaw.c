#include "common.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1EDCA30.h"

extern void _fxtwinkle_entrypoint_2(f32*, s32);

void func_80800000_chdummyjigsaw(Actor* arg0)
{
    f32 sp5C[3];
    s32 i;

    if (arg0->unk7C_12)
    {
        for (i = 0; i < 4; i++)
        {
            if (rand_f() < 0.015f)
            {
                func_80103DFC(arg0, sp5C);
                ml_translateAngleDist_3D(sp5C, rand_fBounded(0.0f, 360.0f), rand_fBounded(0.0f, 360.0f), 40.0f);
                _fxtwinkle_entrypoint_2(sp5C, 0x9E2);
            }
        }
    }
    arg0->rotation[1] += time_getDelta() * 230.0f;
    arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1]);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dummyjigsaw/func_80800128_chdummyjigsaw.s")
#else
// NONMATCHING: result in v1 vs v0, sw a2 hoisted before the bne delay slot, return path merged
s32 func_80800128_chdummyjigsaw(Actor* arg0, s32 arg1, u32 arg2)
{
    s32 ret = 0;

    if (arg1 == 0x3E)
    {
        if (arg0->unk64_20)
        {
            func_800FFA88(arg0->unk0);
            ret = 1;
        }
    }
    return ret;
}
#endif

extern ActorData D_80800190_chdummyjigsaw;
ActorData* chdummyjigsaw_entrypoint_0()
{
    return &D_80800190_chdummyjigsaw;
}
