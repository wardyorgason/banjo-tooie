#include "common.h"
#include "nc/ba/spline.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC[3];
    f32 unk18;
    f32 unk1C[3];
    s32 unk28;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
} SplineData;

typedef struct {
    u8 pad0[8];
    u16 unk8;
} SplineArg6;

#define SPLINE(p) ((SplineData *)(p)->cough)

void *func_800D7520(s32);
void func_801124D0(PlayerState *arg0, s32 arg1);
s32 func_80112518(PlayerState *);
void func_80112524(PlayerState *, f32[3]);
void func_80111B8C(PlayerState *, f32, f32);
s32 func_800D5424(s32);
void ml_vec3f_clear(f32 vec[3]);
void ncbaspline_entrypoint_7(PlayerState *, s32);
f32 func_800C82CC(void *, f32 *);
void func_800C7A68(void *, f32, f32 *);
f32 func_800C7B28(void *, f32, f32, s32);
void func_800F018C(f32 *, f32 *, f32 *, f32 *);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_set_length(f32 vec[3], f32 target_length);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
f32 ml_vec3f_distance(f32 a[3], f32 b[3]);
void ml_vec3f_apply_scale(f32 vec[3], f32 scale);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
f32 time_getDelta(void);
void func_801107F0(PlayerState *, f32 *);
void func_80110770(PlayerState *, f32 *);
void func_80110A68(PlayerState *, f32 *, f32 *);
void func_80110790(PlayerState *, f32 *);
s32 func_80800318_ncbaspline(PlayerState *, f32 *);
s32 func_80110840(PlayerState *);
s32 func_800F5C94(s32);
s32 func_800D542C(s32);
void func_801107B0(PlayerState *, f32 *);
void ml_vec3f_to_vec3i(s32 dst[3], f32 src[3]);
Prop *_gccubesearch_entrypoint_14(s32, s32 *);
void _gspropctrl_entrypoint_11(Prop *, f32[3]);
s32 _gspropctrl_entrypoint_13(Prop *);
s32 func_801106A0(PlayerState *);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
s32 _glsplinefind_entrypoint_3(f32 *);
f32 func_800FB1EC(void *, f32, f32 *, s32);
void func_801106A8(PlayerState *, s32);
void func_800F7E9C(s32, s32);
f32 func_800C7FD4(void *, f32, f32);
f32 mlAbsF(f32);

s32 ncbaspline_entrypoint_0() 
{
    return 0x30;
}

void *func_80800008_ncbaspline(PlayerState *arg0) {
    return func_800D7520(SPLINE(arg0)->unk0);
}

void func_8080002C_ncbaspline(arg0)
    PlayerState *arg0;
{
    SPLINE(arg0)->unk0 = -1;
    SPLINE(arg0)->unk4 = 0.0f;
    SPLINE(arg0)->unk8 = 0.0f;
    SPLINE(arg0)->unk28 = 0;
    SPLINE(arg0)->unk2C = 0;
    SPLINE(arg0)->unk2F = 0;
    SPLINE(arg0)->unk2E = SPLINE(arg0)->unk2F;
    ml_vec3f_clear(SPLINE(arg0)->unkC);
    ml_vec3f_clear(SPLINE(arg0)->unk1C);
    SPLINE(arg0)->unk18 = 0.0f;
}

void ncbaspline_entrypoint_1()
{
    func_8080002C_ncbaspline();
}

void ncbaspline_entrypoint_2(PlayerState *arg0) {
    func_801124D0(arg0, 1);
    func_80111B8C(arg0, 3.0f, 8.0f);
}

void ncbaspline_entrypoint_3()
{
    func_8080002C_ncbaspline();
}

void func_80800130_ncbaspline(PlayerState *arg0, f32 arg1[3]) {
    s32 sp1C;

    sp1C = func_80112518(arg0);
    func_801124D0(arg0, 1);
    func_80112524(arg0, arg1);
    func_801124D0(arg0, sp1C);
}

f32 func_8080017C_ncbaspline(PlayerState *arg0, void *arg1, f32 *arg2, f32 *arg3) {
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];
    f32 t;

    t = func_800C82CC(arg1, arg2);
    if (t == 0.0f || t == 1.0f) {
        func_800C7A68(arg1, t, sp40);
        if (t == 0.0f) {
            func_800C7A68(arg1, t + 0.001f, sp34);
        } else {
            func_800C7A68(arg1, t - 0.001f, sp34);
        }
        ml_getdiff_vec3f(sp28, sp34, sp40);
        ml_vec3f_set_length(sp28, 400.0f);
        ml_vec3f_sum(sp34, sp28, sp40);
        func_800F018C(sp4C, sp40, sp34, arg2);
        return ml_vec3f_distance(sp4C, arg3);
    }
    func_800C7A68(arg1, t, sp4C);
    if (t < SPLINE(arg0)->unk8) {
        return func_800C7B28(arg1, t, SPLINE(arg0)->unk8, 15);
    }
    return func_800C7B28(arg1, SPLINE(arg0)->unk8, t, 15);
}

s32 func_80800318_ncbaspline(PlayerState *arg0, f32 *arg1) {
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 dist1;
    f32 dist2;
    f32 t1;
    f32 t2;
    f32 v;
    f32 sign;
    f32 d;
    void *spl;

    spl = func_80800008_ncbaspline(arg0);
    func_80800130_ncbaspline(arg0, sp54);
    d = func_8080017C_ncbaspline(arg0, spl, sp54, arg1);
    t1 = func_800C7FD4(spl, SPLINE(arg0)->unk8, 1000.0f);
    t2 = func_800C7FD4(spl, SPLINE(arg0)->unk8, -1000.0f);
    func_800C7A68(spl, t1, sp6C);
    func_800C7A68(spl, t2, sp60);
    dist1 = ml_vec3f_distance(sp54, sp6C);
    dist2 = ml_vec3f_distance(sp54, sp60);
    v = 0.0f;
    if (3.0f < mlAbsF(dist1 - dist2)) {
        if (dist1 < dist2) {
            sign = 1.0f;
        } else {
            sign = -1.0f;
        }
        if (550.0f < d) {
            v = ml_map_f(d, 550.0f, 650.0f, 0.0f, 1500.0f) * sign;
        } else if (d < 500.0f) {
            v = ml_map_f(d, 400.0f, 500.0f, 1500.0f, 0.0f) * -sign;
        }
        if (mlAbsF(SPLINE(arg0)->unk4) < mlAbsF(v)) {
            SPLINE(arg0)->unk4 = SPLINE(arg0)->unk4 + (v - SPLINE(arg0)->unk4) * 0.08f;
        } else {
            SPLINE(arg0)->unk4 = v;
        }
        SPLINE(arg0)->unk8 = func_800C7FD4(spl, SPLINE(arg0)->unk8, SPLINE(arg0)->unk4);
        if ((0.0f < v && 1.0f == SPLINE(arg0)->unk8 && !SPLINE(arg0)->unk2F)
            || (v < 0.0f && 0.0f == SPLINE(arg0)->unk8 && !SPLINE(arg0)->unk2E)) {
            return 0;
        }
    } else {
        return 1;
    }
    if (v != 0) {
        return 1;
    }
    return 2;
}

void ncbaspline_entrypoint_4(PlayerState *arg0) {
    f32 sp5C[3];
    f32 sp50[3];
    f32 m;
    f32 sp40[3];
    f32 sp34[3];

    if (SPLINE(arg0)->unk0 == -1) {
        return;
    }
    if (SPLINE(arg0)->unk2C == 1) {
        SPLINE(arg0)->unk2C = 2;
    }
    func_801107F0(arg0, sp40);
    if (SPLINE(arg0)->unk28 == -1 || !func_80800318_ncbaspline(arg0, sp40)) {
        SPLINE(arg0)->unk28 = 0;
        return;
    }
    func_800C7A68(func_80800008_ncbaspline(arg0), SPLINE(arg0)->unk8, sp40);
    if (SPLINE(arg0)->unk18 < 1.0f) {
        m = ml_map_f(SPLINE(arg0)->unk18, 0.5f, 1.0f, 0.05f, 0.01f);
        SPLINE(arg0)->unk18 += 30.0f * time_getDelta() * m;
        if (SPLINE(arg0)->unk18 < 1.0f) {
            ml_getdiff_vec3f(sp50, sp40, SPLINE(arg0)->unkC);
            ml_vec3f_apply_scale(sp50, SPLINE(arg0)->unk18);
            ml_vec3f_sum(sp40, SPLINE(arg0)->unkC, sp50);
        }
    }
    func_80110770(arg0, sp40);
    func_80112524(arg0, sp5C);
    func_80110A68(arg0, sp34, sp5C);
    func_80110790(arg0, sp34);
}

void ncbaspline_entrypoint_5(PlayerState *arg0, s32 arg1, s32 arg2) {
    if (SPLINE(arg0)->unk28) {
        SPLINE(arg0)->unk28 = -1;
    }
}

void ncbaspline_entrypoint_6(PlayerState *arg0, SplineArg6 *arg1, s32 arg2) {
    ncbaspline_entrypoint_7(arg0, func_800D5424(arg1->unk8));
}

void ncbaspline_entrypoint_7(PlayerState *arg0, s32 arg1) {
    f32 sp4C[3];
    s32 sp40[3];
    f32 sp34[3];
    s32 id;
    s32 pad;
    Prop *prop;

    if (func_800F5C94(func_80110840(arg0)) == 4) {
        return;
    }
    id = func_800D542C(arg1);
    if (id == SPLINE(arg0)->unk28) {
        return;
    }
    if (SPLINE(arg0)->unk28 == -1) {
        return;
    }
    func_801107B0(arg0, sp4C);
    ml_vec3f_to_vec3i(sp40, sp4C);
    prop = _gccubesearch_entrypoint_14(id, sp40);
    if (prop == NULL) {
        return;
    }
    _gspropctrl_entrypoint_11(prop, sp4C);
    switch (_gspropctrl_entrypoint_13(prop)) {
    case 1:
        SPLINE(arg0)->unk2E = 1;
        SPLINE(arg0)->unk2F = 0;
        break;
    case 2:
        SPLINE(arg0)->unk2E = 0;
        SPLINE(arg0)->unk2F = 1;
        break;
    case 3:
        SPLINE(arg0)->unk2E = 1;
        SPLINE(arg0)->unk2F = 1;
        break;
    default:
        SPLINE(arg0)->unk2E = 0;
        SPLINE(arg0)->unk2F = 0;
        break;
    }
    SPLINE(arg0)->unk2D = func_801106A0(arg0);
    func_801107F0(arg0, sp34);
    ml_vec3f_copy(SPLINE(arg0)->unkC, sp34);
    SPLINE(arg0)->unk18 = 0.0f;
    SPLINE(arg0)->unk28 = id;
    SPLINE(arg0)->unk0 = _glsplinefind_entrypoint_3(sp4C);
    SPLINE(arg0)->unk8 = func_800C82CC(func_80800008_ncbaspline(arg0), sp34);
    SPLINE(arg0)->unk8 = func_800FB1EC(func_80800008_ncbaspline(arg0), SPLINE(arg0)->unk8, sp34, 0x20020);
    SPLINE(arg0)->unk2C = 1;
    func_800C7A68(func_80800008_ncbaspline(arg0), SPLINE(arg0)->unk8, SPLINE(arg0)->unk1C);
    if (func_80800318_ncbaspline(arg0, SPLINE(arg0)->unk1C) == 1) {
        func_801106A8(arg0, 0xE);
        func_800F7E9C(func_80110840(arg0), 1);
    } else {
        SPLINE(arg0)->unk28 = 0;
    }
}

s32 ncbaspline_entrypoint_8(PlayerState* self)
{
    return *(s32*)(*(s32*)((u8*)self + 0x44) + 0x28) < 1;
}
