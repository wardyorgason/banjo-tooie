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
void _glid_entrypoint_2(s32, s32);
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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/water/idwater_entrypoint_4.s")
