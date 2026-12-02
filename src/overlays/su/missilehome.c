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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/missilehome/sumissilehome_entrypoint_5.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/missilehome/sumissilehome_entrypoint_6.s")
