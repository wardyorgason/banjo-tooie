#include "common.h"

s32 sccustom_banjo_entrypoint_2(s32);
s32 _scinfobar_entrypoint_20(s32);
f32 _scinfobar_entrypoint_18(s32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/custom_banjo/sccustom_banjo_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/custom_banjo/sccustom_banjo_entrypoint_1.s")

s32 sccustom_banjo_entrypoint_2(s32 arg0)
{
    s32 idx;
    f32 scale;
    f32 w;

    idx = _scinfobar_entrypoint_20(arg0) - 1;
    scale = _scinfobar_entrypoint_18(arg0);
    w = (f32)(idx * 20 + 40);
    return (s32)(w * scale);
}

s32 func_800CF6D0(s32);

s32 sccustom_banjo_entrypoint_3(s32 arg0)
{
    s32 idx;
    f32 scale;
    f32 w;

    idx = func_800CF6D0(arg0) - 1;
    scale = _scinfobar_entrypoint_18(arg0);
    w = (f32)(idx * 20 + 40);
    return (s32)(w * scale);
}
