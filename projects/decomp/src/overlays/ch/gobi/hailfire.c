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
void _chgobicommon_entrypoint_0(Actor*);
void func_80105834(Actor*);
s32 func_80105A5C(Actor*);
void _glcutDll_entrypoint_24(s32, s32, s32);
void _glcutDll_entrypoint_6(s32, s32);
s32 _plsu_entrypoint_3(Unk80132ED0*);
void func_800FFA88(Unk80132ED0*);
s32 timer_reachedZero(f32*);
s32 func_80101DDC(Actor*);
void _chbadshad_entrypoint_2(Actor*, s32, f32, s32);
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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gobi/hailfire/func_808000C8_chgobihailfire.s")
#else
// NONMATCHING: temp register numbering (t0/t1/t2 vs t9/t0/t1 etc) only; jtbl/rodata labels
void func_808000C8_chgobihailfire(Actor* arg0) {
    _chgobicommon_entrypoint_0(arg0);
    switch (arg0->unk70_10) {
        case 1:
            if (timer_reachedZero(&arg0->unk58) != 0) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x126E, 4, 0, 0x38);
            }
            if (arg0->unk58 == 0.0f) {
                func_80105834(arg0);
                if (func_80105A5C(arg0) != 0) {
                    actor_mark_delete(arg0);
                    if (arg0->unk64_20 != 0) {
                        _glcutDll_entrypoint_24(0x129, 0xEA, 0x47);
                    } else {
                        _glcutDll_entrypoint_6(0x129, 0x47);
                    }
                }
            }
            break;
        case 2:
            func_80105834(arg0);
            if (func_80105A5C(arg0) != 0) {
                flag_setValueTrue(0x1C6);
                func_80102424(arg0, 3);
            }
            break;
        case 3:
        case 4:
            break;
        case 5:
            if (_plsu_entrypoint_3(arg0->unk0) != -1) {
                if (arg0->unk64_19 != 0) {
                    if (arg0->unk74_30 == 0) {
                        *((u8*)arg0 + 0x74) |= 0x40;
                        _subaddiedialog_entrypoint_11(arg0->unk0, 0x12C3, 4, arg0->position, 0x38);
                    }
                    func_80102424(arg0, 6);
                    arg0->unk58 = 0.6f;
                }
            }
            break;
        case 6:
            if ((_plsu_entrypoint_3(arg0->unk0) == -1) || (arg0->unk64_19 == 0)) {
                if (timer_reachedZero(&arg0->unk58) != 0) {
                    func_80102424(arg0, 5);
                }
            } else {
                arg0->unk58 = 0.6f;
            }
            break;
        case 7:
            if (func_80101DDC(arg0) != 0) {
                func_800FFA88(arg0->unk3C);
                arg0->unk3C = 0;
                func_80102424(arg0, 5);
            }
            break;
        case 8:
            if (func_80101DDC(arg0) != 0) {
                func_80102424(arg0, 5);
            }
            break;
    }
    _chbadshad_entrypoint_2(arg0, 1, arg0->scale * 2.4f, 0);
    *((u8*)arg0 + 0x65) = *((u8*)arg0 + 0x65) & 0xFFF7;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gobi/hailfire/func_8080032C_chgobihailfire.s")
#else
// NONMATCHING: temp register numbers only (t7 skipped by the original)
s32 func_8080032C_chgobihailfire(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* spawn;

    switch (arg1) {
    case 0x49:
        return func_80800538_chgobihailfire(arg0, arg2);
    case 0x3E:
        *(u8*)((u8*)arg0 + 0x65) |= 8;
        if (func_8008FCC8(arg0->unk0) == 1) {
            if (flag_getValue(0x171) == 0 && flag_getValue(0x4F2) != 0) {
                if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) != 7) {
                    func_80090658(1);
                    _capod_entrypoint_13(arg0->unk0, 0, 0x11, 0);
                    if (func_800C064C() == 0x12C3) {
                        func_800C067C(0x12C3);
                    }
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x12C4, 4, arg0->position, 0x38);
                    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800818_chgobihailfire);
                    func_80102424(arg0, 7);
                    func_80108B04(arg0, 0);
                    actor_disableCollision(arg0);
                    flag_setValueTrue(0x171);
                }
            } else if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) != 8) {
                func_80102424(arg0, 8);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800818_chgobihailfire);
            }
        }
        break;
    case 0xB:
        if (arg2 == 0x11) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x12C6, 0x44, arg0->position, 0x42);
            func_80090658(0);
            actor_enableCollision(arg0);
        }
        return 3;
    case 0x3D:
        spawn = func_801084B0(0x500, &arg0);
        func_80102FDC(spawn, arg0->scale);
        arg0->unk3C = spawn->unk0;
        func_80101EE4(arg0, 0);
        break;
    }
    return 0;
}
#endif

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
