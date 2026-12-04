#include "common.h"

void ml_vec3f_copy(f32*, f32*);
void ml_vec3f_getVecFromYaw(f32*, f32, f32);
void ml_translateAngleDist(f32*, f32, f32);
void func_80101010(f32*);
void func_80101870(Actor*, void*);
void func_80102424(Actor*, s32);
s32 func_80104130(void);
s32 func_801072A8(Actor*);
s32 func_8010A430(Actor*);
s32 func_80105010();
s32 func_800B53A4(s32);
void func_800BA670(s32, s32);
void func_800BABB8(s32, f32*, f32*, f32, s32*);
void func_800BAB80(s32, s32*);
void func_800BA22C(s32, s32);
void func_800DBEFC(s32, s32, f32*);
s32 func_8001211C(void);
void func_800DF744(s32, s32);
s32 actor_disableCollision(Actor*);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
void _chbaddiesetup_entrypoint_5(s32, s32, s32, s32, s32, s32);
void func_808004FC_chwallsnakebaddy(Actor*, s32);

extern s32 D_80800720_chwallsnakebaddy[];
extern s32 D_80800750_chwallsnakebaddy[];
extern u8 D_8080075A_chwallsnakebaddy;
extern u8 D_8080075C_chwallsnakebaddy[];
extern s32 D_80800764_chwallsnakebaddy[];
extern s32 D_8080078C_chwallsnakebaddy[];
extern s32 D_80800798_chwallsnakebaddy[];
extern s32 D_8080079C_chwallsnakebaddy;
extern s32 D_808007A8_chwallsnakebaddy;
extern s32 _chbaddiesetup_entrypoint_10[];

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/wallsnakebaddy/func_80800000_chwallsnakebaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/wallsnakebaddy/func_8080027C_chwallsnakebaddy.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/wallsnakebaddy/func_808004FC_chwallsnakebaddy.s")
#else
// NONMATCHING: only register numbers differ (t6/t7/t8/t9/t0/t1/t2); same instructions
void func_808004FC_chwallsnakebaddy(Actor* arg0, s32 arg1)
{
    f32 sp34[3];

    *(u8*)((u8*)arg0 + 0x65) |= 0x10;
    actor_disableCollision(arg0);
    func_80102424(arg0, ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 2 ? 4 : 5);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_8080079C_chwallsnakebaddy);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808007A8_chwallsnakebaddy);
    if (func_8010A430(arg0)) {
        ml_vec3f_copy(sp34, arg0->position);
        ml_translateAngleDist(sp34, *(f32*)((u8*)arg0 + 0x48), 60.0f);
        _chbaddiesetup_entrypoint_5((s32)_chbaddiesetup_entrypoint_10, 3, *(s32*)&sp34[0], *(s32*)&sp34[1], *(s32*)&sp34[2], *(s32*)&arg0->rotation[1]);
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/wallsnakebaddy/func_808005D8_chwallsnakebaddy.s")

void func_80800650_chwallsnakebaddy()
{
    func_80105010();
}

extern ActorData D_808007B4_chwallsnakebaddy;
ActorData* chwallsnakebaddy_entrypoint_0()
{
    return &D_808007B4_chwallsnakebaddy;
}
