#include "common.h"

extern ActorData D_80800648_chloggo;
ActorData* chloggo_entrypoint_0()
{
    return &D_80800648_chloggo;
}
extern ActorData D_80800690_chloggo;
ActorData* chloggo_entrypoint_1()
{
    return &D_80800690_chloggo;
}
extern s32 _glcutDll_entrypoint_20();
extern Prop* _gccubesearch_entrypoint_0(s32, Actor*);
extern void ml_vec3s_to_vec3f(f32*, s16*);
extern void func_80102424(Actor*, s32);
extern s32 collectable_isSpawned(s32, s32);
extern s32 actor_disableCollision(Actor*);
extern s32 actor_setCollision(Actor*, s32);
extern s32 flag_getValue(s32);

void func_80800018_chloggo(Actor* arg0)
{
    Prop* prop;

    prop = _gccubesearch_entrypoint_0(0x201, arg0);
    ml_vec3s_to_vec3f((f32*)((u8*)arg0 + 0x18), prop->position);
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 4);
    } else if (collectable_isSpawned(0x10, 4)) {
        actor_disableCollision(arg0);
    } else {
        actor_setCollision(arg0, flag_getValue(0x169));
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/loggo/func_808000AC_chloggo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/loggo/func_808001B8_chloggo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/loggo/func_80800398_chloggo.s")

extern s32 _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
extern u32 D_808006F8_chloggo;
extern u32 D_80800710_chloggo;
extern u32 D_80800728_chloggo;
extern u32 D_80800740_chloggo;

void func_80800460_chloggo(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_808006F8_chloggo, 0.09f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800740_chloggo, 0.16f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800710_chloggo, 0.22f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800728_chloggo, 0.6f);
}

extern void actor_mark_delete(Actor*);

void func_808004F8_chloggo(Actor* arg0)
{
    if (_glcutDll_entrypoint_20()) {
        actor_mark_delete(arg0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/loggo/func_80800528_chloggo.s")
