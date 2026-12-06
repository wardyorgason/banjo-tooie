#include "common.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"

typedef struct {
    u8 pad0[8];
    f32 unk8;
    u8 padC[0x10];
    f32 unk1C;
    u8 pad20[4];
    f32 unk24;
    u8 pad28[4];
    f32 unk2C;
    u8 pad30[4];
    f32 unk34;
} SubAddieBounce;

void subaddiebounce_entrypoint_0(SubAddieBounce *arg0) {
    s32 pad;
    f32 t;
    f32 vel;
    f32 pos;
    s32 pad2;

    vel = arg0->unk24;
    pos = arg0->unk8;
    t = 0.0f;
    while ((0.0f < vel) || (arg0->unk1C < pos)) {
        t += 0.016666668f;
        pos += vel * 0.016666668f;
        vel += arg0->unk34 * 0.016666668f;
    }
    ml_getdiff_vec3f((f32 *)((u8 *)arg0 + 0x28), (f32 *)((u8 *)arg0 + 0x18), (f32 *)((u8 *)arg0 + 4));
    ml_vec3f_apply_scale((f32 *)((u8 *)arg0 + 0x28), 1.0f / t);
    arg0->unk2C = arg0->unk24;
}

s32 subaddiebounce_entrypoint_1(SubAddieBounce *arg0) {
    f32 delta;
    f32 sp28[3];

    delta = time_getDelta();
    if ((arg0->unk1C < arg0->unk8) || (0.0f < arg0->unk2C)) {
        ml_getScaledVec3f(sp28, (f32 *)((u8 *)arg0 + 0x28), delta);
        ml_vec3f_add((f32 *)((u8 *)arg0 + 4), sp28);
        if (arg0->unk8 < arg0->unk1C) {
            arg0->unk8 = arg0->unk1C;
            arg0->unk2C = arg0->unk2C * -0.5f;
            ((f32 *)((u8 *)arg0 + 0x28))[0] = 0.0f;
            ((f32 *)((u8 *)arg0 + 0x28))[2] = 0.0f;
            return 1;
        }
        arg0->unk2C = arg0->unk2C + arg0->unk34 * delta;
        return 0;
    }
    return 1;
}

s32 subaddiebounce_entrypoint_2(SubAddieBounce *arg0) {
    f32 delta;

    delta = time_getDelta();
    if ((arg0->unk1C < arg0->unk8) || (0.0f < arg0->unk2C)) {
        arg0->unk8 = arg0->unk8 + arg0->unk2C * delta;
        if (arg0->unk8 < arg0->unk1C) {
            arg0->unk8 = arg0->unk1C;
            arg0->unk2C = arg0->unk2C * -0.5f;
            return 1;
        }
        arg0->unk2C = arg0->unk2C + arg0->unk34 * delta;
        return 0;
    }
    return 1;
}
