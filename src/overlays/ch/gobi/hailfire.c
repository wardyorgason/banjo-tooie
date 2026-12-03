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
s32 func_80800538_chgobihailfire(Actor*, s32);
extern s32 D_80800818_chgobihailfire;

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gobi/hailfire/func_80800538_chgobihailfire.s")
