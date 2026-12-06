#include "common.h"
#include "fx/splash.h"
#include "fx/ripple.h"
#include "core2/1E8F430.h"
#include "core2/1E93440.h"

extern s32 D_80800130_fxsplash[];
extern s32 D_80800144_fxsplash[];

void _fxsplash_entrypoint_0(s32, s32);
s32 fxsplash_entrypoint_2(f32 *arg0, f32 arg1);

void fxsplash_entrypoint_0(s32 arg0, s32 arg1)
{
    _fxripple_entrypoint_0(0, arg1);
}

void fxsplash_entrypoint_1(f32 *arg0)
{
    func_800BABB8(fxsplash_entrypoint_2(arg0, 20.0f), 0, 0, 1.0f, D_80800130_fxsplash);
}

s32 fxsplash_entrypoint_2(f32 *arg0, f32 arg1)
{
    s32 temp_v0;

    temp_v0 = func_800B5BE4(1);
    func_800BA6B0(temp_v0, -arg1, 0, -arg1, arg1, 0, arg1);
    func_800BA4D0(temp_v0, (s16)arg0[1]);
    func_800BA544(temp_v0, &_fxsplash_entrypoint_0);
    return func_800BABB8(temp_v0, arg0, 0, 1.0f, D_80800144_fxsplash);
}
