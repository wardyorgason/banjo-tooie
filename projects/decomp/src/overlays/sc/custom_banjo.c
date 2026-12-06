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

s32 func_800CF6D0();
s32 func_800CF6B0(void);
void func_800E24F8(s32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/custom_banjo/sccustom_banjo_entrypoint_1.s")
#else
// NONMATCHING: registers, stack slot for pos[] and 40.0f materialisation differ; same operations
void sccustom_banjo_entrypoint_1(GraphicsBuffers* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    void* img;
    s32 color;
    f32 scale;
    s32 total;
    s32 count;
    s32 n;
    s32 fade;
    s32 w;
    s32 alpha;
    s32 i;
    s32 y;
    s32 x;
    s32 x4;
    s32 pos[2];

    img = asset_load(0x9DA);
    color = _scinfobar_entrypoint_11(arg1);
    scale = _scinfobar_entrypoint_18(arg1);
    n = func_800CF6B0();
    count = func_800CF6D0();
    total = n * 20 + 40;
    x4 = arg2 * 4;
    fade = 0x100;
    w = (s32)(40.0f * scale);
    if (color < w)
    {
        fade = (s32)((1.0f - (f32)(w - color) / (f32)w) * 256.0f);
    }
    for (i = count - 1; i >= 0; i--)
    {
        y = i * 20 + 40;
        x = (s32)((f32)y * scale);
        if (color < x)
        {
            x = color;
        }
        if (y < total)
        {
            func_800E24F8(0x80, 0x80, 0xFF);
            alpha = 0xFF;
        }
        else
        {
            alpha = 0x78;
        }
        func_800E257C((s32)(alpha * fade) >> 8);
        func_800E253C(scale);
        pos[0] = x4;
        pos[1] = (arg3 + x) * 4;
        draw_2D_Image(arg0, img, 0, pos);
    }
}
#endif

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
