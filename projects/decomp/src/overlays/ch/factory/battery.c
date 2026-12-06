#include "common.h"
#include "gc/cubesearch.h"
#include "ch/baddiesetup.h"
#include "core2/1EB3750.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDCA30.h"
#include "core2/1EA1DA0.h"
#include "core2/1EA4CD0.h"
#include "su/baddiedialog.h"
#include "su/baddietaxi.h"
#include "su/baddieskeleton.h"
#include "core2/1EB5980.h"
#include "core2/1EE27C0.h"
#include "su/baddieDll.h"
#include "su/baddierouteDll.h"
#include "ch/doormake.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x50];
    /* 0x50 */ s32 unk50;
    /* 0x54 */ u8 pad54[0x20];
    /* 0x74 */ u32 unk74;
} BatteryLocal;

extern void _subaddiefx_entrypoint_1(Actor*, void*);
extern void _chdoor_entrypoint_0(s32);
extern void _chdoor_entrypoint_1(Actor*, s32, s32);
extern s32 func_8010CA74(f32*, u32);
extern s32 _subaddietaxi_entrypoint_16();
extern s32 _gccubesearch_entrypoint_12(f32*, s32, f32*);

void func_80800050_chfactorybattery(Actor*, s32);
void func_80800760_chfactorybattery(Actor*);
s32 func_808001F8_chfactorybattery(Actor*);
void func_8080150C_chfactorybattery(Actor*);
void func_8080130C_chfactorybattery(Actor*, s32);
void func_80102FDC(Actor*, f32);
void func_800C8CB8(s32, f32[3]);
void func_800C8E84(s32, u32[3]);
void func_800C8FE0(s32, s32);
s32 func_800F3214(s32*, s32*, s32*, f32);
s32 func_8080000C_chfactorybattery(Actor*);
void func_808006E4_chfactorybattery(Actor*);
s32 func_80800558_chfactorybattery(Actor*);
void func_8010A3E8(Actor*, f32);
void _chdoormake_entrypoint_1(Actor*, f32, s32, s32);
void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);
extern s32 _chfactorybattery_entrypoint_0;
extern Vec3f D_80801B3C_chfactorybattery;
extern Vec3f D_80801B48_chfactorybattery;
extern Vec3f D_80801B54_chfactorybattery;
s32 func_80800678_chfactorybattery(Actor*);
s32 func_80800480_chfactorybattery(void);
s32 func_808004E8_chfactorybattery(void);
s32 func_80800444_chfactorybattery(void);
f32 func_80800580_chfactorybattery(f32*);

extern u32 D_80801B60_chfactorybattery[];
extern u32 D_80801B78_chfactorybattery[];
void func_800F4EC8(s32, f32*, f32, f32, f32);
extern s32 D_80801B88_chfactorybattery[];
void _subaddiefx_entrypoint_0(Actor*, s32, void*);
s32 _subaddietaxi_entrypoint_1(Actor*, s32);
s32 _subaddietaxi_entrypoint_11(Actor*, s32);
s32 _subaddietaxi_entrypoint_5(Actor*, s32);
void _subaddietaxi_entrypoint_9(Actor*, s32);
void* func_800CC63C(s32, s32);
void func_8010C3A8(Actor*, u32, f32);
void func_80102BAC(Actor*, f32, f32, f32);
f32 _subaddiejoy_entrypoint_3(Actor*);
s32 func_80102CCC(Actor*);
s32 func_8010BA80(Actor*, s32, s32);
s32 _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);

extern ActorData D_80801B34_chfactorybattery;
ActorData* chfactorybattery_entrypoint_0()
{
    return &D_80801B34_chfactorybattery;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/battery/func_8080000C_chfactorybattery.s")
#else
// NONMATCHING: the (arg+4) pointer is spilled to sp+0x1C before the call and reloaded; ours spills the raw arg and adds 4 after
s32 func_8080000C_chfactorybattery(Actor* arg0)
{
    f32 sp24[3];
    s32 ret;
    f32* pos;

    pos = arg0->position;
    ret = _gccubesearch_entrypoint_12(sp24, 0x28C, pos);
    ml_vec3f_copy(pos, sp24);
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/battery/func_80800050_chfactorybattery.s")
#else
// NONMATCHING: register numbers only (t7/t5/t0 vs t7/t4/t9 for the andi $s1,0x1FF temps, t2..t4 vs t1..t2 for the case-1 byte update); same instructions, order, frame
void func_80800050_chfactorybattery(Actor* arg0, s32 arg1)
{
    f32 sp24[3];

    switch (func_800CB3E0(arg1)) {
    case 1:
        arg0->unk6C_0 = arg1;
        func_80102FDC(arg0, 0.45f);
        func_8080130C_chfactorybattery(arg0, 6);
        *(u8*)((u8*)arg0 + 0x64) |= 1;
        break;
    case 3:
        arg0->unk6C_0 = arg1;
        func_80102FDC(arg0, 0.45f);
        _subaddietaxi_entrypoint_10(arg0, arg1, 4);
        break;
    case 4:
        arg0->rotation[1] = func_80800580_chfactorybattery(sp24);
        arg0->unk6C_0 = arg1;
        func_80102FDC(arg0, 0.45f);
        _subaddietaxi_entrypoint_0(arg0, arg1, sp24, 3);
        break;
    case 6:
        break;
    }
    if (arg0 != NULL) {
        if (arg0->unk6C_21 == 0) {
            arg0->unk6C_0 = arg1;
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/battery/func_8080019C_chfactorybattery.s")
#else
// NONMATCHING: passes a1 with move a1,a0 where the original reloads lw a1,40(sp); everything else identical
void func_8080019C_chfactorybattery(s32 arg0, s32* arg1, u32 arg2, Unk80132ED0* arg3)
{
    _chbaddiesetup_entrypoint_6(_subaddietaxi_entrypoint_16, (Actor*)arg0, arg1[0], arg1[1], arg1[2], arg2, arg3);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/battery/func_808001F8_chfactorybattery.s")
#else
// NONMATCHING: temp register numbers only (t7 vs t8 etc.); same instructions, order and frame
s32 func_808001F8_chfactorybattery(Actor* arg0)
{
    func_80102FDC(arg0, 0.45f);
    func_8010A3E8(arg0, 0.6f);
    if (*(s32*)((u8*)arg0 + 0x78) << 26 < 0) {
        if (func_80800678_chfactorybattery(arg0) != 0) {
            if (func_80800558_chfactorybattery(arg0) == 0) {
                if (_subaddietaxi_entrypoint_13(arg0, func_80800678_chfactorybattery(arg0), (s32*)&_chfactorybattery_entrypoint_0, 3)) {
                    *(u8*)((u8*)arg0 + 0x64) |= 1;
                } else {
                    actor_mark_delete(arg0);
                    return 0;
                }
            } else {
                actor_mark_delete(arg0);
                return 0;
            }
        } else {
            *(u8*)((u8*)arg0 + 0x64) &= 0xFFFE;
            *(u8*)((u8*)arg0 + 0x64) &= 0xE7;
            if (func_80800444_chfactorybattery()) {
                func_8080130C_chfactorybattery(arg0, 0xD);
            } else {
                actor_mark_delete(arg0);
                return 0;
            }
        }
    } else {
        if (func_80800678_chfactorybattery(arg0) != 0) {
            if (func_80800558_chfactorybattery(arg0) != 0) {
                actor_mark_delete(arg0);
                return 0;
            }
        } else {
            actor_mark_delete(arg0);
            return 0;
        }
    }
    func_808006E4_chfactorybattery(arg0);
    func_8080130C_chfactorybattery(arg0, (u32)*(u16*)((u8*)arg0 + 0x72) >> 10);
    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
    case 3:
    case 4:
    case 5:
    case 13:
        break;
    default:
        if (!arg0->unk70_25 || !arg0->unk70_4) {
            func_8080000C_chfactorybattery(arg0);
            _subaddieDll_entrypoint_1(arg0);
        }
        _subaddierouteDll_entrypoint_1(arg0);
        break;
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/battery/func_808003C0_chfactorybattery.s")
#else
// NONMATCHING: branch-likely vs plain branch and two return-1 paths folded into one; same calls/constants/arithmetic
s32 func_808003C0_chfactorybattery(Actor* arg0, f32* arg1, f32* arg2)
{
    if (func_80800444_chfactorybattery()) {
        return 1;
    }
    if (!func_808004E8_chfactorybattery()) {
        return 1;
    }
    func_80800580_chfactorybattery(arg2);
    if (ml_vec3f_distance(arg2, arg1) < 1000.0f) {
        return 2;
    }
    return 1;
}
#endif

s32 func_80800444_chfactorybattery(void)
{
    s32 val;

    val = func_80800480_chfactorybattery();
    if (val) {
        return flag_getValue(val);
    }
    return 0;
}

s32 func_80800480_chfactorybattery(void)
{
    switch (map_getCurrent()) {
    case 0x101:
        return 0x1B0;
    case 0x106:
        return 0x1B1;
    case 0x109:
        return 0x1B2;
    case 0x10B:
        return 0x1B3;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/battery/func_808004E8_chfactorybattery.s")
#else
// NONMATCHING: register names differ (v1/a0 vs t6..t9/v0) plus a trailing move v0,a0; same xori/sltiu/map_getCurrent chain
s32 func_808004E8_chfactorybattery(void)
{
    return map_getCurrent() == 0x101 || map_getCurrent() == 0x106
        || map_getCurrent() == 0x109 || map_getCurrent() == 0x10B;
}
#endif

s32 func_80800558_chfactorybattery(Actor* arg0)
{
    return flag_getValue(func_80800678_chfactorybattery(arg0) + 0x1B1);
}

f32 func_80800580_chfactorybattery(f32* arg0)
{
    switch (map_getCurrent()) {
    case 0x101:
        ml_vec3f_assign_value(arg0, 2521.0f, 750.0f, -2529.0f);
        return 310.0f;
    case 0x106:
        ml_vec3f_assign_value(arg0, 6303.0f, 1550.0f, -986.0f);
        return 180.0f;
    case 0x109:
        ml_vec3f_assign_value(arg0, -293.0f, 50.0f, 2634.0f);
        return 180.0f;
    case 0x10B:
        ml_vec3f_assign_value(arg0, 3678.0f, 350.0f, -1994.0f);
        return 90.0f;
    }
    return 0.0f;
}

s32 func_80800678_chfactorybattery(Actor* arg0)
{
    switch (arg0->unk6C_21) {
    case 0x51:
        return 3;
    case 0x5C:
        return 4;
    case 0x63:
        return 5;
    case 0x65:
        return 6;
    case 0:
        return arg0->unk6C_0;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/battery/func_808006E4_chfactorybattery.s")
#else
// NONMATCHING: stack slots 8 too low (sp+0x20/0x24 vs sp+0x28/0x2C), same instructions
void func_808006E4_chfactorybattery(Actor* arg0)
{
    BatteryLocal* s = (BatteryLocal*)arg0;
    f32 f;
    f32 sp28[2];

    f = func_80103EAC(arg0);
    sp28[0] = f + f;
    f = func_80103EAC(arg0);
    sp28[1] = f * 4.0f;
    s->unk50 = func_800C8A98();
    if (s->unk50) {
        func_800C8F64(s->unk50, 3);
        func_800C8D4C(s->unk50, sp28);
        func_800C8FE0(s->unk50, 0);
    }
}
#endif

void func_80800760_chfactorybattery(Actor* arg0)
{
    Vec3f sp5C;
    Vec3f sp50;
    Vec3f sp44;
    Vec3f sp38;
    Vec3f sp2C;

    if (!_subaddieskeleton_entrypoint_2(arg0->unk0, 4, sp5C.f)) {
        return;
    }
    if (!((BatteryLocal*)arg0)->unk50) {
        return;
    }
    if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 1
        || ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 9) {
        sp50 = D_80801B3C_chfactorybattery;
        func_800C8CB8(((BatteryLocal*)arg0)->unk50, sp5C.f);
        func_800C8E84(((BatteryLocal*)arg0)->unk50, (u32*)sp50.f);
        func_800C8FE0(((BatteryLocal*)arg0)->unk50, 1);
    } else if (arg0->unk79_4) {
        sp38 = D_80801B48_chfactorybattery;
        sp2C = D_80801B54_chfactorybattery;
        func_800F3214(sp44.f, sp38.f, sp2C.f, rand_fBounded(0.7f, 1.0f));
        func_800C8CB8(((BatteryLocal*)arg0)->unk50, sp5C.f);
        func_800C8E84(((BatteryLocal*)arg0)->unk50, (u32*)sp44.f);
        func_800C8FE0(((BatteryLocal*)arg0)->unk50, 1);
    } else {
        func_800C8FE0(((BatteryLocal*)arg0)->unk50, 0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/battery/func_808008C8_chfactorybattery.s")
#else
// NONMATCHING: jump table .rodata label only
void func_808008C8_chfactorybattery(Actor* arg0)
{
    switch (arg0->unk70_10) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 9:
        arg0->unk79_4 = 0;
        break;
    case 5:
    case 7:
    case 10:
    case 13:
        arg0->unk79_4 = rand_iBounded(1, 4);
        break;
    case 8:
    case 11:
    case 12:
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/battery/func_80800948_chfactorybattery.s")
#else
// NONMATCHING: jump table .rodata label only
void func_80800948_chfactorybattery(Actor* arg0)
{
    switch (arg0->unk70_10) {
    case 6:
    case 8:
    case 10:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801B60_chfactorybattery, 0.5f);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 9:
        break;
    }
    if (arg0->unk79_4) {
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80801B78_chfactorybattery);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/battery/func_808009C8_chfactorybattery.s")
#else
// NONMATCHING: frame 56 vs 48 (float spill slot sp+48 vs 40), jump table .rodata label
void func_808009C8_chfactorybattery(Actor* arg0)
{
    s32 idx;
    f32 f;

    switch (arg0->unk70_10) {
    case 1:
    case 4:
    case 5:
    case 9:
    case 13:
        idx = character_getActiveIndex();
        f = func_80103EF4(arg0);
        func_800F4EC8(idx, arg0->position, f, 0.0f, func_80103EAC(arg0) * 0.25f);
        break;
    case 8:
    case 10:
        if (arg0->unk79_4 == 0) {
            idx = character_getActiveIndex();
            f = func_80103EF4(arg0);
            func_800F4EC8(idx, arg0->position, f, 0.0f, func_80103EAC(arg0) * 0.25f);
        }
        break;
    case 2:
    case 3:
    case 6:
    case 7:
    case 11:
    case 12:
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/battery/func_80800AB8_chfactorybattery.s")
#else
// NONMATCHING: frame 80 vs 72, spill slots, registers, mul.s operand order, rodata labels; extra andi 0xFFFF on the u16 state arg (value is a 9-bit field, no effect) because header proto says u16
void func_80800AB8_chfactorybattery(Actor* arg0)
{
    f32 sp4C;
    void* sp48;
    f32 sp40;
    f32 sp3C;
    f32 sp30;
    f32 f14;

    switch (arg0->unk70_10) {
    case 1:
        _subaddiefx_entrypoint_0(arg0, 4, actor_getAdditionalMem(arg0, 0));
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            func_8080130C_chfactorybattery(arg0, 6);
        }
        break;
    case 3:
        if (_subaddietaxi_entrypoint_1(arg0, func_80800678_chfactorybattery(arg0))) {
            func_8080130C_chfactorybattery(arg0, 5);
        }
        break;
    case 4:
        if (_subaddietaxi_entrypoint_11(arg0, func_80800678_chfactorybattery(arg0))) {
            if (_subaddietaxi_entrypoint_5(arg0, func_80800678_chfactorybattery(arg0))) {
                func_8080130C_chfactorybattery(arg0, 6);
            }
        }
        break;
    case 6:
        sp4C = func_800F3780(func_80101F24(arg0), D_80801B88_chfactorybattery, 4);
        sp48 = actor_getAdditionalMem(arg0, 1);
        if (_subaddierouteDll_entrypoint_4(arg0)) {
            if (func_8010C500(arg0)) {
                sp40 = func_800F1DF4(func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1), arg0->position);
                arg0->unk54 = func_8010CD50(arg0, character_getActiveIndex()) - 180.0f;
                if (sp40 + 90.0f < arg0->unk54) {
                    arg0->unk54 = sp40 + 90.0f;
                } else if (arg0->unk54 < sp40 - 90.0f) {
                    arg0->unk54 = sp40 - 90.0f;
                }
            } else {
                _subaddierouteDll_entrypoint_6(arg0, sp48, arg0->unk74_7, 0x3F, 0.4f, 0x14, 0x28);
            }
            _subaddierouteDll_entrypoint_7(arg0, sp48, arg0->rotation[1], arg0->unk54, 200.0f, 0x4803);
            arg0->unk74_7 = *(u16*)((u8*)sp48 + 6);
        }
        _subaddierouteDll_entrypoint_5(arg0, sp48, arg0->unk74_7, 0.3f, 1.0f, 300.0f * sp4C);
        func_8010C3A8(arg0, 0x305425, sp4C);
        break;
    case 7:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            func_8080130C_chfactorybattery(arg0, 6);
        }
        break;
    case 10:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            func_8080130C_chfactorybattery(arg0, 8);
        }
    case 8:
        if (arg0->unk64_20) {
            if (_subaddiejoy_entrypoint_6(arg0, 1)) {
                if (timer_reachedZero_dupe(&arg0->unk58)) {
                    arg0->unk64_20 = 0;
                    arg0->unk79_4 = 0;
                    arg0->unk58 = 1.0f;
                } else {
                    arg0->unk79_4 = rand_iBounded(1, 4);
                }
            } else {
                arg0->unk79_4 = 0;
            }
        } else if (timer_reachedZero_dupe(&arg0->unk58)) {
            if (_subaddiejoy_entrypoint_6(arg0, 1)) {
                arg0->unk64_20 = 1;
                arg0->unk58 = 2.0f;
                arg0->unk79_4 = rand_iBounded(1, 4);
            }
        }
        sp3C = 600.0f * _subaddiejoy_entrypoint_3(arg0);
        if (func_80101F24(arg0) > 0.5f) {
            if (func_80102CCC(arg0) == 0) {
                func_80102BAC(arg0, 1.5f, 1.0f, 20.0f);
            } else {
                if (func_80101F24(arg0) > 0.5f) {
                    sp30 = func_80101F24(arg0) - 0.5f;
                    f14 = sp30 + sp30;
                } else {
                    f14 = 0.0f;
                }
                *(f32*)((u8*)arg0 + 0x24) = func_80013970(f14 * 180.0f) * sp3C;
                func_8010BA80(arg0, 0x201005, 0x20);
            }
        }
        break;
    case 9:
        _subaddiefx_entrypoint_0(arg0, 4, actor_getAdditionalMem(arg0, 0));
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            func_8080130C_chfactorybattery(arg0, 8);
        }
        break;
    case 5:
    case 13:
        sp30 = func_80103EAC(arg0);
        if (func_8010C9FC(arg0->position, (s32)sp30, (s32)func_80103EF4(arg0), 0)) {
            event_sendToActor(arg0, 0x3E, 0);
        }
        break;
    case 2:
    case 11:
    case 12:
        break;
    }
    func_808009C8_chfactorybattery(arg0);
    func_80800948_chfactorybattery(arg0);
    func_808008C8_chfactorybattery(arg0);
    func_80800760_chfactorybattery(arg0);
    _subaddietaxi_entrypoint_9(arg0, func_80800678_chfactorybattery(arg0));
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/battery/func_80801040_chfactorybattery.s")
#else
// NONMATCHING: constant 1 kept in v1 vs reloaded in at (register/schedule in the a1==1 test), jump table .rodata labels
s32 func_80801040_chfactorybattery(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x3E:
        switch (arg0->unk70_10) {
        case 1:
        case 4:
        case 9:
            if (_subaddietaxi_entrypoint_2(arg0, func_80800678_chfactorybattery(arg0))) {
                func_8080130C_chfactorybattery(arg0, 2);
            }
            return 1;
        case 6:
        case 7:
            func_8080130C_chfactorybattery(arg0, 7);
            return 1;
        case 8:
        case 10:
            if (arg0->unk79_4) {
                func_8080130C_chfactorybattery(arg0, 10);
            }
            return 1;
        case 5:
        case 13:
            func_800F7A2C(character_getActiveIndex(), 5, arg0->position);
            return 1;
        case 2:
        case 3:
        case 11:
        case 12:
        default:
            return 1;
        }
    case 0x40:
        switch (arg0->unk70_10) {
        case 1:
        case 6:
            func_8080130C_chfactorybattery(arg0, 1);
            return 1;
        case 8:
        case 9:
        case 10:
            func_8080130C_chfactorybattery(arg0, 9);
            return 1;
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
        default:
            return 1;
        }
    case 1:
        if (arg0->unk70_10 == 1 || arg0->unk70_10 == 6 || arg0->unk70_10 == 7) {
            func_8080130C_chfactorybattery(arg0, 8);
        }
        return 1;
    case 2:
        func_80107070(arg0, 1);
        return 1;
    case 0x1F:
        func_801015D0(arg0);
        func_800DF744(3, arg0->unk79_4);
        return 1;
    case 0x44:
        func_80800050_chfactorybattery(arg0, arg2);
        return 1;
    case 0x29:
        *(s16*)((u8*)arg0->unk0 + 0x20) = (s16)(func_8010A40C(arg0) * 120.0f);
        return 1;
    case 0x95:
        func_808001F8_chfactorybattery(arg0);
        return 1;
    case 0x4D:
        func_8080000C_chfactorybattery(arg0);
        switch (arg0->unk70_10) {
        case 3:
        case 4:
        case 5:
        case 13:
            break;
        default:
            _subaddieDll_entrypoint_1(arg0);
            _subaddierouteDll_entrypoint_1(arg0);
            break;
        }
        return 1;
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x2A:
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3F:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    default:
        return 0;
    }
}
#endif

void func_8080130C_chfactorybattery(Actor* arg0, s32 arg1)
{
    s32 flag;

    switch (arg1) {
    case 1:
    case 9:
        arg0->unk79_4 = 0;
        arg0->unk58 = 6.0f;
        break;
    case 6:
        *(f32*)((u8*)arg0 + 0x24) = 800.0f;
        if (actor_getAdditionalMem(arg0, 0) == 0) {
            func_80100074(arg0, 0, 8);
        }
        if (actor_getAdditionalMem(arg0, 1) == 0) {
            func_80100074(arg0, 1, 0xC);
            _subaddierouteDll_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 1), arg0->position);
        }
        if (actor_getAdditionalMem(arg0, 0)) {
            _subaddiefx_entrypoint_1(arg0, actor_getAdditionalMem(arg0, 0));
        }
        break;
    case 7:
    case 10:
        func_800F7A2C(character_getActiveIndex(), 5, arg0->position);
        arg0->unk58 = 1.0f;
        break;
    case 8:
        arg0->unk64_20 = 0;
        arg0->unk79_4 = 0;
        arg0->unk58 = 0.0f;
        if (actor_getAdditionalMem(arg0, 0)) {
            _subaddiefx_entrypoint_1(arg0, actor_getAdditionalMem(arg0, 0));
        }
        break;
    case 5:
        flag = func_80800480_chfactorybattery();
        if (flag) {
            flag_setValueTrue(flag);
            flag_setValueTrue(func_80800678_chfactorybattery(arg0) + 0x1B1);
        }
    case 13:
        actor_disableCollision(arg0);
        break;
    case 2:
    case 3:
    case 4:
    case 11:
    case 12:
        break;
    }
    func_80102424(arg0, arg1);
}

void func_808014C0_chfactorybattery(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 0)) {
        _subaddiefx_entrypoint_1(arg0, actor_getAdditionalMem(arg0, 0));
    }
}

extern ActorData D_80801BA8_chfactorybattery;
ActorData* chfactorybattery_entrypoint_1()
{
    return &D_80801BA8_chfactorybattery;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/battery/func_8080150C_chfactorybattery.s")
#else
// NONMATCHING: f32 local sits at sp+0x2C not sp+0x28 (same 0x30 frame) plus register numbers in the trailing flag block; same calls/constants/order
void func_8080150C_chfactorybattery(Actor* arg0)
{
    f32 f;

    switch (map_getCurrent()) {
    case 0x101:
        func_80103140(arg0, 0x87F, 0);
        _chdoormake_entrypoint_1(arg0, -90.0f, 0x4C, func_80800480_chfactorybattery());
        _chdoormake_entrypoint_9(arg0, 0, 6, 0x10);
        break;
    case 0x106:
        f = func_80103EF4(arg0);
        _chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, f * 0.75f, 0x44, func_80800480_chfactorybattery());
        _chdoormake_entrypoint_9(arg0, 0, 3, 0x10);
        break;
    case 0x109:
        f = func_80103EF4(arg0);
        _chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, f * 0.75f, 0x44, func_80800480_chfactorybattery());
        _chdoormake_entrypoint_9(arg0, 0, 1, 0x10);
        break;
    case 0x10B:
        f = func_80103EF4(arg0);
        _chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, f * 0.75f, 0x44, func_80800480_chfactorybattery());
        _chdoormake_entrypoint_9(arg0, 0, 1, 0x10);
        break;
    }
    _chdoormake_entrypoint_8(arg0, 4);
    _chdoormake_entrypoint_5(arg0, 3.0f);
    _chdoormake_entrypoint_6(arg0, 1.0f);
    if (flag_getValue(func_80800480_chfactorybattery())) {
        *(u8*)((u8*)arg0 + 0x74) |= 0x40;
        arg0->unk74_29 = arg0->unk74_30;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/battery/func_80801728_chfactorybattery.s")
#else
// NONMATCHING: register numbers only (t6..t8 / t0..t2 vs t7..t9 / t1..t4); same loads, stores, constants, calls
void func_80801728_chfactorybattery(Actor* arg0)
{
    if (!flag_getValue(0x343)) {
        if (func_8010CA74(arg0->position, 0x2EE)) {
            if (!flag_getValue(func_80800480_chfactorybattery())) {
                flag_setValueTrue(0x343);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1352, 6, arg0->position, 0);
                *(u8*)((u8*)arg0 + 0x74) |= 0x40;
            }
        }
    }
    if (!arg0->unk74_29) {
        if (flag_getValue(func_80800480_chfactorybattery())) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1353, 6, arg0->position, 0);
            *(u8*)((u8*)arg0 + 0x74) |= 0x20;
        }
    }
    _chdoor_entrypoint_0((s32)arg0);
}
#endif

void func_80801804_chfactorybattery(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x95) {
        if (map_getCurrent() == 0x101) {
            func_80103140(arg0, 0x87F, 0);
        }
        _chdoor_entrypoint_1(arg0, arg1, arg2);
    } else {
        _chdoor_entrypoint_1(arg0, arg1, arg2);
    }
}

extern ActorData D_80801BF0_chfactorybattery;
ActorData* chfactorybattery_entrypoint_2()
{
    return &D_80801BF0_chfactorybattery;
}
