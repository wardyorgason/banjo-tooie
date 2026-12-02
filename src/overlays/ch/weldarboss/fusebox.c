#include "common.h"
#include "ch/exploder.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefade.h"
#include "core1/1E29B60.h"
#include "core2/1E93440.h"
#include "core2/1E97EF0.h"
#include "core2/1EA1DA0.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDED00.h"
#include "core2/1EDFED0.h"

extern ActorData D_80800670_chweldarbossfusebox;
ActorData* chweldarbossfusebox_entrypoint_0()
{
    return &D_80800670_chweldarbossfusebox;
}
extern ActorData D_808006B8_chweldarbossfusebox;
ActorData* chweldarbossfusebox_entrypoint_1()
{
    return &D_808006B8_chweldarbossfusebox;
}
extern ActorData D_80800700_chweldarbossfusebox;
ActorData* chweldarbossfusebox_entrypoint_2()
{
    return &D_80800700_chweldarbossfusebox;
}
typedef struct {
    f32 unk0[3];
    s32 unkC;
    s32 unk10;
} FuseboxData;

typedef struct {
    f32 v[2];
} FuseboxVec2;

typedef struct {
    u32 rgb[3];
} FuseboxColor;

extern s32 D_80800660_chweldarbossfusebox[];
extern s32 D_80800748_chweldarbossfusebox[];
extern FuseboxVec2 D_80800790_chweldarbossfusebox;
extern FuseboxColor D_80800798_chweldarbossfusebox[];
extern u32 D_808007B0_chweldarbossfusebox[];
extern s32 D_808007BC_chweldarbossfusebox[];

s32 _subaddiemarker_entrypoint_1(Actor *, s32, s32, f32 *, s32);
void func_80800140_chweldarbossfusebox(Actor *arg0);
void func_8080032C_chweldarbossfusebox(Actor *arg0);
void func_80800384_chweldarbossfusebox(Actor *arg0);
void func_808005F8_chweldarbossfusebox(Actor *arg0);

void func_80800024_chweldarbossfusebox(Actor *arg0)
{
    func_800BF744(2, flag_getValue(0x18C));
    ml_vec3f_assign_value(arg0->position, -1800.0f, 1200.0f, -2200.0f);
    func_80103014(arg0);
    _subaddiefade_entrypoint_14(arg0);
    if (flag_getValue(0x18C)) {
        actor_mark_delete(arg0);
    }
}

s32 func_80800098_chweldarbossfusebox(Actor *arg0, s32 arg1, s32 arg2)
{
    f32 sp1C[3];

    switch (arg1) {
    case 5:
        ml_vec3f_copy(sp1C, arg0->position);
        ml_translateAngleDist(sp1C, arg0->rotation[1], -400.0f);
        _chexploder_entrypoint_3(arg0, sp1C, 0xB);
        event_sendToActorsOfType(0x33D, 0xA, 0);
        break;
    case 0x90:
        func_80800140_chweldarbossfusebox(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800140_chweldarbossfusebox(Actor *arg0)
{
    Actor *sp1C;

    sp1C = func_80106790(func_80101080());
    _chexploder_entrypoint_6(sp1C, 1800.0f, 2000.0f);
    _chexploder_entrypoint_7(sp1C, -1400.0f, -1200.0f);
    _chexploder_entrypoint_15((s32)sp1C, 2, 1.5f);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800660_chweldarbossfusebox);
    func_800BF744(2, 1);
}

void func_808001BC_chweldarbossfusebox(Actor *arg0)
{
    f32 pad3C[3];
    f32 sp30[3];

    func_800BF744(4, flag_getValue(0x18C));
    ml_vec3f_assign_value(arg0->position, 0.0f, 4900.0f, -2300.0f);
    func_80103014(arg0);
    _subaddiefade_entrypoint_14(arg0);
    if (flag_getValue(0x18C)) {
        actor_mark_delete(arg0);
        return;
    }
    if (_subaddiemarker_entrypoint_1(arg0, 0x320, 0x35, sp30, 1)) {
        ml_vec3f_copy(((FuseboxData *)arg0->actorData)->unk0, sp30);
    }
}

s32 func_80800268_chweldarbossfusebox(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 5:
        if (++arg0->unk6C_0 == 2) {
            _chexploder_entrypoint_3(arg0, arg0->position, 0xB);
            event_sendToActorsOfType(0x465, 7, 0);
            event_sendToActorsOfType(0x3B3, 0x4F, 0);
            func_80800384_chweldarbossfusebox(arg0);
            return 1;
        }
        break;
    case 0x90:
        func_8080032C_chweldarbossfusebox(arg0);
        return 1;
    default:
        return 0;
    }
    return 1;
}

void func_8080032C_chweldarbossfusebox(Actor *arg0)
{
    _chexploder_entrypoint_15((s32)func_80106790(func_80101080()), 2, 1.5f);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800660_chweldarbossfusebox);
    func_800BF744(4, 1);
}

void func_80800384_chweldarbossfusebox(Actor *arg0)
{
    f32 sp24[3];

    ml_vec3f_copy(sp24, ((FuseboxData *)arg0->actorData)->unk0);
    sp24[1] += 400.0f;
    sp24[2] -= 100.0f;
    func_800BABB8(0, ((FuseboxData *)arg0->actorData)->unk0, sp24, 1.0f, D_80800748_chweldarbossfusebox);
}

void func_808003F8_chweldarbossfusebox(Actor *arg0)
{
    if (flag_getValue(0x18C)) {
        actor_mark_delete(arg0);
        return;
    }
    arg0->unk58 = (arg0->unk74_7 == 0x32) ? 0.0f : 0.5f;
    func_80105A9C(arg0, (arg0->unk74_7 == 0x32) ? 750.0f : 700.0f);
}

void func_8080049C_chweldarbossfusebox(Actor *arg0)
{
    f32 sp34[3];
    FuseboxVec2 sp2C;

    if (timer_reachedZero_dupe(&arg0->unk58)) {
        if (((FuseboxData *)arg0->actorData)->unk10 == 0) {
            sp2C = D_80800790_chweldarbossfusebox;
            ((FuseboxData *)arg0->actorData)->unk10 = func_800C8A98();
            func_800C8D4C(((FuseboxData *)arg0->actorData)->unk10, sp2C.v);
        }
        ml_vec3f_copy(sp34, arg0->position);
        sp34[2] += 200.0f;
        func_800C8CB8(((FuseboxData *)arg0->actorData)->unk10, sp34);
        func_800C8E84(((FuseboxData *)arg0->actorData)->unk10, D_80800798_chweldarbossfusebox[func_8001210C(1)].rgb);
        func_80105834(arg0);
        func_808005F8_chweldarbossfusebox(arg0);
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808007B0_chweldarbossfusebox);
        if (func_80105A5C(arg0)) {
            func_800C8B84(((FuseboxData *)arg0->actorData)->unk10);
            ((FuseboxData *)arg0->actorData)->unk10 = 0;
            event_sendToActorsOfType(0x3AE, 5, 0);
            actor_mark_delete(arg0);
        }
    }
}

s32 func_808005C0_chweldarbossfusebox(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0xA) {
        func_80103110(arg0, 1);
        return 1;
    }
    return 0;
}

void func_808005F8_chweldarbossfusebox(Actor *arg0)
{
    if (func_8001210C(3)) {
        func_800BBCB8(arg0->position, 0, 1.0f, 2, D_808007BC_chweldarbossfusebox);
    }
}
