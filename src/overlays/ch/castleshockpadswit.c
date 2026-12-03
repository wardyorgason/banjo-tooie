#include "common.h"

typedef struct {
    f32 pos[3];
    f32 unkC;
    f32 unk10;
    f32 unk14;
} Marker_chcastleshockpadswitch;

s32 _subaddiemarker_entrypoint_1(Actor*, s32, s32, Marker_chcastleshockpadswitch*, s32);
s32 _chswitch_entrypoint_7(Actor*, s32);
void _chswitch_entrypoint_9(Actor*);
void func_80108B04(Actor*, u32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void actor_mark_delete(Actor*);

extern ActorData D_80800170_chcastleshockpadswitch;
ActorData* chcastleshockpadswitch_entrypoint_0()
{
    return &D_80800170_chcastleshockpadswitch;
}

void func_8080000C_chcastleshockpadswitch(Actor *arg0) {
    Marker_chcastleshockpadswitch sp28;

    if (!_subaddiemarker_entrypoint_1(arg0, 0x4E8, 0x32, &sp28, 1)) {
        actor_mark_delete(arg0);
        return;
    }
    ml_vec3f_copy((f32 *)arg0->actorData, sp28.pos);
    ((f32 *)arg0->actorData)[3] = sp28.unk10;
    if (_chswitch_entrypoint_7(arg0, 0xA2)) {
        func_80108B04(arg0, 0);
    }
    _chswitch_entrypoint_9(arg0);
}

s32 _chswitch_entrypoint_10(Actor*, s32, s32);
s32 func_80108528(s32, f32[3], s32, Actor**);
void _subaddiefade_entrypoint_2(Actor*);
void _chappearfx_entrypoint_1(Actor*, u32, u32, f32);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/castleshockpadswit/func_80800094_chcastleshockpadswitch.s")
#else
// NONMATCHING: branch-likely vs plain branch on arg2, plus an extra dead tail block after the default call
s32 func_80800094_chcastleshockpadswitch(Actor *arg0, s32 arg1, s32 arg2) {
    Actor *actor;

    switch (arg1) {
        case 7:
            func_80108B04(arg0, 1);
            _capod_entrypoint_13(arg0->unk0, NULL, 6, 0x10);
            return 1;
        case 0x3D:
            actor = func_80108528(0x210, (f32 *)arg0->actorData, (s32)((f32 *)arg0->actorData)[3], &arg0);
            if (arg2) {
                _subaddiefade_entrypoint_2(actor);
                _chappearfx_entrypoint_1(actor, 0x22, 1, 1.0f);
            }
            return 1;
        default:
            return _chswitch_entrypoint_10(arg0, arg1, arg2);
    }
}
#endif
