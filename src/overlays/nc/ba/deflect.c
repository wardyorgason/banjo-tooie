#include "common.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"

#define SQ(x) ((x) * (x))

f32 sqrtf(f32);
void func_80111094(s32, f32 *);
void func_801110C4(s32, f32 *);

void ncbadeflect_entrypoint_0(s32, f32 *, f32, f32, f32, f32);
void ncbadeflect_entrypoint_1(s32, f32 *, f32, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/deflect/ncbadeflect_entrypoint_0.s")
#else
// NONMATCHING: frame 8 bytes small; sq-term load order; final add operand order
void ncbadeflect_entrypoint_0(s32 arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 sp48;
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20;
    f32 dist;

    func_80111094(arg0, sp38);
    if (sp38[1] + 40.0f < arg1[1] + arg3) {
        return;
    }
    if (arg1[1] + arg2 < sp38[1] - 40.0f) {
        return;
    }
    ml_vec3f_assign_value(sp2C, sp38[0] - arg1[0], 0.0f, sp38[2] - arg1[2]);
    sp20 = arg4 + 80.0f;
    dist = SQ(sp2C[2]) + (SQ(sp2C[0]) + SQ(sp2C[1]));
    if (sp20 * sp20 < dist) {
        return;
    }
    dist = sqrtf(dist);
    sp48 = ml_min_f(time_getDelta() * arg5, sp20 - dist);
    if (dist == 0.0f) {
        ml_vec3f_assign_value(sp2C, rand_f(), 0.0f, rand_f());
    }
    ml_vec3f_set_length(sp2C, sp48);
    ml_vec3f_add(sp38, sp2C);
    func_801110C4(arg0, sp38);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/deflect/ncbadeflect_entrypoint_1.s")
#else
// NONMATCHING: frame 8 bytes small; three sq-term load order; one add operand order
void ncbadeflect_entrypoint_1(s32 arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 sp58;
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp2C;
    f32 sp24;
    f32 temp_f20;

    ml_vec3f_assign_value(sp34, arg1[0], arg1[1] + arg2, arg1[2]);
    func_80111094(arg0, sp4C);
    ml_getdiff_vec3f(sp40, sp4C, sp34);
    sp24 = arg3 + 80.0f;
    temp_f20 = SQ(sp40[2]) + (SQ(sp40[0]) + SQ(sp40[1]));
    if (sp24 * sp24 < temp_f20) {
        return;
    }
    temp_f20 = sqrtf(temp_f20);
    sp58 = ml_min_f(time_getDelta() * arg4, sp24 - temp_f20);
    if (temp_f20 == 0.0f) {
        temp_f20 = rand_f();
        sp2C = rand_f();
        ml_vec3f_assign_value(sp40, temp_f20, sp2C, rand_f());
    }
    ml_vec3f_set_length(sp40, sp58);
    ml_vec3f_add(sp4C, sp40);
    func_801110C4(arg0, sp4C);
}
#endif
