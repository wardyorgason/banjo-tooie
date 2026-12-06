#include "fx/sparkle.h"

extern s32* D_808003AC_fxsparkle[];

void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void fxsparkle_entrypoint_1(f32* arg0, u32 arg1);

void fxsparkle_entrypoint_0(s16 arg0[3], u32 arg1)
{
    f32 sp1C[3];

    ml_vec3s_to_vec3f(sp1C, arg0);
    fxsparkle_entrypoint_1(sp1C, arg1);
}

void fxsparkle_entrypoint_1(f32* arg0, u32 arg1)
{
    s32 temp_v0;

    temp_v0 = _fxspgold_entrypoint_2();
    if (D_808003AC_fxsparkle[arg1] != NULL) {
        func_800BABB8(temp_v0, arg0, NULL, 1.0f, D_808003AC_fxsparkle[arg1]);
    }
}

void fxsparkle_entrypoint_2()
{
    _fxspgold_entrypoint_0();
}

void fxsparkle_entrypoint_3()
{
    _fxspgold_entrypoint_1();
}
