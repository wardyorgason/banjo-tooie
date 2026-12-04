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

f32 time_getDelta(void);
u32 character_getActiveIndex(void);
f32 func_800F5F7C(s32);
s32 _subaddiejoy_entrypoint_6(Actor*, s32);
s32 func_8010CA74(f32*, u32);
s32 func_80101E14(Actor*, f32);
s32 func_80101DDC(Actor*);
s32 func_80107070(Actor*, s32);
f32 func_80101F24(Actor*);
extern s32 D_808006F4_chwallsnakebaddy[];
extern s32 D_80800700_chwallsnakebaddy[];
extern s32 D_80800710_chwallsnakebaddy[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/wallsnakebaddy/func_80800000_chwallsnakebaddy.s")
#else
// NONMATCHING: frame 56 vs 48, the in-range flag lives in v0 instead of a1, and jump table / float constants sit in .rodata instead of their own labels
void func_80800000_chwallsnakebaddy(Actor* arg0)
{
    f32 f2;
    f32 f0;
    s32 ok;
    u32 v;

    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
    case 1:
        if (0.0f < arg0->unk58) {
            arg0->unk58 = arg0->unk58 - time_getDelta();
            break;
        }
        f2 = func_800F5F7C(character_getActiveIndex());
        v = arg0->unk64_29;
        if (v) {
            if (_subaddiejoy_entrypoint_6(arg0, 1) == 1) {
                goto found;
            }
            v = arg0->unk64_29;
        }
        if (v) {
            break;
        }
        if (!func_8010CA74(arg0->position, (u32)*(u16*)((u8*)arg0 + 0x76) >> 7)) {
            break;
        }
    found:
        f0 = arg0->position[1];
        ok = 0;
        if (f2 <= f0) {
            if (f0 - 500.0f <= f2) {
                ok = 1;
            }
        } else {
            if (f2 <= f0 + 360.0f) {
                ok = 1;
            }
        }
        if (!ok) {
            break;
        }
        func_80102424(arg0, (f2 <= f0) ? 2 : 3);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808006F4_chwallsnakebaddy);
        break;
    case 2:
    case 3:
        if (func_80101E14(arg0, 0.18f) || func_80101E14(arg0, 0.31f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800700_chwallsnakebaddy);
        }
        if (func_80101E14(arg0, 0.6f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800710_chwallsnakebaddy);
        }
        if (func_80101E14(arg0, 0.999f)) {
            func_80102424(arg0, 1);
            arg0->unk58 = 0.4f;
        }
        break;
    case 4:
    case 5:
        if (func_80101DDC(arg0)) {
            func_80107070(arg0, 3);
        }
        if (0.7f < func_80101F24(arg0)) {
            *(u8*)((u8*)arg0 + 0x65) &= 0xF7;
        }
        break;
    }
}
#endif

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
