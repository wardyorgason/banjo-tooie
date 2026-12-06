#include "ch/mrsboggy.h"
#include "su/expression.h"
#include "ca/pod.h"
#include "gc/dialogcamera.h"
#include "core2/1EB3750.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDED00.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "su/baddieDll.h"
#include "core2/1EA9160.h"
#include "core2/1EDC7B0.h"
#include "su/deflect.h"
#include "gl/splinefind.h"

extern s32 D_80800A58_chmrsboggy;
void func_80800878_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2, Unk80132ED0* arg3);
void func_80800790_chmrsboggy(Actor* arg0);

extern s32 D_80800A20_chmrsboggy;
extern f32 D_80800A80_chmrsboggy[];
extern s32 D_80800B30_chmrsboggy;
void func_80105BAC(Actor*);

typedef struct {
    /* 0x00 */ u8 pad0[0x28];
    /* 0x28 */ s32 unk28;
} MrsBoggyLocal;

s32 func_80800990_chmrsboggy(void);
void func_808007CC_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2);

extern ActorData D_80800AD8_chmrsboggy;
ActorData* chmrsboggy_entrypoint_0()
{
    return &D_80800AD8_chmrsboggy;
}
void func_8080000C_chmrsboggy(Actor* arg0)
{
    if (func_800DA980(0x8C, 3) == 3) {
        if (flag_getValue(0x1CD)) {
            actor_mark_delete(arg0);
            return;
        }
        flag_setValueFalse(0x8B);
        func_80102424(arg0, 6);
    }
    func_80105A9C(arg0, 350.0f);
    func_80105BAC(arg0);
}

extern s32 D_80800B20_chmrsboggy;
void func_80105230(Actor*, s32);
void func_80800568_chmrsboggy(Actor*);
void func_80800910_chmrsboggy(Actor*, s32, s32);
u32 character_getActiveIndex(void);
void func_800F82D4(s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mrsboggy/func_80800088_chmrsboggy.s")
#else
// NONMATCHING: D_80800A58 address spilled to stack vs re-materialised; frame size; jtbl label
void func_80800088_chmrsboggy(Actor* arg0)
{
    f32* pos = arg0->position;
    s32 v;

    _sudeflect_entrypoint_1(pos, 200.0f, 0.0f, 100.0f, 10);
    if (_suexpression_entrypoint_20(arg0)) {
        _suexpression_entrypoint_10((u32*)_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    }
    switch (arg0->unk70_10) {
    case 1:
        func_80800568_chmrsboggy(arg0);
        break;
    case 6:
        v = _subaddiedialog_entrypoint_8(arg0, pos, &D_80800B20_chmrsboggy, &D_80800A58_chmrsboggy, 5);
        if (v != 0) {
            if (_subaddiedialog_entrypoint_9(arg0, v, &D_80800A58_chmrsboggy, 5) != 3) {
                func_808007CC_chmrsboggy(arg0, 3, 0);
            }
        }
        break;
    case 3:
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 4);
        }
        break;
    case 5:
        if (func_80101DDC(arg0)) {
            func_800F82D4(character_getActiveIndex(), 0);
            if (func_800DA980(0x8C, 3) == 3) {
                func_80800910_chmrsboggy(arg0, 0x4B, 0x10);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x109E, 0x4E, pos, 0x3E);
                func_80102424(arg0, 7);
            } else {
                func_80800878_chmrsboggy(arg0, 0xE, 0x31, _subaddiefind_entrypoint_2(0x142, 0)->unk0);
                func_80102424(arg0, 1);
            }
        }
        break;
    case 8:
        func_80105834(arg0);
        func_80105230(arg0, 0);
        if (func_80105A5C(arg0)) {
            func_80800790_chmrsboggy(arg0);
            actor_mark_delete(arg0);
        }
        break;
    case 2:
    case 4:
    case 7:
    default:
        break;
    }
}
#endif

void func_80800290_chmrsboggy(Actor* arg0)
{
    func_80800548_chmrsboggy(arg0);
}

void func_808004F4_chmrsboggy(Actor*);
void func_808005D8_chmrsboggy(Actor*, s32, s32);
s32 func_8080070C_chmrsboggy(Actor*, s32, s32);
s32 func_80800738_chmrsboggy(Actor*, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mrsboggy/func_808002B0_chmrsboggy.s")
#else
// NONMATCHING: arg0 in a3+spill instead of s0, frame size, shared return tail
s32 func_808002B0_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x2E:
        func_808005D8_chmrsboggy(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0x30:
        return func_8080070C_chmrsboggy(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
    case 0x31:
        if (arg0->unk70_10 == 2) {
            return 0;
        }
        flag_setValueTrue(0x8B);
        func_80102424(arg0, 3);
        func_808007CC_chmrsboggy(arg0, 3, 1);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x109D, 6, arg0->position, 0x3E);
        func_800F82D4(character_getActiveIndex(), 2);
        return 1;
    case 0x29:
        func_808004F4_chmrsboggy(arg0);
        return 1;
    case 0x2A:
        func_80800548_chmrsboggy(arg0);
        return 1;
    case 0x52:
        _gcdialogcamera_entrypoint_3(D_80800A80_chmrsboggy, arg0->scale);
        return 1;
    case 0x57:
        return func_80800738_chmrsboggy(arg0, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);
    case 0x4F:
        func_80800790_chmrsboggy(arg0);
        return 1;
    case 0xB8:
        if (func_80800990_chmrsboggy()) {
            return 0x109C;
        }
        return 0x109B;
    case 0x95:
        arg0->actorData[5] = _glsplinefind_entrypoint_0(0x357, (f32*)arg0->actorData);
        return 1;
    case 0x23:
        if (func_800DA980(0x8C, 3) == 3) {
            flag_setValueFalse(0x8B);
            func_80102424(arg0, 6);
        }
        return 1;
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x2F:
    default:
        return 0;
    }
}
#endif

void func_808004F4_chmrsboggy(Actor* arg0)
{
    s32 tmp;

    if (!_suexpression_entrypoint_20(arg0)) {
        tmp = _suexpression_entrypoint_7(arg0, 1, 0x3E);
        _suexpression_entrypoint_12((void*)tmp, 60.0f, 20.0f);
        _suexpression_entrypoint_17(tmp, 1000);
    }
}

void func_80800548_chmrsboggy(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mrsboggy/func_80800568_chmrsboggy.s")
#else
// NONMATCHING: frame 40 vs 32; D_80800A20 spilled to sp+32 vs re-materialised (lui/addiu); a2/a3 setup order
void func_80800568_chmrsboggy(Actor* arg0)
{
    s32 v;

    v = _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_80800B30_chmrsboggy, &D_80800A20_chmrsboggy, 7);
    if (v && _subaddiedialog_entrypoint_9(arg0, v, &D_80800A20_chmrsboggy, 7) != 3) {
        func_808007CC_chmrsboggy(arg0, 3, 0);
    }
}
#endif

void func_808005D8_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 tmp;

    if (arg1 == 0x109D) {
        func_80102424(_subaddiefind_entrypoint_2(0x142, 0), 0xE);
        func_80102424(arg0, 5);
        func_80800878_chmrsboggy(arg0, 0x99, 0x30, NULL);
        return;
    }
    tmp = _subaddiedialog_entrypoint_9(arg0, arg1, &D_80800A58_chmrsboggy, 5);
    if (tmp != 3 && tmp != 0) {
        func_80102FE8(arg0, 0);
        func_80102424(arg0, 8);
        _subaddieDll_entrypoint_4(arg0, 1);
        collectable_spawnItem(0x1B, 1, arg0->position, 0, NULL);
        flag_setValueTrue(0x1CD);
        flag_setValueFalse(0xB8);
        flag_setValueFalse(0xB9);
        flag_setValueFalse(0xBA);
        flag_setValueFalse(0x8B);
        func_80800878_chmrsboggy(arg0, 0xE, 0x31, NULL);
        return;
    }
    if (((MrsBoggyLocal*)arg0)->unk28 != 0) {
        func_80800790_chmrsboggy(arg0);
    }
    func_80102424(arg0, 1);
}

s32 func_8080070C_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    return 3 - func_80800990_chmrsboggy();
}

s32 func_80800738_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2)) {
        if (((MrsBoggyLocal*)arg0)->unk28 != 2) {
            func_808007CC_chmrsboggy(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_80800790_chmrsboggy(Actor* arg0)
{
    if (((MrsBoggyLocal*)arg0)->unk28 != 0) {
        _capod_entrypoint_3(0);
        ((MrsBoggyLocal*)arg0)->unk28 = 0;
    }
}

void func_808007CC_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (((MrsBoggyLocal*)arg0)->unk28) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x12, 0);
    case 1:
    case 3:
        _capod_entrypoint_8(1);
        ((MrsBoggyLocal*)arg0)->unk28 = 2;
        _gcdialogcamera_entrypoint_3(D_80800A80_chmrsboggy, arg0->scale);
        _gcdialogcamera_entrypoint_4(arg0->position);
        _gcdialogcamera_entrypoint_5(arg0->rotation);
        _gcdialogcamera_entrypoint_8();
    case 2:
        _capod_entrypoint_7(arg1, arg2);
        break;
    }
}

void func_80800878_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2, Unk80132ED0* arg3)
{
    if (arg3 == NULL) {
        arg3 = arg0->unk0;
    }
    switch (((MrsBoggyLocal*)arg0)->unk28) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x12, arg2);
    case 2:
    case 3:
        ((MrsBoggyLocal*)arg0)->unk28 = 1;
    case 1:
        _capod_entrypoint_6(arg3, arg1, arg2);
        break;
    }
}

void func_80800910_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (((MrsBoggyLocal*)arg0)->unk28) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x12, arg2);
    case 1:
    case 2:
        ((MrsBoggyLocal*)arg0)->unk28 = 1;
    case 3:
        _capod_entrypoint_20(arg0->unk0, arg1, arg2);
        break;
    }
}

s32 func_80800990_chmrsboggy(void)
{
    return func_800DA980(0x8C, 3);
}
