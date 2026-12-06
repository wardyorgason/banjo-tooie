#include "common.h"
#include "core2/1EC8070.h"
#include "core2/1E97EF0.h"

extern ActorData D_80800290_chrainripples;
ActorData* chrainripples_entrypoint_0()
{
    return &D_80800290_chrainripples;
}
f32 func_808001FC_chrainripples(Actor* arg0);

void func_8080000C_chrainripples(Actor* arg0) {
    ((f32*)arg0->actorData)[5] = func_808001FC_chrainripples(arg0) + 4.0f;
}

#include "core2/1EB5980.h"
#include "core2/1EB2840.h"

extern s32 D_808002D8_chrainripples[];
s32 func_800B7C98(void);
s32 _fxrain_entrypoint_3(s32);
s32 func_800CC5F4(s32);
s32 func_800CC63C(s32, s32);
s32 func_800B5BE4(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32*);

void func_80800040_chrainripples(Actor* arg0) {
    s32 handle;
    s32 count;
    s32 total;
    s32 type;
    s32 i;
    u8 *entry;
    f32 pos[3];
    f32 angle;
    f32 delta;

    handle = func_800B7C98();
    if (handle == 0) {
        return;
    }
    if (_fxrain_entrypoint_3(handle) == 0) {
        return;
    }
    delta = time_getDelta();
    count = arg0->unk74_7 * delta;
    total = func_800CC5F4(arg0->unk70_25 - 1);
    type = 0;
    if (count != 0) {
        type = func_800B5BE4(3);
    }
    for (i = 0; i < count; i++) {
        entry = (u8 *)func_800CC63C(arg0->unk70_25 - 1, ((s32 *)arg0->actorData)[4]);
        ml_vec3f_copy(pos, (f32 *)entry);
        angle = rand_fBounded(0.0f, 359.0f);
        ml_translateAngleDist(pos, angle, rand_fBounded(0.0f, *(s16 *)(entry + 0xC)));
        pos[1] = ((f32 *)arg0->actorData)[5];
        func_800BABB8(type, pos, NULL, 1.0f, D_808002D8_chrainripples);
        if (++((s32 *)arg0->actorData)[4] >= total) {
            ((s32 *)arg0->actorData)[4] = 0;
        }
    }
}

f32 func_808001FC_chrainripples(Actor* arg0) {
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_vec3f_copy(sp34, arg0->position);
    ml_vec3f_copy(sp28, arg0->position);
    sp34[1] += 100.0f;
    sp28[1] -= 100.0f;
    if (func_800BEF00(sp34, sp28, sp1C, 0x1F00)) {
        return sp28[1];
    }
    return arg0->position[1];
}
