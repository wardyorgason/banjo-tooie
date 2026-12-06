#include "common.h"
#include "core2/1EC8070.h"
#include "su/baddielink.h"

typedef struct {
    s8 unk0;
    s8 unk1;
    s16 unk2;
    f32 unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 padB;
    s32 unkC;
} SuMissileHomeState;

typedef struct {
    u8 pad0[4];
    f32 unk4[3];
    u8 pad10[0x18];
    f32 unk28[3];
} SuMissileHomeObj;

f32 time_getDelta(void);
s32 func_800EA068(s32);
void character_getCoords(s32, f32[3]);
s32 func_8010D490(f32 *, f32 *, f32, f32, s32);
s32 func_8010A01C(f32 *, f32 *, f32, f32, s32);
void func_8010A2FC(s32, f32 *, f32 *);
void func_80800178_sumissilehome(SuMissileHomeObj *arg0, f32 *arg1);
void func_808001C8_sumissilehome(SuMissileHomeObj *arg0, f32 *arg1, f32 arg2);

void sumissilehome_entrypoint_0(s32 arg0, SuMissileHomeState *arg1) {
    arg1->unk8 = 0;
    arg1->unk9 = 0;
    arg1->unk0 = -1;
    arg1->unk1 = -1;
    arg1->unk4 = 6000.0f;
    arg1->unkA = 2;
    _subaddielink_entrypoint_0(&arg1->unkC);
}

void sumissilehome_entrypoint_1(s32 arg0, SuMissileHomeState *arg1, s32 arg2) {
    arg1->unk8 = 1;
    arg1->unk2 = arg2;
}

void sumissilehome_entrypoint_2(s32 arg0, SuMissileHomeState *arg1, f32 arg2) {
    arg1->unkA = 1;
    arg1->unk4 = arg2;
}

void sumissilehome_entrypoint_3(s32 arg0, SuMissileHomeState *arg1, s32 arg2) {
    arg1->unk0 = arg2;
}

void sumissilehome_entrypoint_4(s32 arg0, SuMissileHomeState *arg1, s32 arg2) {
    arg1->unk9 = arg2;
}

void sumissilehome_entrypoint_5(SuMissileHomeObj *arg0, SuMissileHomeState *arg1, f32 arg2, f32 arg3) {
    s32 sp34;

    sp34 = -1;
    if (arg1->unk8 || arg1->unk9) {
        if (arg1->unk8) {
            _subaddielink_entrypoint_1(&arg1->unkC, func_8010A01C(arg0->unk4, arg0->unk28, arg2, arg3, arg1->unk2));
            if (!_subaddielink_entrypoint_4(&arg1->unkC)) {
                arg1->unk8 = 0;
            }
        }
        if (arg1->unk9) {
            if (!arg1->unk8 && func_800EA068(0x4000)) {
                sp34 = func_8010D490(arg0->unk4, arg0->unk28, arg2, arg3, arg1->unk0);
            }
            arg1->unk1 = sp34;
        }
    }
}

void func_80800178_sumissilehome(SuMissileHomeObj *arg0, f32 *arg1) {
    f32 speed;
    speed = ml_vec3f_magnitude(arg0->unk28);
    ml_getdiff_vec3f(arg0->unk28, arg1, arg0->unk4);
    ml_vec3f_set_length(arg0->unk28, speed);
}

void func_808001C8_sumissilehome(SuMissileHomeObj *arg0, f32 *arg1, f32 arg2) {
    f32 diff[3];
    f32 speed;
    speed = ml_vec3f_magnitude(arg0->unk28);
    ml_getdiff_vec3f(diff, arg1, arg0->unk4);
    ml_vec3f_set_length(diff, time_getDelta() * arg2);
    ml_vec3f_add(arg0->unk28, diff);
    ml_vec3f_set_length(arg0->unk28, speed);
}

void sumissilehome_entrypoint_6(SuMissileHomeObj *arg0, SuMissileHomeState *arg1) {
    f32 sp24[3];
    s32 link;

    if (arg1->unk8) {
        link = _subaddielink_entrypoint_4(&arg1->unkC);
        if (!link) {
            arg1->unk8 = 0;
            return;
        }
        func_8010A2FC(link, sp24, arg0->unk4);
    } else {
        if (!arg1->unk9) {
            return;
        }
        if (arg1->unk1 < 0) {
            return;
        }
        character_getCoords(arg1->unk1, sp24);
        sp24[1] += 60.0f;
    }
    if (arg1->unkA == 1) {
        func_808001C8_sumissilehome(arg0, sp24, arg1->unk4);
    } else {
        func_80800178_sumissilehome(arg0, sp24);
    }
}
