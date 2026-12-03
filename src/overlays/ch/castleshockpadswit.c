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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/castleshockpadswit/func_80800094_chcastleshockpadswitch.s")
