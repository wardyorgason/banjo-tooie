#include "common.h"

extern ActorData D_80800420_ch1pfreeze;
ActorData* ch1pfreeze_entrypoint_0()
{
    return &D_80800420_ch1pfreeze;
}
void func_8080000C_ch1pfreeze(s32 arg0) 
{
}
extern void* actor_getAdditionalMem(Actor*, u32);
extern s32 func_800F7B9C(s32, u32);

void func_80800014_ch1pfreeze(Actor* arg0)
{
    if ((s32)arg0->unk70_10 < 4) {
        func_800F7B9C(*(s32*)actor_getAdditionalMem(arg0, 0), 0xF);
    }
}

typedef struct {
    s32 unk0;
    s32 vec[3];
    s32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} ch1pfreeze_local;

extern void func_808002D0_ch1pfreeze(Actor*, s32);
extern f32 time_getDelta(void);
extern int ml_timer_update(f32*, f32);
extern void actor_mark_delete(Actor*);
extern f32 ml_mapNormal_f(f32, f32, f32);

void func_80800054_ch1pfreeze(Actor* arg0)
{
    ch1pfreeze_local* s0 = actor_getAdditionalMem(arg0, 0);
    s32 tmp = arg0->unk70_10;
    f32 zero = 0.0f;

    switch (tmp) {
    case 2:
        if (ml_timer_update(&s0->unk14, time_getDelta()) != 0) {
            func_808002D0_ch1pfreeze(arg0, 3);
        }
        s0->unk1C = 1.0f - s0->unk14 / s0->unk18;
        break;
    case 4:
        if (ml_timer_update(&s0->unk14, time_getDelta()) != 0) {
            actor_mark_delete(arg0);
            return;
        }
        s0->unk1C = s0->unk14 / s0->unk18;
        break;
    }
    s0->unk10 = ml_mapNormal_f(s0->unk1C, zero, 128.0f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/1pfreeze/func_8080014C_ch1pfreeze.s")

extern void func_808002D0_ch1pfreeze(Actor*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/1pfreeze/func_80800294_ch1pfreeze.s")
#else
// NONMATCHING: result in $v1 not $v0, and the original keeps a redundant b before `li v0,1`
s32 func_80800294_ch1pfreeze(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 ret = 0;

    if (arg1 == 4) {
        func_808002D0_ch1pfreeze(arg0, 4);
        ret = 1;
    }
    return ret;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/1pfreeze/func_808002D0_ch1pfreeze.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/1pfreeze/ch1pfreeze_entrypoint_1.s")
