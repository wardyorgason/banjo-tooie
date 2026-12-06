#include "common.h"

void* actor_getAdditionalMem(Actor*, u32);
f32 rand_f(void);
s32 rand_iBounded(s32, s32);
f32 rand_fBounded(f32, f32);
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void func_800BA22C(s32, s32);
void func_800BA568(s32, s16);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
s32 _subaddie3d_entrypoint_0(f32*, f32, f32, f32*);
s32 _subaddie3d_entrypoint_1(f32*, f32, f32, f32*);
extern s32 D_80800270_chfloorbubbles[];

void func_80800000_chfloorbubbles(Actor* arg0) {
    s32 temp;
    s32 var;
    s32 idx;

    temp = (s32)actor_getAdditionalMem(arg0, 0);
    if (rand_f() < 0.1f) {
        var = rand_iBounded(0, 5);
        idx = func_800B53A4(var);
        func_800BABB8(idx, (f32*)(temp + arg0->unk6C_0 * 12), 0, 1.0f, D_80800270_chfloorbubbles);
        func_800BA568(idx, (s16)*(f32*)&arg0->actorData[1]);
        func_800BA22C(idx, var);
        if (rand_f() < 0.75f) {
            arg0->unk6C_0 = rand_iBounded(0, 10);
        }
    }
}

void func_8080010C_chfloorbubbles(Actor* arg0) {
    f32 (*mem)[3];
    s32 i;
    f32 ang;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 10; i++) {
        ang = rand_fBounded(0.0f, 359.0f);
        ml_vec3f_getVecFromYaw(mem[i], ang, rand_fBounded(0.0f, (s32)(arg0->unk74_7 * 10)));
        ml_vec3f_add(mem[i], arg0->position);
        _subaddie3d_entrypoint_0(mem[i], 100.0f, -100.0f, &mem[i][1]);
    }
    _subaddie3d_entrypoint_1(arg0->position, 500.0f, 0.0f, (f32*)&arg0->actorData[1]);
}

void func_80800244_chfloorbubbles(s32 arg0) 
{
}
extern ActorData D_808002CC_chfloorbubbles;
ActorData* chfloorbubbles_entrypoint_0()
{
    return &D_808002CC_chfloorbubbles;
}