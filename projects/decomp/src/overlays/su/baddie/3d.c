#include "common.h"
#include "core2/1E97EF0.h"
#include "core2/1EC8070.h"

s32 subaddie3d_entrypoint_0(f32 *arg0, f32 arg1, f32 arg2, f32 *arg3) {
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_vec3f_copy(sp28, arg0);
    sp28[1] += arg1;
    ml_vec3f_copy(sp1C, arg0);
    sp1C[1] += arg2;
    if (func_800BEF00(sp28, sp1C, sp34, 0x20020)) {
        *arg3 = sp1C[1];
        return 1;
    }
    return 0;
}

s32 subaddie3d_entrypoint_1(f32 *arg0, f32 arg1, f32 arg2, f32 *arg3) {
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_vec3f_copy(sp28, arg0);
    sp28[1] += arg1;
    ml_vec3f_copy(sp1C, arg0);
    sp1C[1] += arg2;
    if (func_800BEF00(sp28, sp1C, sp34, 0x1F00)) {
        *arg3 = sp1C[1];
        return 1;
    }
    return 0;
}
