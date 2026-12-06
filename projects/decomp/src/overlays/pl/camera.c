#include "common.h"

s32 func_800F5EF8(s32);
s32 func_80110014(s32);
void func_8010FDEC(s32, s32);
void func_801106A0(s32);
void func_801106A8(s32, s32);
void func_80110720(s32, s32);
void func_80110770(s32, s32);
void func_80110790(s32, s32);
void func_8010FDA8(s32, s32, s32);
void func_801108A0(s32);
void func_80110928(s32);
void func_8010FD88(s32);
void func_801110EC(s32, s32, s32);
void func_80110848(s32, s32, s32);
void _ncbadeflect_entrypoint_0(s32, s32, s32, s32, f32, f32);
void _ncbadeflect_entrypoint_1(s32, s32, s32, s32, f32);
s32 character_getPlayerStateBounded(s32);
s32 func_800A3404(s32);
s32 func_800F693C(s32);
s32 func_800EA068(s32);
void _bsfirstp_entrypoint_2(s32);
s32 _gccubesearch_entrypoint_6(s32 *, f32 *);
void _gspropctrl_entrypoint_11(s32, f32 *);
f32 ml_vec3f_distance_sq(f32 a[3], f32 b[3]);
f32 ml_vec3f_dot_product(f32 a[3], f32 b[3]);
void character_getCoords(s32, f32[3]);
void func_801107F0(s32, f32 *);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void func_800A516C(f32[3], f32[3], f32[3]);
void func_8010FE14(s32, f32 *, f32 *);
s32 func_80800300_plcamera(f32 *arg0, f32 *arg1);

extern s32 D_80800510_plcamera[];

void plcamera_entrypoint_0(s32 arg0) {
    s32 sp1C = func_800F5EF8(arg0);

    func_801108A0(func_80110014(sp1C));
    func_8010FD88(sp1C);
}

s32 plcamera_entrypoint_1(s32 arg0) {
    s32 ps;

    ps = character_getPlayerStateBounded(arg0);
    if (!ps) {
        return 0;
    }
    if (func_800A3404(ps) && func_800F693C(arg0) && func_800EA068(8)) {
        _bsfirstp_entrypoint_2(ps);
        return 1;
    }
    if (func_800A3404(ps)) {
        return 1;
    }
    return 0;
}

void plcamera_entrypoint_2(s32 arg0, s32 arg1) {
    func_801106A8(func_80110014(func_800F5EF8(arg0)), arg1);
}

void plcamera_entrypoint_3(s32 arg0, s32 arg1) {
    func_80110720(func_80110014(func_800F5EF8(arg0)), arg1);
}

void plcamera_entrypoint_4(s32 arg0, s32 arg1) {
    func_80110770(func_80110014(func_800F5EF8(arg0)), arg1);
}

void plcamera_entrypoint_5(s32 arg0, s32 arg1) {
    func_80110790(func_80110014(func_800F5EF8(arg0)), arg1);
}

void plcamera_entrypoint_6(s32 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    s32 v;

    if ((v = func_800F5EF8(arg0)) && (v = func_80110014(v))) {
        _ncbadeflect_entrypoint_0(v, arg1, arg2, arg3, arg4, 1000.0f);
    }
}

void plcamera_entrypoint_7(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 v;

    if ((v = func_800F5EF8(arg0)) && (v = func_80110014(v))) {
        _ncbadeflect_entrypoint_1(v, arg1, arg2, arg3, 1000.0f);
    }
}

void plcamera_entrypoint_8(s32 arg0) {
    s32 sp1C = func_800F5EF8(arg0);

    func_80110928(func_80110014(sp1C));
    func_8010FD88(sp1C);
}

void plcamera_entrypoint_9(s32 arg0, s32 arg1, s32 arg2) {
    func_801110EC(func_80110014(func_800F5EF8(arg0)), arg1, arg2);
}

void plcamera_entrypoint_10(s32 arg0) {
    func_801106A0(func_80110014(func_800F5EF8(arg0)));
}

s32 func_80800300_plcamera(f32 *arg0, f32 *arg1) {
    s32 v;

    v = _gccubesearch_entrypoint_6(D_80800510_plcamera, arg0);
    if (!v) {
        return 0;
    }
    _gspropctrl_entrypoint_11(v, arg1);
    return ml_vec3f_distance_sq(arg0, arg1) < 4000000.0f;
}

void plcamera_entrypoint_11(s32 arg0, f32 *arg1) {
    s32 sp5C;
    s32 sp58;
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];
    f32 sp24;
    f32 sp18[3];

    sp5C = func_800F5EF8(arg0);
    sp58 = func_80110014(sp5C);
    character_getCoords(arg0, sp40);
    func_801107F0(sp58, sp4C);
    ml_getdiff_vec3f(sp34, sp4C, sp40);
    ml_getdiff_vec3f(sp28, arg1, sp40);
    sp24 = ml_vec3f_dot_product(sp34, sp28);
    func_80110720(sp58, 0);
    if (sp24 > 0.0f) {
        if (func_80800300_plcamera(sp40, sp4C)) {
            func_800A516C(sp18, arg1, sp4C);
            sp18[0] += 10.0f;
            func_8010FE14(sp5C, sp4C, sp18);
        }
    }
}

void plcamera_entrypoint_12(s32 arg0, s32 arg1, s32 arg2) {
    func_8010FDA8(func_800F5EF8(arg0), arg1, arg2);
}

void plcamera_entrypoint_13(s32 arg0, s32 arg1) {
    func_8010FDEC(func_800F5EF8(arg0), arg1);
}

void plcamera_entrypoint_14(s32 arg0, s32 arg1, s32 arg2) {
    func_80110848(func_80110014(func_800F5EF8(arg0)), arg1, arg2);
}
