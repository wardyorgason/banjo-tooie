#include "common.h"

s32 func_800F6438(u32);
void func_800F82D4(s32, s32);
void func_800F8300(s32, s32, f32*);
void func_800F608C(s32, s32);
s32 func_800F5EF8(s32);
void _ncfixposrot_entrypoint_8(s32, s32);
s32 _sueggmisc_entrypoint_0(void *);
s32 _suegg_entrypoint_7(void *);
u32 character_getActiveIndex(void);
void ml_vec3f_clear(f32 vec[3]);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
void func_800F8294(s32, f32*);
void func_800F832C(s32, f32*);
void _plcamera_entrypoint_8(s32);
void character_getCoords(s32, f32[3]);
f32 func_800EFC7C(f32*, f32*);
f32 func_800F1DF4(f32[3], f32[3]);
f32 sqrtf(f32);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void func_800F8418(s32, f32*);

typedef struct {
    s16 unk0[3];
    u8 pad6[6];
    u32 unkC_31 : 9;
    u32 unkC_22 : 23;
} SuMultiCube;

SuMultiCube *_gccubesearch_entrypoint_14(s32, s32);

typedef struct {
    u8 pad0[0x1A];
    u16 unk1A_15 : 11;
    u16 unk1A_4 : 5;
    u8 pad1C[8];
    u32 unk24_31 : 10;
    u32 unk24_21 : 22;
} SuMultiUnk;

void subaddiemulti_entrypoint_0(s32 arg0) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (func_800F6438(i)) {
            func_800F82D4(i, 2);
            if (arg0) {
                func_800F608C(i, arg0);
            }
        }
    }
}

void subaddiemulti_entrypoint_1(s32 arg0, f32 *arg1) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (func_800F6438(i)) {
            func_800F8300(i, 2, arg1);
            if (arg0) {
                func_800F608C(i, arg0);
            }
        }
    }
}

void subaddiemulti_entrypoint_2(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (func_800F6438(i)) {
            func_800F82D4(i, 0);
        }
    }
}

void subaddiemulti_entrypoint_3(s32 arg0) {
    s32 i;
    SuMultiCube *cube;
    f32 sp3C[3];
    f32 sp30[3];

    ml_vec3f_clear(sp30);
    for (i = 0; i < 8; i++, arg0++) {
        if (func_800F6438(i)) {
            cube = _gccubesearch_entrypoint_14(arg0, 0);
            ml_vec3s_to_vec3f(sp3C, cube->unk0);
            sp30[1] = cube->unkC_31;
            func_800F8294(i, sp3C);
            func_800F832C(i, sp30);
            _plcamera_entrypoint_8(i);
        }
    }
}

void subaddiemulti_entrypoint_4(s32 arg0) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (func_800F6438(i)) {
            _ncfixposrot_entrypoint_8(func_800F5EF8(i), arg0);
        }
    }
}

s32 subaddiemulti_entrypoint_5(SuMultiUnk *arg0) {
    if (_sueggmisc_entrypoint_0(arg0)) {
        return _suegg_entrypoint_7(arg0);
    }
    if (arg0->unk24_31 == 0) {
        return arg0->unk1A_15;
    }
    return character_getActiveIndex();
}

void subaddiemulti_entrypoint_6(f32 *arg0, f32 arg1) {
    s32 i;
    f32 sp50[3];
    f32 y;
    f32 yaw;

    for (i = 0; i < 8; i++) {
        if (func_800F6438(i)) {
            character_getCoords(i, sp50);
            if (arg1 < func_800EFC7C(arg0, sp50)) {
                y = sp50[1];
                yaw = func_800F1DF4(arg0, sp50);
                ml_vec3f_getVecFromYaw(sp50, yaw, sqrtf(arg1));
                ml_vec3f_add(sp50, arg0);
                sp50[1] = y;
                func_800F8418(i, sp50);
            }
        }
    }
}
