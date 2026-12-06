#include "common.h"

extern ActorData D_80800240_chmineproplight;

void func_800DF830(s32);
void func_800DF7E8(u8);
s32 func_800EB854();
u8 func_800D731C(u16);
void *asset_load(s32);
void func_80101870(Actor *, void *);
void *func_800DE498(void *, f32 *, f32 *, f32, s32, void *);

typedef struct {
    u8 pad0[2];
    u8 unk2;
    u8 unk3;
    s16 unk4[3];
    u8 unkA;
    u8 unkB_7 : 1;
    u8 unkB_6 : 1;
    u8 unkB_5 : 1;
    u8 unkB_4 : 1;
    u8 unkB_0 : 4;
} ProplightProp;

s32 _gccubesearch_entrypoint_16(s32 *, s32 *, ProplightProp **, s32, s32);
s32 _gsproplookup_entrypoint_0(ProplightProp *);
void ml_vec3f_to_vec3i(s32 *, f32 *);
void ml_vec3s_to_vec3f(f32 *, s16 *);
f32 ml_normalizeAngle_f(f32);
void actor_mark_delete(Actor *);
void func_80103140(Actor *, u16, u16);
void func_80102FDC(Actor *, f32);
void func_80103014(Actor *);
void func_80108944(Actor *, Actor *);
void func_8010A828(Actor *, s32);

ActorData* chmineproplight_entrypoint_0()
{
    return &D_80800240_chmineproplight;
}

void func_8080000C_chmineproplight(Actor *arg0)
{
    s32 sp44;
    ProplightProp *sp40;
    s32 ivec[3];
    ProplightProp *prop;

    ml_vec3f_to_vec3i(ivec, arg0->position);
    if (_gccubesearch_entrypoint_16(ivec, &sp44, &sp40, 2, 0x1F4) != 0) {
        prop = sp40;
        prop->unkB_5 = 1;
        prop->unkB_4 = 0;
        ml_vec3s_to_vec3f(arg0->position, prop->unk4);
        arg0->rotation[1] = ml_normalizeAngle_f((f32)(u32)prop->unk2 * 2.0f);
        arg0->rotation[0] = ml_normalizeAngle_f((f32)(u32)prop->unk3 * 2.0f);
        func_80103140(arg0, _gsproplookup_entrypoint_0(prop), 0);
        func_80102FDC(arg0, (f32)(u32)prop->unkA * 0.01f);
        func_80103014(arg0);
        func_80108944(arg0, arg0);
        func_8010A828(arg0, 5);
    } else {
        actor_mark_delete(arg0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mine/proplight/func_80800168_chmineproplight.s")
#else
// NONMATCHING: frame size 0x40 vs 0x38, spill slots and scheduling only
void func_80800168_chmineproplight(Actor *arg0, void *arg1) {
    s32 ret;

    ret = func_800EB854();
    if (ret == 0) {
        func_80101870(arg0, arg1);
        return;
    }
    if (ret != 2) {
        return;
    }
    func_800DF830(1);
    func_800DE498(arg1, arg0->position, arg0->rotation, arg0->scale, 0, asset_load(0x695));
    func_800DF7E8(func_800D731C(0x696));
    func_800DF830(1);
    func_800DE498(arg1, arg0->position, arg0->rotation, arg0->scale, 0, asset_load(0x696));
}
#endif

void func_80800228_chmineproplight(s32 arg0) 
{
}
