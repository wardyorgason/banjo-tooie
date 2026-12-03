#include "common.h"

void ml_vec3f_copy(f32[3], f32[3]);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_subtract(f32[3], f32[3]);
void ml_vec3f_add(f32[3], f32[3]);
int ml_vec3f_is_within_range(f32*, f32*, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 ml_remainder_f(f32, f32);
f32 func_80013970(f32);
s32 func_800BEF00(f32[3], f32[3], f32[3], s32);
s32 func_800E8714(s32);
void func_800E87E0(s32);
void func_800E8830(u8, f32*);
void func_800E8870(u8, f32);
s32 func_800E88E4(u8);
void func_800DF830(s32);
void* asset_load(s32);
void* func_800DE498(GraphicsBuffers*, f32*, f32*, f32, f32*, s32);
void func_80101870(Actor*, void*);
s32 func_8010568C(Actor*, s32);
void func_80105634(Actor*);
void func_80101FDC(Actor*, u32);
void func_80101EE4(Actor*, f32);
void func_80102BAC(Actor*, f32, f32, f32);
s32 _glsplinefind_entrypoint_3(f32*);
void* func_800D7520(s32);
void func_800C7A68(void*, f32, s32);
void func_800D8648(s32, f32*);
s32 _plsu_entrypoint_3(Unk80132ED0*);
s32 func_80015184();
void func_80015178(s32);
s32 func_800F5C94(s32);
s32 func_800F79DC(s32, s32, Unk80132ED0*);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
s32 timer_reachedZero_dupe(f32*);
f32 func_800F1DF4(f32[3], f32[3]);
void func_800F5B38(s32, f32*);
void func_800F832C(s32, f32*);
void func_800F8418(s32, f32*);
void func_800EF934(f32[3], f32[3], f32);
f32 rand_f(void);

extern f32 D_80800748_chfantasyonion[];

f32 func_80800000_chfantasyonion(Actor* arg0)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_vec3f_copy(sp28, arg0->position);
    ml_vec3f_copy(sp34, arg0->position);
    sp34[1] += 250.0f;
    sp28[1] -= 1400.0f;
    func_800BEF00(sp34, sp28, sp1C, 0);
    if (arg0->actorData[0] == 0) {
        arg0->actorData[0] = func_800E8714(1);
        func_800E8870(arg0->actorData[0], 300.0f);
    }
    func_800E8830(arg0->actorData[0], sp28);
    return sp28[1];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/onion/func_808000BC_chfantasyonion.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/onion/func_80800254_chfantasyonion.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/onion/func_80800624_chfantasyonion.s")

void func_808006E0_chfantasyonion(Actor* arg0)
{
    if (arg0->actorData[0] != 0) {
        func_800E87E0(arg0->actorData[0] & 0xFF);
        arg0->actorData[0] = 0;
    }
}

extern ActorData D_80800754_chfantasyonion;
ActorData* chfantasyonion_entrypoint_0()
{
    return &D_80800754_chfantasyonion;
}
