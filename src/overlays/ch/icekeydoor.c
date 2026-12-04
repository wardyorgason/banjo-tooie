#include "common.h"

void func_80101870(Actor*, void*);
Actor* func_80106790(Unk80132ED0*);
s32 _subaddieskeleton_entrypoint_1(Actor*, s32, f32*);
f32 ml_normalizeAngle_f(f32);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
void ml_translateAngleDist(f32*, f32, f32);
void func_800F8300(s32, s32, f32*);
void func_80101FDC(Actor*, u32);
void _subaddieDll_entrypoint_4(Actor*, u32);
s32 flag_getValue(s32);
void func_80108B04(Actor*, u32);
s32 inventory_getValue(s32);
Prop* _gccubesearch_entrypoint_0(s32, Actor*);
void _gspropctrl_entrypoint_11(Prop*, f32[3]);
s32 _gspropctrl_entrypoint_12(Prop*);
s32 _glsplinefind_entrypoint_3(f32*);
void func_80103110(Actor*, u32);
Actor* func_80108528(s32, f32[3], s32, Actor**);
void* func_800D7520(s32);
void func_800C7A68(void*, f32, void*);
s32 actor_disableCollision(Actor*);
s32 timer_reachedZero_dupe(f32*);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 func_800F12D4(f32, f32, f32, f32, f32);
s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);
f32 func_80013970(f32);
void func_800C4140(u32, f32*, u32);
extern s32 D_80800978_chicekeydoor;

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/icekeydoor/func_80800000_chicekeydoor.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/icekeydoor/func_80800318_chicekeydoor.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/icekeydoor/func_8080057C_chicekeydoor.s")
#else
// NONMATCHING: register numbers only (byte RMW on 0x65 and the state word)
void func_8080057C_chicekeydoor(Actor* arg0, void* arg1)
{
    Actor* child;

    func_80101870(arg0, arg1);
    if (arg0->unk3C != NULL && arg0->unk7C_12) {
        child = func_80106790(arg0->unk3C);
        *(u8*)((u8*)child + 0x65) |= 1;
        if ((s32)(((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) >= 6) {
            _subaddieskeleton_entrypoint_1(arg0, 4, (f32*)((u8*)child + 0x4));
            child->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] - 180.0f);
        }
        func_80101870(child, arg1);
        *(u8*)((u8*)child + 0x65) &= 0xFFFE;
    }
}
#endif

extern ActorData D_80800930_chicekeydoor;
ActorData* chicekeydoor_entrypoint_0()
{
    return &D_80800930_chicekeydoor;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/icekeydoor/func_80800640_chicekeydoor.s")
