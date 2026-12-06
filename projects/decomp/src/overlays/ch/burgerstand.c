#include "ch/burgerstand.h"
#include "core2/1E691A0.h"
#include "core2/1EDA900.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE1510.h"
#include "core2/1EC8070.h"
#include "gl/cutDll.h"
#include "su/baddiefind.h"
#include "su/baddiefade.h"
#include "su/baddiedialog.h"
#include "su/baddieaudioquick.h"
#include "su/expression.h"
#include "core2/1EC3810.h"
#include "ch/doormake.h"
#include "ca/pod.h"
#include "core2/1E93440.h"
#include "core2/1EDFED0.h"
#include "core2/1EAAD80.h"
#include "core2/1ED4E30.h"
#include "core2/1ECE0B0.h"
#include "gc/dialogcamera.h"

void func_8008FC9C(s32);
s32 _subaddieskeleton_entrypoint_3(Unk80132ED0*, s32, f32*);
void func_800F4EC8(s32, f32*, f32, f32, f32);

s32 _chswitch_entrypoint_10(Actor*, s32);

void func_808000C4_chburgerstand(Actor* arg0);
void func_808004DC_chburgerstand(Actor* arg0);
void func_808005AC_chburgerstand(Actor* arg0);
void func_808007A0_chburgerstand(Actor* arg0, s32 arg1, s32 arg2);
void func_8080087C_chburgerstand(Actor* arg0, s32 arg1, s32 arg2);
void func_808009CC_chburgerstand(Actor* arg0);
void func_80800754_chburgerstand(Actor* arg0);

typedef struct {
    u8 pad0[0x18];
    f32 unk18[3];
} BurgerStandVec;

extern f32 D_80800E14_chburgerstand[];
extern f32 D_80800BC0_chburgerstand[];
extern u32 D_80800D7C_chburgerstand;
extern u32 D_80800D88_chburgerstand;
extern u32 D_80800D94_chburgerstand;
extern u32 D_80800D60_chburgerstand;
extern u32 D_80800D6C_chburgerstand;
extern u32 D_80800DA0_chburgerstand;
extern u32 D_80800DAC_chburgerstand;
extern u32 D_80800DB8_chburgerstand;
extern u32 D_80800DCC_chburgerstand;
extern f32 D_80800DDC_chburgerstand;
extern s32 D_80800DEC_chburgerstand;
extern u32 D_80800D48_chburgerstand;

extern ActorData D_80800C28_chburgerstand;
ActorData* chburgerstand_entrypoint_0()
{
    return &D_80800C28_chburgerstand;
}
extern ActorData D_80800C70_chburgerstand;
ActorData* chburgerstand_entrypoint_1()
{
    return &D_80800C70_chburgerstand;
}
extern ActorData D_80800CB8_chburgerstand;
ActorData* chburgerstand_entrypoint_2()
{
    return &D_80800CB8_chburgerstand;
}
extern ActorData D_80800D00_chburgerstand;
ActorData* chburgerstand_entrypoint_3()
{
    return &D_80800D00_chburgerstand;
}
void func_80800030_chburgerstand(Actor* arg0)
{
    Actor* actor;

    if (_glcutDll_entrypoint_20() != 0)
    {
        func_80102424(arg0, 4);
    }
    else
    {
        arg0->unk64_16 = flag_getValue(FLAG_09F_UNK);
    }
    func_80103110(arg0, arg0->unk64_16);
    actor = _subaddiefind_entrypoint_2(0x32F, 0);
    if (actor != NULL)
    {
        ml_vec3f_copy(((BurgerStandVec*)arg0)->unk18, actor->position);
        ((BurgerStandVec*)arg0)->unk18[1] = arg0->position[1];
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/burgerstand/func_808000C4_chburgerstand.s")
#else
// NONMATCHING: switch value loaded into $v0 instead of $v1; all else identical
void func_808000C4_chburgerstand(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1) != 0)
    {
        _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
        if (func_801022E4(arg0) != 0xDC || func_80102320(arg0, 0.32f, 0.95f) == 0)
        {
            _suexpression_entrypoint_18((s32)actor_getAdditionalMem(arg0, 1), 1);
        }
    }
    func_800F4EC8(character_getActiveIndex(), ((BurgerStandVec*)arg0)->unk18, 300.0f, -10.0f, 260.0f);
    switch (arg0->unk70_10)
    {
        case 1:
            func_808004DC_chburgerstand(arg0);
            func_808005AC_chburgerstand(arg0);
            func_80800754_chburgerstand(arg0);
            break;
        case 2:
            func_808004DC_chburgerstand(arg0);
            func_808005AC_chburgerstand(arg0);
            break;
        case 3:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800D48_chburgerstand, 0.7f);
            if (func_80101DDC(arg0) != 0)
            {
                inventory_addValue(0x4B, 5 - inventory_getValue(0x4B));
                func_800FC660(0xE);
                func_80102424(arg0, 1);
                func_800FFA88(arg0->unk3C);
                arg0->unk3C = NULL;
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x10FE, 6, arg0->position, 0x51);
            }
            break;
        case 4:
            func_808004DC_chburgerstand(arg0);
            func_808005AC_chburgerstand(arg0);
            break;
    }
}
#endif

void func_80800284_chburgerstand(Actor* arg0)
{
    func_80800720_chburgerstand(arg0);
}

extern f32 D_80800D50_chburgerstand[];
void func_808006B4_chburgerstand(Actor* arg0);
void func_80800940_chburgerstand(Actor* arg0);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/burgerstand/func_808002A4_chburgerstand.s")
#else
// NONMATCHING: arg0 in a3 with stack spill instead of s0; frame size; branch layout of 0xB8 case
s32 func_808002A4_chburgerstand(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x2E:
        func_808007A0_chburgerstand(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0x2F:
        func_8080087C_chburgerstand(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0x32:
        func_80090734(2, arg0->position);
        return 1;
    case 0x3D:
        func_80800940_chburgerstand(arg0);
        return 1;
    case 0x52:
        _gcdialogcamera_entrypoint_3(D_80800D50_chburgerstand, arg0->scale);
        return 1;
    case 0xA:
        arg0->unk64_16 = 1;
        func_80102424(arg0, 2);
        func_80101EE4(arg0, 0);
        func_80103110(arg0, 1);
        if (arg0->unk3C) {
            func_80106790(arg0->unk3C)->unk64_16 = arg0->unk64_16;
        }
        _capod_entrypoint_13(arg0->unk0, 0, 0x11, 0x30);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x10DF, 4, arg0->position, 0x50);
        return 1;
    case 0x29:
        func_808006B4_chburgerstand(arg0);
        return 1;
    case 0x2A:
        func_80800720_chburgerstand(arg0);
        return 1;
    case 0x95:
        if (inventory_getValue(0x4B) == 0) {
            func_80108B04(arg0, 0);
        }
        return 1;
    case 0xB8:
        if ((arg2 & 0xFFFF) == 1) {
            if (arg0->unk3C) {
                return 0x10AB;
            }
            return 0x10AC;
        }
        if ((arg2 & 0xFFFF) == 2) {
            if (arg0->unk3C) {
                return 0x1106;
            }
            return 0x1107;
        }
        return 0;
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x30:
    case 0x31:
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
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    default:
        return 0;
    }
}
#endif

void func_808004DC_chburgerstand(Actor* arg0)
{
    f32* pos;

    pos = arg0->position;
    _subaddieaudioquick_entrypoint_3(arg0, pos, &D_80800D7C_chburgerstand, 0.02f);
    _subaddieaudioquick_entrypoint_3(arg0, pos, &D_80800D88_chburgerstand, 0.04f);
    _subaddieaudioquick_entrypoint_3(arg0, pos, &D_80800D94_chburgerstand, 0.11f);
    _subaddieaudioquick_entrypoint_4(arg0, pos, &D_80800D60_chburgerstand, &D_80800DAC_chburgerstand);
    _subaddieaudioquick_entrypoint_4(arg0, pos, &D_80800D6C_chburgerstand, &D_80800DB8_chburgerstand);
    _subaddieaudioquick_entrypoint_4(arg0, pos, &D_80800DA0_chburgerstand, &D_80800DCC_chburgerstand);
}

void func_808005AC_chburgerstand(Actor* arg0)
{
    f32 sp34[3];
    s32 sp30;

    if (func_80101E4C(arg0, &D_80800DDC_chburgerstand) != 0)
    {
        if (_subaddieskeleton_entrypoint_3(arg0->unk0, 4, sp34) != 0)
        {
            sp34[1] -= 30.0f;
            sp30 = func_800BABB8(0, sp34, NULL, arg0->scale, &D_80800DEC_chburgerstand);
            func_800BA994((unkStruct800BA198*)sp30, 0x2D, (s16)(s32)(arg0->rotation[1] - 50.0f), (s16)(s32)(arg0->scale * 10.0f), 0x3C, (s16)(s32)(arg0->rotation[1] + 50.0f), (s16)(s32)(arg0->scale * 20.0f));
            func_800BA22C(sp30, 3);
        }
    }
}

void func_808006B4_chburgerstand(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1) == 0)
    {
        _suexpression_entrypoint_7(arg0, 1, 0x50);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 50.0f, 20.0f);
        _suexpression_entrypoint_17((s32)actor_getAdditionalMem(arg0, 1), 0x3E8);
    }
}

void func_80800720_chburgerstand(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
void func_80800754_chburgerstand(Actor* arg0)
{
    if (_subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)D_80800E14_chburgerstand, (s32)D_80800BC0_chburgerstand, 5) != 0)
    {
        func_80090734(1, arg0->position);
    }
}

void func_808007A0_chburgerstand(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
        case 0x10DF:
            _capod_entrypoint_14();
            func_80102424(arg0, 1);
            break;
        case 0x10FE:
            func_8008FC9C(0);
            func_80102424(arg0, 1);
            break;
        default:
            if (arg0->unk3C != NULL && _subaddiedialog_entrypoint_9(arg0, arg1, (s32)D_80800BC0_chburgerstand, 5) == 2)
            {
                func_80102424(arg0, 3);
                func_80102424(func_80106790(arg0->unk3C), 2);
            }
            else
            {
                func_80102424(arg0, 1);
                func_80090708(0);
            }
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/burgerstand/func_8080087C_chburgerstand.s")
#else
// NONMATCHING: frame 8 bytes too small and both stack arrays 8 bytes low; rest identical
void func_8080087C_chburgerstand(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp34[3];
    f32 sp28[3];

    if (arg0->unk3C != NULL && _subaddiedialog_entrypoint_9(arg0, arg1, (s32)D_80800BC0_chburgerstand, 5) == 2)
    {
        func_8010D254(sp28);
        ml_vec3f_copy(sp34, arg0->position);
        ml_translateAngleDist(sp34, arg0->rotation[1], 340.0f);
        if (ml_vec3f_distance(sp28, sp34) > 50.0f)
        {
            func_80090708(0);
            func_8008F8B0();
            func_8008F904(func_8010D5DC, arg0->unk0);
            func_8008F990((s32)sp34, 170.0f);
        }
    }
}
#endif

void func_80800940_chburgerstand(Actor* arg0)
{
    Actor* actor;
    f32 sp20[3];

    actor = func_801084B0(0x32C, &arg0);
    func_80102FDC(actor, arg0->scale);
    _subaddiefade_entrypoint_9(arg0, (s32*)sp20);
    _subaddiefade_entrypoint_11(actor, (s32*)sp20);
    arg0->unk3C = actor->unk0;
    actor->unk64_16 = arg0->unk64_16;
}

void func_808009C4_chburgerstand(s32 arg0) 
{
}
void func_808009CC_chburgerstand(Actor* arg0)
{
    s32 sp2C;

    if (map_getCurrent() == MAP_124_WW_SAUCER_OF_PERIL)
    {
        func_8010A624(arg0);
    }
    arg0->position[1] -= 225.0f;
    if (_glcutDll_entrypoint_20() != 0)
    {
        sp2C = -1;
        func_80101FDC(arg0, 4);
    }
    else
    {
        sp2C = FLAG_09F_UNK;
    }
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 225.0f, 0x20, sp2C) != 0)
    {
        _chdoormake_entrypoint_5(arg0, 2.0f);
        _chdoormake_entrypoint_5(arg0, 2.0f);
        _chdoormake_entrypoint_8(arg0, 3);
    }
}

void func_80800A8C_chburgerstand(s32 arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_09F_UNK);
    _chswitch_entrypoint_9(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/burgerstand/func_80800AB8_chburgerstand.s")
#else
// NONMATCHING: return value kept in $v1 then copied to $v0; epilogue branch placement
s32 func_80800AB8_chburgerstand(Actor* arg0, s32 arg1)
{
    s32 ret;

    if (arg1 == 7)
    {
        event_sendToActorsOfType(0x32F, 7, 0);
        event_sendToActorsOfType(0x32B, 0xA, 0);
        ret = 1;
    }
    else
    {
        ret = _chswitch_entrypoint_10(arg0, arg1);
    }
    return ret;
}
#endif
