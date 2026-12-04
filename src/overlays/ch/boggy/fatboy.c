#include "ch/boggy/fatboy.h"
#include "su/expression.h"
#include "su/baddieitem.h"
#include "su/deflect.h"
#include "su/baddiefind.h"
#include "su/baddietaxi.h"
#include "ch/boggy/kids.h"
#include "ch/baddiesetup.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDED00.h"
#include "core2/1EDFED0.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDB4D0.h"
#include "core2/1E99980.h"
#include "core2/1EA5180.h"
#include "core2/1EDA900.h"

extern ActorData D_80801120_chboggyfatboy;
extern ActorData D_808011DC_chboggyfatboy;
extern s16 D_808012A0_chboggyfatboy[];
extern s32 D_808012AC_chboggyfatboy[];
extern s32 D_808012BC_chboggyfatboy[];
extern s32 D_808012CC_chboggyfatboy[];
extern s32 D_808012E8_chboggyfatboy[];
extern s32 D_80801250_chboggyfatboy[];
extern s32 D_8080125C_chboggyfatboy[];
extern s32 D_80801264_chboggyfatboy[];
extern s32 D_80801290_chboggyfatboy[];

void func_80105230(Actor *, s32);
s32 func_800F640C(s32, s32);
s32 _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
s32 _subaddieaudioquick_entrypoint_4(Actor*, f32*, u32*, u32*);
void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);

ActorData *chboggyfatboy_entrypoint_0(void) {
    return &D_80801120_chboggyfatboy;
}

ActorData* chboggyfatboy_entrypoint_1()
{
    return &D_808011DC_chboggyfatboy;
}
s32 func_80800018_chboggyfatboy(Actor *arg0) {
    if (_chboggykids_entrypoint_0(arg0) == 0) {
        actor_mark_delete(arg0);
        return 0;
    }
    *(f32 *)&arg0->actorData[3] = 270.0f;
    if (flag_getValue(0x8E)) {
        return 0;
    }
    return 1;
}

void func_80800078_chboggyfatboy(Actor *arg0) {
    void *mem = actor_getAdditionalMem(arg0, 0);

    _subaddieitem_entrypoint_0((s32)((u8 *)mem + 0xC), 0x3CA, 0x190, 1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/fatboy/func_808000AC_chboggyfatboy.s")
#else
// NONMATCHING: frame 80 vs 96 (original has 16 spare bytes between id slot and vec arrays), call-arg li/move order, jump table label
extern s32 func_80800FE0_chboggyfatboy(Actor*);
extern void func_80800998_chboggyfatboy(Actor*);
extern void func_80800D84_chboggyfatboy(Actor*);
extern void func_80800E80_chboggyfatboy(Actor*);
extern s32 func_8010CAC0(f32*, u32);
extern f32 func_801028C4(Actor*, f32*, f32, f32, f32);
extern void func_80102BF8(Actor*, f32, f32, f32);
extern f32 func_80102D78(Actor*, f32*);
extern void func_801058C4(Actor*, s32, f32, u32);
extern void func_80105BAC(Actor*);
extern void func_80102424(Actor*, s32);
extern s32 func_80101DDC(Actor*);
extern s32 _subaddietaxi_entrypoint_1(Actor*, s32);
extern s32 _subaddietaxi_entrypoint_5(Actor*, s32);
extern s32 _subaddietaxi_entrypoint_9(Actor*, s32);
extern s32 _subaddietaxi_entrypoint_11(Actor*, s32);
extern s32 _subaddietaxi_entrypoint_12(Actor*, s32);
extern s32 _subaddietaxi_entrypoint_14(Actor*, s32);
extern s32 _subaddietaxi_entrypoint_15(Actor*, s32);
extern s32 D_80801128_chboggyfatboy[];
extern s32 D_80801224_chboggyfatboy[];
extern s32 D_80801148_chboggyfatboy[];

void func_808000AC_chboggyfatboy(Actor *arg0)
{
    u8 *mem;
    s32 flag;
    f32 sp4C[3];
    f32 sp40[3];
    s32 id;

    mem = actor_getAdditionalMem(arg0, 0);
    flag = 1;
    if (actor_getAdditionalMem(arg0, 1) != NULL) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    }
    switch (arg0->unk70_10) {
    case 1:
        if (flag_getValue(0xBA)) {
            if (flag_getValue(0xBB)) {
                arg0->unk74_30 = 1;
            } else if (func_80800FE0_chboggyfatboy((Actor*)0x3CA)) {
                if (func_8010CAC0(arg0->position, 0x320) == 0) {
                    arg0->unk74_30 = 0;
                }
            }
        }
        _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)D_80801224_chboggyfatboy, (s32)D_80801128_chboggyfatboy, 4);
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        ml_vec3s_to_vec3f(sp4C, (s16*)mem);
        if (func_801028C4(arg0, sp4C, 0.2f, 30.0f, 180.0f) < 40.0f) {
            func_80102424(arg0, 6);
        }
        break;
    case 6:
        ml_vec3s_to_vec3f(sp40, (s16*)mem);
        arg0->unk54 = func_80102D78(arg0, sp40);
        func_80102BF8(arg0, 0.2f, 30.0f, 180.0f);
        func_8010B990(arg0, 0x1005);
        if (func_800F0064(arg0->position, 100.0f, sp40)) {
            func_801058C4(arg0, ((s16*)mem)[3], *(f32*)&arg0->actorData[3], 1);
            func_80105BAC(arg0);
            func_80102424(arg0, 7);
        }
        break;
    case 7:
    case 8:
        break;
    case 9:
        flag = 0;
        break;
    case 10:
        arg0->unk54 = func_80102D78(arg0, func_80106790(arg0->unk3C)->position);
        func_80102BF8(arg0, 0.2f, 30.0f, 180.0f);
        flag = 0;
        if (_subaddietaxi_entrypoint_1(arg0, 1)) {
            flag_setValueTrue(0x8E);
            func_80102424(arg0, 0xC);
        }
        break;
    case 11:
        if (_subaddietaxi_entrypoint_11(arg0, 1) && _subaddietaxi_entrypoint_5(arg0, 1)) {
            _subaddietaxi_entrypoint_14(arg0, 1);
            func_80102424(arg0, 0xD);
        }
        flag = _subaddietaxi_entrypoint_12(arg0, 1);
        break;
    case 12:
        arg0->unk54 = func_80102D78(arg0, func_80106790(arg0->unk3C)->position);
        func_80102BF8(arg0, 0.2f, 30.0f, 180.0f);
        if (!arg0->unk64_20) {
            if (event_sendToActor(func_80106790(arg0->unk3C), 0x31, arg0->unk6C_9) > 0) {
                arg0->unk64_20 = 1;
            }
        }
        break;
    case 13:
        if (_subaddietaxi_entrypoint_15(arg0, 1)) {
            func_80102424(arg0, 1);
            actor_enableCollision(arg0);
        }
        break;
    case 14:
        func_80800D84_chboggyfatboy(arg0);
        if (func_80101DDC(arg0)) {
            func_80800998_chboggyfatboy(arg0);
            func_80102424(arg0, 5);
            _subaddieDll_entrypoint_4(arg0, 1);
        }
        break;
    case 15:
        if (_subaddieitem_entrypoint_3(arg0, 0, mem + 0xC)) {
            id = character_includedInTransformMask(character_getActiveIndex(), 0x200) ? 0x1111 : 0x1095;
            flag_setValueTrue(0xBB);
            _subaddiedialog_entrypoint_11(arg0->unk0, id, 0xE, arg0->position, 0x3B);
            func_80102424(arg0, 4);
        }
        break;
    }
    if (*(u32*)(mem + 8) >> 31) {
        if (func_800D9154((f32*)(mem + 0x20), 1.4f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801148_chboggyfatboy);
        }
    }
    func_80800E80_chboggyfatboy(arg0);
    _subaddietaxi_entrypoint_9(arg0, 1);
    if (flag) {
        _sudeflect_entrypoint_1(arg0->position, 100.0f, 0.0f, 70.0f, 10);
    }
}
#endif

void func_8080052C_chboggyfatboy(Actor *arg0) {
    func_80105834(arg0);
    func_80105230(arg0, 0);
    _sudeflect_entrypoint_0(arg0->position, 100.0f, 50.0f, 10);
    if (func_80105A5C(arg0) != 0) {
        if (func_800DA980(0x8C, 3) != 3) {
            event_sendToActorsOfType(0x13F, 0x4F, 0);
        }
        actor_mark_delete(arg0);
    }
}

void func_80800808_chboggyfatboy(Actor*, s32, s32);
void func_808009E0_chboggyfatboy(Actor*);
void func_80800AF0_chboggyfatboy(Actor*, s32);
void func_80800C5C_chboggyfatboy(Actor*, s32);
void func_80800F40_chboggyfatboy(Actor*);
void func_80800FAC_chboggyfatboy(Actor*);
s32 func_80800FE0_chboggyfatboy(Actor*);
extern void func_800C9C70(f32, u32, f32, u32, f32*, f32, f32);
extern void _gcdialogcamera_entrypoint_3(f32*, f32);
extern f32 D_80801234_chboggyfatboy[];
extern s32 D_80801244_chboggyfatboy[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/fatboy/func_808005AC_chboggyfatboy.s")
#else
// NONMATCHING: frame 48 vs 64 / spill slots, (u16)arg2 as lhu, return-value merge via v1 and tail block layout, jump table label
s32 func_808005AC_chboggyfatboy(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x3E:
        func_80800AF0_chboggyfatboy(arg0, arg2);
        return 1;
    case 0x44:
        func_80800C5C_chboggyfatboy(arg0, arg2);
        return 1;
    case 0x52:
        _gcdialogcamera_entrypoint_3(D_80801234_chboggyfatboy, arg0->scale);
        return 1;
    case 0x29:
        func_80800F40_chboggyfatboy(arg0);
        return 1;
    case 0x95:
        func_808009E0_chboggyfatboy(arg0);
        arg0->unk74_30 = flag_getValue(0xBA);
        return 1;
    case 0x2E:
        func_80800808_chboggyfatboy(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0xB8:
        switch ((u16)arg2) {
        case 1:
            if (flag_getValue(0xBA)) {
                if (func_80800FE0_chboggyfatboy((Actor*)0x3CA)) {
                    return 0x1093;
                }
                return 0x1092;
            }
            if (character_includedInTransformMask(character_getActiveIndex(), 0x200)) {
                return 0x110F;
            }
            return 0x1091;
        case 2:
            if (flag_getValue(0xBB)) {
                return 0x1096;
            }
            if (func_80800FE0_chboggyfatboy((Actor*)0x3CA)) {
                return 0x1093;
            }
            return 0x1092;
        }
        return 1;
    case 0x2D:
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801244_chboggyfatboy);
        func_800C9C70(1.0f, 0x525, 1.05f, 0x55F0, arg0->position, 200.0f, 3000.0f);
        return 1;
    case 0x30:
        return 3 - func_800DA980(0x8C, 3);
    case 0x2A:
        func_80800FAC_chboggyfatboy(arg0);
        return 1;
    case 0x2B:
    case 0x2C:
    case 0x2F:
    case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37: case 0x38:
    case 0x39: case 0x3A: case 0x3B: case 0x3C: case 0x3D:
    case 0x3F: case 0x40: case 0x41: case 0x42: case 0x43:
    case 0x45: case 0x46: case 0x47: case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C:
    case 0x4D: case 0x4E: case 0x4F: case 0x50: case 0x51:
    default:
        return 0;
    }
}
#endif

extern s32 D_80801128_chboggyfatboy[];
s32 _subaddiedialog_entrypoint_9(Actor*, s32, s32, s32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
s32 func_80800FE0_chboggyfatboy(Actor*);

void func_80800808_chboggyfatboy(Actor *arg0, s32 arg1, s32 arg2)
{
    void *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x1093:
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x108B, 0x4E, arg0->position, 0x3D);
        break;
    case 0x1095:
    case 0x1111:
        func_80102424(arg0, 1);
        break;
    case 0x108B:
        if (arg2 > 0) {
            func_80102424(arg0, 0xF);
            _subaddieitem_entrypoint_2((s32)mem + 0xC);
        } else {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1094, 0xE, arg0->position, 0x3D);
        }
        break;
    default:
        if (_subaddiedialog_entrypoint_9(arg0, arg1, (s32)D_80801128_chboggyfatboy, 4) == 1) {
            flag_setValueTrue(0xBA);
            if (func_80800FE0_chboggyfatboy((Actor*)0x3CA)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1093, 0xE, arg0->position, 0x3D);
            } else {
                func_800C01A8(0x64, 0);
                func_800C0850();
                func_80102424(arg0, 1);
            }
        } else {
            func_80102424(arg0, 1);
        }
        break;
    }
}

void func_80800978_chboggyfatboy(Actor* arg0)
{
    func_80800FAC_chboggyfatboy(arg0);
}

void func_80800998_chboggyfatboy(Actor *arg0) {
    void *mem = actor_getAdditionalMem(arg0, 0);
    Actor *p = func_80106790(arg0->unk3C);

    *(s16 *)((u8 *)mem + 6) = *(s32 *)((u8 *)p + 0x2C);
    ml_vec3f_to_vec3s((s16 *)mem, (f32 *)((u8 *)p + 0x18));
}

typedef struct {
    u8 pad78[0x78];
    u32 unk78_26 : 26;
    u32 unk78_5 : 1;
    u32 unk78_0 : 5;
} ActorUnk78;
s32 _chboggyfatboy_entrypoint_0();

void func_808009E0_chboggyfatboy(Actor *arg0)
{
    Actor *a;

    if (func_80800018_chboggyfatboy(arg0) == 0) {
        actor_mark_delete(arg0);
        return;
    }
    if (_subaddietaxi_entrypoint_13(arg0, 1, (s32*)_chboggyfatboy_entrypoint_0, 7) != 0) {
        func_80800078_chboggyfatboy(arg0);
        func_80102FDC(arg0, 1.0f);
    } else {
        if (((ActorUnk78*)arg0)->unk78_5) {
            actor_mark_delete(arg0);
            return;
        }
        func_80800078_chboggyfatboy(arg0);
        func_80102FDC(arg0, 1.0f);
    }

    a = _subaddiefind_entrypoint_2(0x13F, 0);
    arg0->unk3C = a ? a->unk0 : NULL;

    if (func_80800FE0_chboggyfatboy((Actor*)0x3CA)) {
        if (flag_getValue(0xBB) == 0) {
            flag_setValueFalse(0xBA);
        }
    }
    func_801088A8(arg0, 0x10002000, 0, 0);
}

void func_80800AF0_chboggyfatboy(Actor *arg0, s32 arg1) {
    if (flag_getValue(0xBB) != 0) {
        if (_subaddietaxi_entrypoint_2(arg0, 1) != 0) {
            func_80102424(arg0, 9);
        }
    }
}

void func_80800B38_chboggyfatboy(Actor *arg0, s32 *arg1, s32 arg2, s32 arg3) {
    if (flag_getValue(0x8E) == 0) {
        _chbaddiesetup_entrypoint_6(_subaddietaxi_entrypoint_16, arg0, arg1[0], arg1[1], arg1[2], arg2, arg3);
    }
}

s32 func_80800BA0_chboggyfatboy(s32 arg0, f32 *arg1, f32 *arg2) {
    Actor *a = _subaddiefind_entrypoint_2(0x13F, 0);

    if (a != NULL) {
        if ((s32)(*(u32 *)((u8 *)a + 0x70) >> 25) == func_800CBC3C(arg1) + 1) {
            ml_vec3f_copy(arg2, a->position);
            ml_translateAngleDist(arg2, a->rotation[1] - 45.0f, 180.0f);
            return 2;
        }
    }
    func_800C05B8(0x1097, 1, NULL, NULL, 0, 0, 0);
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/fatboy/func_80800C5C_chboggyfatboy.s")
#else
// NONMATCHING: register numbers only (t7/t8 vs t8/t9 in the unk5F set)
void func_80800C5C_chboggyfatboy(Actor *arg0, s32 arg1)
{
    f32 sp2C[3];
    Actor *a;
    s32 kind;

    func_80102FDC(arg0, 1.0f);
    kind = func_800CB3E0(arg1);
    switch (kind) {
    case 1:
        func_80102424(arg0, 1);
        actor_enableCollision(arg0);
        break;
    case 3:
        _subaddietaxi_entrypoint_10(arg0, arg1, 0xB);
        break;
    case 4:
        a = _subaddiefind_entrypoint_2(0x13F, 0);
        ml_vec3f_copy(sp2C, a->position);
        ml_translateAngleDist(sp2C, a->rotation[1] - 45.0f, 180.0f);
        actor_disableCollision(arg0);
        _subaddietaxi_entrypoint_0(arg0, arg1, sp2C, 0xA);
        break;
    case 6:
        _subaddiefind_entrypoint_2(0x13F, 0);
        func_80102424(arg0, 0xC);
        actor_disableCollision(arg0);
        ((u8*)arg0)[0x65] = ((u8*)arg0)[0x65] | 0x10;
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/fatboy/func_80800D84_chboggyfatboy.s")
#else
// NONMATCHING: register numbers only (t6/t7/t8 vs t7/t8/t9)
void func_80800D84_chboggyfatboy(Actor *arg0)
{
    u8 *mem;
    f32 sp38[3];
    f32 sp2C[3];

    mem = actor_getAdditionalMem(arg0, 0);
    if (func_80101E14(arg0, 0.8f)) {
        mem[8] |= 0x80;
    }
    if (_subaddieaudioquick_entrypoint_4(arg0, arg0->position, (u32*)D_80801250_chboggyfatboy, (u32*)D_80801290_chboggyfatboy) == 0) {
        if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, (u32*)D_8080125C_chboggyfatboy, 0.64f) == 0) {
            return;
        }
    }
    ml_vec3f_copy(sp38, arg0->position);
    sp38[1] += 120.0f;
    ml_vec3f_copy(sp2C, sp38);
    sp2C[1] -= 30.0f;
    func_800BBCB8(sp38, sp2C, 1.0f, 8, D_80801264_chboggyfatboy);
}
#endif

void func_80800E80_chboggyfatboy(Actor *arg0)
{
    if (func_801022E4(arg0) == 0x246) {
        if (func_80101E14(arg0, 0.0f)) {
            func_800C4B7C(D_808012A0_chboggyfatboy[rand_iBounded(0, 5)]);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012BC_chboggyfatboy);
        }
        if (func_80101E14(arg0, 0.5f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012CC_chboggyfatboy);
        }
        if (func_80101E4C(arg0, D_808012AC_chboggyfatboy)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012E8_chboggyfatboy);
        }
    }
}

void func_80800F40_chboggyfatboy(Actor *arg0) {
    if (actor_getAdditionalMem(arg0, 1) == 0) {
        _suexpression_entrypoint_7(arg0, 1, 0x3D);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 20.0f);
        _suexpression_entrypoint_17((s32)actor_getAdditionalMem(arg0, 1), 1000);
    }
}

void func_80800FAC_chboggyfatboy(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}

s32 func_80800FE0_chboggyfatboy(Actor *arg0) {
    s32 idx = character_getActiveIndex();

    if (!character_includedInTransformMask(idx, 0x201)) {
        return 0;
    }
    return func_800F640C(idx, (s32)arg0) > 0;
}
