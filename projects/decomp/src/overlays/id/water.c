#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    f32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 pad12;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} IdWater;

void _idwater_entrypoint_0();
void _glid_entrypoint_2(s32, s32, void *, IdWater *);
f32 time_getDelta(void);
f32 rand2_fBounded(f32, f32);
f32 func_800138D0(f32);
f32 func_80013970(f32);

void idwater_entrypoint_0(s32 arg0, s16 *arg1, s16 *arg2, s16 *arg3)
{
    arg2[1] = arg3[8] + arg1[1];
    arg2[4] = arg1[4] + arg3[0];
    arg2[5] = arg1[5] + arg3[1];
}

s16 idwater_entrypoint_1(IdWater *arg0)
{
    return arg0->unk10;
}

void idwater_entrypoint_2(s32 arg0) 
{
}
void idwater_entrypoint_3(IdWater *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    arg0->unk0 = 0;
    arg0->unk2 = 0;
    arg0->unk4 = rand2_fBounded(0.0f, 1.0f);
    arg0->unk8 = arg1;
    arg0->unkC = 0;
    arg0->unkE = 0;
    arg0->unk10 = 0;
    arg0->unk14 = 0.0f;
    arg0->unk18 = 0.0f;
    arg0->unk1C = 0.0f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/water/idwater_entrypoint_4.s")
#else
// NONMATCHING: frame 0x30 vs 0x38 and float evaluation/interleave order differ; same calls, constants and arithmetic
void idwater_entrypoint_4(IdWater *arg0, s32 arg1, s32 arg2)
{
    f32 delta;
    f32 sp20;
    f32 sp28;
    f32 sp2C;
    f32 off;
    f32 s;

    delta = time_getDelta();
    arg0->unk4 += delta;

    sp20 = func_800138D0(arg0->unk4 * 0.2f * 180.0f);
    sp28 = (func_80013970(arg0->unk4 * 0.08f * 180.0f) * 100.0f + sp20 * 150.0f) * 0.8f;

    sp20 = func_80013970(arg0->unk4 * 0.5f * 180.0f);
    sp2C = (func_800138D0(arg0->unk4 * 0.22f * 180.0f) * 100.0f + sp20 * 50.0f) * 0.8f;

    if (sp28 >= 0.0f) {
        arg0->unk0 = sp28 + 0.5f;
    } else {
        arg0->unk0 = sp28 - 0.5f;
    }
    if (sp2C >= 0.0f) {
        arg0->unk2 = sp2C + 0.5f;
    } else {
        arg0->unk2 = sp2C - 0.5f;
    }

    sp20 = func_800138D0(arg0->unk4 * 0.5f * 180.0f);
    s = func_80013970(arg0->unk4 * 0.11f * 180.0f);
    off = arg0->unk8 * 0.75f * sp20 + arg0->unk8 * 0.25f * s;

    if (arg0->unk14 < arg0->unk1C) {
        arg0->unk18 = arg0->unk14;
        arg0->unk14 += delta;
        if (arg0->unk1C < arg0->unk14) {
            arg0->unk14 = arg0->unk1C;
        }
    }

    if (arg0->unk14 < arg0->unk1C) {
        s = (f32)arg0->unkC + (arg0->unk14 / arg0->unk1C) * (f32)(arg0->unkE - arg0->unkC);
    } else {
        s = (f32)arg0->unkE;
    }
    s += off;

    if (s >= 0.0f) {
        arg0->unk10 = s + 0.5f;
    } else {
        arg0->unk10 = s - 0.5f;
    }

    _glid_entrypoint_2(arg1, arg2, _idwater_entrypoint_0, arg0);
}
#endif
