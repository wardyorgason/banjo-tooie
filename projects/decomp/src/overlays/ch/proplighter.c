#include "common.h"

extern ActorData D_808001A0_chproplighter;
ActorData* chproplighter_entrypoint_0()
{
    return &D_808001A0_chproplighter;
}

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
} ProplighterProp;

s32 _gccubesearch_entrypoint_16(s32 *, s32 *, ProplighterProp **, s32, s32);
s32 _gsproplookup_entrypoint_0(ProplighterProp *);
void ml_vec3f_to_vec3i(s32 *, f32 *);
void ml_vec3s_to_vec3f(f32 *, s16 *);
f32 ml_normalizeAngle_f(f32);
void actor_mark_delete(Actor *);
void func_80103140(Actor *, u16, u16);
void func_80102FDC(Actor *, f32);
void func_80103014(Actor *);
void func_80108944(Actor *, Actor *);
s32 func_80105010(Actor *);
void func_80104E78(Actor *);
void func_8010A63C(Actor *);

void func_8080000C_chproplighter(Actor *arg0)
{
    s32 sp44;
    ProplighterProp *sp40;
    s32 ivec[3];
    ProplighterProp *prop;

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
        if (func_80105010(arg0) == 0) {
            func_80104E78(arg0);
        }
        func_8010A63C(arg0);
    } else {
        actor_mark_delete(arg0);
    }
}

void func_8080017C_chproplighter(arg0)
    s32 arg0;
{
}
