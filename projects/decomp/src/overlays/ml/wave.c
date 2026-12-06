#include "common.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1ECA640.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
} MlWave;

f32 mlwave_entrypoint_4(MlWave *arg0, f32 arg1, f32 arg2, f32 arg3);
f32 mlwave_entrypoint_6(MlWave *arg0);
s32 mlwave_entrypoint_8(MlWave *arg0, f32 arg1);

void mlwave_entrypoint_0(MlWave *arg0, f32 arg1, f32 arg2)
{
    arg0->unkC = arg2;
    arg0->unk10 = arg2;
    arg0->unk14 = 100.0f;
    arg0->unk8 = arg1;
    arg0->unk0 = 0.0f;
    if (arg1 != 0) {
        arg0->unk4 = 6.2831855f / arg1;
    } else {
        arg0->unk4 = 0.0f;
    }
    arg0->unk18 = 0.0f;
}

void mlwave_entrypoint_1(MlWave *arg0)
{
    f32 dt;

    dt = time_getDelta();
    arg0->unk18 = mlwave_entrypoint_6(arg0);
    arg0->unkC = func_800F15F8(arg0->unkC, arg0->unk10, arg0->unk14 * dt);
    arg0->unk0 = arg0->unk0 + arg0->unkC * dt;
}

void mlwave_entrypoint_2(MlWave *arg0, f32 arg1, f32 arg2)
{
    f32 r;

    r = rand_fBounded(arg1, arg2);
    arg0->unk0 = arg0->unk8 * r;
    arg0->unk18 = mlwave_entrypoint_6(arg0);
}

void mlwave_entrypoint_3(MlWave *arg0, f32 arg1, f32 arg2)
{
    arg0->unk10 = arg1;
    arg0->unk14 = arg2;
}

f32 mlwave_entrypoint_4(MlWave *arg0, f32 arg1, f32 arg2, f32 arg3)
{
    return ml_map_f(func_8001395C(arg0->unk4 * (arg1 - arg0->unk0)), -1.0f, 1.0f, arg2, arg3);
}

f32 mlwave_entrypoint_5(MlWave *arg0, f32 arg1, f32 arg2)
{
    return mlwave_entrypoint_4(arg0, 0.0f, arg1, arg2);
}

f32 mlwave_entrypoint_6(MlWave *arg0)
{
    return ml_map_f(ml_remainder_f(arg0->unk0, arg0->unk8), 0.0f, (arg0->unk0 < 0) ? -arg0->unk8 : arg0->unk8, 0.0f, 1.0f);
}

void mlwave_entrypoint_7(MlWave *arg0, f32 arg1)
{
    arg0->unk18 = arg1;
    arg0->unk0 = arg0->unk8 * arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ml/wave/mlwave_entrypoint_8.s")
#else
// NONMATCHING: the && results land in $v0 where the original uses $a0 (and one extra move v0,a0),
// bc1f+nop where the original has bc1fl+move in the delay slot, and the saved a value uses sp+28 vs sp+24
s32 mlwave_entrypoint_8(MlWave *arg0, f32 arg1)
{
    f32 a;
    f32 b;

    a = arg0->unk18;
    b = mlwave_entrypoint_6(arg0);
    if (0.0f < arg0->unkC) {
        if (a < b) {
            return (a <= arg1) && (arg1 < b);
        }
        return (a <= arg1) || (arg1 < b);
    } else {
        if (b < a) {
            return (arg1 <= a) && (b < arg1);
        }
        return (arg1 <= a) || (b < arg1);
    }
}
#endif

s32 mlwave_entrypoint_9(MlWave *arg0, f32 *arg1)
{
    for (; *arg1 != -1.0f; arg1++) {
        if (mlwave_entrypoint_8(arg0, *arg1)) {
            return TRUE;
        }
    }
    return FALSE;
}
