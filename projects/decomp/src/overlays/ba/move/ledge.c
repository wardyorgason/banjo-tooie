#include "ba/move/ledge.h"

s32 bamoveledge_entrypoint_0() 
{
    return 0x4;
}

void bamoveledge_entrypoint_1(s32 arg0) {}

void bamoveledge_entrypoint_2(s32 arg0) {}

#include "ba/physics.h"
#include "core2/1EB2840.h"

void ml_vec3f_apply_scale(f32 vec[3], f32 scale);
void ml_vec3f_add(f32[3], f32[3]);

void bamoveledge_entrypoint_3(PlayerState *arg0) {
    f32 sp2C[3];
    f32 sp20[3];

    func_8009BC08(arg0, sp20);
    func_8009BB24(arg0, sp2C);
    ml_vec3f_apply_scale(sp2C, time_getDelta());
    ml_vec3f_add(sp20, sp2C);
    func_8009B98C(arg0, sp20);
}
