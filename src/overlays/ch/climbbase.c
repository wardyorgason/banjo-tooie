#include "common.h"
#include "gc/level.h"
#include "gc/cubesearch.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1EE5DF0.h"

s32 _gccubesearch_entrypoint_13(f32*, s32, f32*);
s32 func_800F7F00(s32, f32*, f32*, f32, s32, s32, f32);
s32 func_80800000_chclimbbase(Actor*, f32*);
s32 func_808000FC_chclimbbase(void);

typedef struct {
    u8 pad[0x6E];
    u16 unk6E;
} ClimbBaseActor;


s32 func_80800000_chclimbbase(Actor* arg0, f32* arg1) {
    f32 sp44[3];
    f32 sp38[3];
    f32 d1;
    f32 d2;
    s32 a;
    s32 b;
    f32* pos;

    pos = arg0->position;
    a = _gccubesearch_entrypoint_13(sp44, 0x1FA, pos);
    b = _gccubesearch_entrypoint_13(sp38, 0x1FB, pos);
    if (a == 0 && b == 0) {
        return 0;
    }
    if (a != 0 && b != 0) {
        d1 = func_800EFB8C(pos, sp44);
        d2 = func_800EFB8C(pos, sp38);
        if (d2 < d1) {
            a = 0;
        }
    }
    if (a != 0) {
        ml_vec3f_copy(arg1, sp44);
        ((ClimbBaseActor*)arg0)->unk6E = (((ClimbBaseActor*)arg0)->unk6E & 0xFE00) | 1;
    } else {
        ml_vec3f_copy(arg1, sp38);
        ((ClimbBaseActor*)arg0)->unk6E = (((ClimbBaseActor*)arg0)->unk6E & 0xFE00) | 2;
    }
    return 1;
}

s32 func_808000FC_chclimbbase(void) {
    if (_gclevel_entrypoint_4(0x80) != 0) {
        return 2;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/climbbase/func_80800128_chclimbbase.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/climbbase/func_80800200_chclimbbase.s")

extern ActorData D_808003D0_chclimbbase;
ActorData* chclimbbase_entrypoint_0()
{
    return &D_808003D0_chclimbbase;
}
extern ActorData D_80800418_chclimbbase;
ActorData* chclimbbase_entrypoint_1()
{
    return &D_80800418_chclimbbase;
}
