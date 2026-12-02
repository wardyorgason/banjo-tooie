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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mrsboggy/func_80800088_chmrsboggy.s")

void func_80800290_chmrsboggy(Actor* arg0)
{
    func_80800548_chmrsboggy(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mrsboggy/func_808002B0_chmrsboggy.s")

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
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mrsboggy/func_80800568_chmrsboggy.s")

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
