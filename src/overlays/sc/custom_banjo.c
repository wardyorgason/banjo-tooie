#include "common.h"

s32 sccustom_banjo_entrypoint_2(s32);
s32 _scinfobar_entrypoint_20(s32);
s32 _scinfobar_entrypoint_19(s32);
s32 _scinfobar_entrypoint_14(s32);
s32 _scinfobar_entrypoint_11(s32);
f32 _scinfobar_entrypoint_18(s32);
void* asset_load(s32);
void func_800E257C(s32);
void func_800E253C(f32);
void draw_2D_Image(GraphicsBuffers*, void*, s32, s32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/custom_banjo/sccustom_banjo_entrypoint_0.s")
#else
// NONMATCHING: registers, instruction order, stack slot (sp+0x58 vs 0x60) and branch-likely differ; same operations
void sccustom_banjo_entrypoint_0(GraphicsBuffers* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    void* img;
    s32 color;
    f32 scale;
    s32 total;
    s32 count;
    s32 mode;
    s32 alpha;
    s32 w;
    s32 i;
    s32 y;
    s32 x;
    u32 a;
    s32 forty;
    s32 pos[2];

    img = asset_load(0xB4D);
    color = _scinfobar_entrypoint_11(arg1);
    scale = _scinfobar_entrypoint_18(arg1);
    total = _scinfobar_entrypoint_19(arg1);
    count = _scinfobar_entrypoint_20(arg1);
    mode = _scinfobar_entrypoint_14(arg1);
    forty = 40;
    i = count - 1;
    y = i * 20 + 40;
    alpha = 0x100;
    w = (s32)((f32)forty * scale);
    if (color < w)
    {
        alpha = (s32)((1.0f - (f32)(w - color) / (f32)w) * 256.0f);
    }
    for (; i >= 0; i--)
    {
        x = (s32)((f32)y * scale);
        if (color < x)
        {
            x = color;
        }
        switch (mode)
        {
        case 1:
            a = (total == i + 1) ? 0xFF : 0x78;
            break;
        case 2:
            a = 0x78;
            break;
        default:
            a = (i < total) ? 0xFF : 0x78;
            break;
        }
        func_800E257C((s32)(a * alpha) >> 8);
        func_800E253C(scale);
        pos[0] = (arg2 + x) * 4;
        pos[1] = arg3 * 4;
        draw_2D_Image(arg0, img, 0, pos);
        y -= 20;
    }
}
#endif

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
