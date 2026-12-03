#include "common.h"

extern ActorData D_80800788_chgobihailfire;
ActorData* chgobihailfire_entrypoint_0()
{
    return &D_80800788_chgobihailfire;
}
extern ActorData D_808007D0_chgobihailfire;
ActorData* chgobihailfire_entrypoint_1()
{
    return &D_808007D0_chgobihailfire;
}
s32 _glcutDll_entrypoint_20(void);
s32 map_getCurrent(void);
void actor_mark_delete(Actor*);
void func_80102424(Actor*, s32);
void func_8010573C(Actor*, f32);
s32 flag_getValue(s32);
void func_80105A9C(Actor*, f32);
void func_80102FDC(Actor*, f32);
s32 func_8008FCC8(Unk80132ED0*);
void func_80090658(s32);
void _capod_entrypoint_13(Unk80132ED0*, s32, s32, s32);
s32 func_800C064C(void);
void func_800C067C(s32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, s32, s32, f32*, s32);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
void func_80108B04(Actor*, s32);
s32 actor_disableCollision(Actor*);
s32 actor_enableCollision(Actor*);
void flag_setValueTrue(s32);
Actor* func_801084B0(s32, Actor**);
void func_80101EE4(Actor*, f32);
s32 func_80800538_chgobihailfire(Actor* arg0, s32 arg1);
extern s32 D_80800818_chgobihailfire;
s32 _glcutDll_entrypoint_19(s32);
s32 func_800DB9B0(void);
void func_801056EC(Actor*, f32);
s32 func_80104E78(Actor*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gobi/hailfire/func_80800018_chgobihailfire.s")
#else
// NONMATCHING: register numbers only in the final unk95 |= 1 sequence
void func_80800018_chgobihailfire(Actor* arg0)
{
    if (_glcutDll_entrypoint_20()) {
        if (map_getCurrent() != 0x129) {
            actor_mark_delete(arg0);
        }
        func_80102424(arg0, 4);
        func_8010573C(arg0, 1.0f);
    } else {
        if (!flag_getValue(0x97)) {
            actor_mark_delete(arg0);
            return;
        }
    }
    func_80105A9C(arg0, 500.0f);
    func_80102FDC(arg0, 0.25f);
    *(u8*)((u8*)arg0 + 0x95) |= 1;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gobi/hailfire/func_808000C8_chgobihailfire.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gobi/hailfire/func_8080032C_chgobihailfire.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gobi/hailfire/func_80800538_chgobihailfire.s")
#else
// NONMATCHING: frame size 0x38 vs 0x30, stack slots, branch-likely, tail order
s32 func_80800538_chgobihailfire(Actor* arg0, s32 arg1)
{
    s32 sp30;
    s32 sp34;
    s32 a2;
    s32 a3;
    s32 map;

    sp30 = flag_getValue(0x1C6);
    sp34 = _glcutDll_entrypoint_19(0x47);
    map = map_getCurrent();
    switch (map) {
    default:
        return 0;
    case 0x127:
        a2 = flag_getValue(0x97) != 0;
        if (a2) {
            a2 = (u32)sp30 < 1;
            if (a2) {
                a2 = (u32)func_800DB9B0() < 1;
            }
        }
        if (_glcutDll_entrypoint_20()) {
            actor_mark_delete(arg0);
            return 0;
        }
        func_80102424(arg0, 1);
        if (sp34) {
            *(u8*)((u8*)arg0 + 0x65) |= 0x10;
        } else {
            *(u8*)((u8*)arg0 + 0x65) &= 0xEF;
        }
        if (sp34 || a2) {
            a3 = sp34 ? 0x2830 : 0x830;
            arg0->unk58 = 5.0f;
            _capod_entrypoint_13(arg0->unk0, 0, 0, a3);
            return 1;
        }
        actor_mark_delete(arg0);
        return 0;
    case 0x129:
        if (_glcutDll_entrypoint_20()) {
            return 0;
        }
        if (sp34) {
            func_80102424(arg0, 2);
            func_801056EC(arg0, 0.0f);
            _capod_entrypoint_13(arg0->unk0, 0, 1, 0x2900);
            return 1;
        }
        if (sp30) {
            func_80102424(arg0, 5);
            func_801056EC(arg0, 1.0f);
            func_80104E78(arg0);
            return 0;
        }
        actor_mark_delete(arg0);
        return 0;
    }
    return 0;
}
#endif
