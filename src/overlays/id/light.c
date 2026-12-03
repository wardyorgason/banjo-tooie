#include "common.h"
#include "gl/id.h"

f32 rand2_fBounded(f32, f32);
void _idlight_entrypoint_0();

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/light/idlight_entrypoint_0.s")

void idlight_entrypoint_1(s32 arg0) 
{
}
void idlight_entrypoint_2(f32 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    *arg0 = 1.0f;
}

void idlight_entrypoint_3(f32 *arg0, s32 arg1, s32 arg2)
{
    *arg0 += rand2_fBounded(-0.04f, 0.04f);
    *arg0 = (1.0f < *arg0) ? 1.0f : *arg0;
    *arg0 = (*arg0 < 0.8f) ? 0.8f : *arg0;
    _glid_entrypoint_0(arg1, arg2, _idlight_entrypoint_0, (Unk80132ED0 *)arg0);
}
