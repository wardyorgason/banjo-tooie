#include "common.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EB3750.h"
#include "core2/1EBAA10.h"
#include "core2/1ED8C80.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"
#include "core1/1E2F380.h"
#include "fx/genlist.h"
#include "su/baddiefade.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "ca/pod.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"

extern ActorData D_808006A8_chtntdetonator;
extern s32 D_808006F0_chtntdetonator;
extern s32 D_80800704_chtntdetonator;
extern s32 D_80800754_chtntdetonator;
extern s32 D_80800798_chtntdetonator;
extern s16 D_80800790_chtntdetonator[];
Actor *_subaddiefind_entrypoint_2(s32, s32);

s32 _subaddiefind_entrypoint_7(Actor *, s32, s32);
s32* _fxgenlist_entrypoint_2(void);
void func_80800380_chtntdetonator(Actor *);
void func_808003C0_chtntdetonator(Actor *);
void func_800E24D8(s32);
void func_800E2AA4(s32, void *, s32, s32, f32 *, f32 *);
void func_80800588_chtntdetonator(Actor *);
void func_8080021C_chtntdetonator(Actor *);
void func_808002D8_chtntdetonator(Actor *);

typedef struct {
    u8 pad0[0x1C];
    f32 unk1C;
} DetonatorActor;

typedef struct {
    u8 pad0[0x7C];
    u32 unk7C;
} DetonatorFlags;

ActorData* chtntdetonator_entrypoint_0()
{
    return &D_808006A8_chtntdetonator;
}

void func_8080000C_chtntdetonator(Actor *arg0)
{
    func_80102FDC(arg0, arg0->scale * 0.5f);
    _subaddiefade_entrypoint_14(arg0);
    func_8010A63C(arg0);
}

void func_80800054_chtntdetonator(Actor *arg0)
{
    Actor *target;

    func_80800588_chtntdetonator(arg0);
    switch (arg0->unk70_10) {
    case 1:
        func_8080021C_chtntdetonator(arg0);
        break;
    case 2:
        arg0->unk50 += time_getDelta() * 40.0f;
        if (arg0->unk50 >= 14.0f) {
            arg0->unk50 = 0.0f;
        }
        if (func_80101DDC(arg0)) {
            func_808002D8_chtntdetonator(arg0);
            if (arg0->unk3C != NULL) {
                target = func_80106790(arg0->unk3C);
            } else {
                target = NULL;
            }
            if (target != NULL) {
                event_sendToActor(target, 5, 0);
            }
            actor_mark_delete(arg0);
        }
        break;
    }
}

void func_80800148_chtntdetonator(Actor *arg0, void *arg1)
{
    f32 sp34[3];
    void *asset;

    func_80101870(arg0, arg1);
    if (arg0->unk7C_12) {
        func_800DBEFC((UNKfunc_800DBEB0_ARG0 *)func_80104130(), 4, (f32 *)arg0->actorData);
        if (arg0->unk70_10 == 2) {
            asset = asset_load(0x9C6);
            ml_vec3f_assign_value(sp34, 0.4f, 0.4f, 0.4f);
            func_800E2588(1);
            func_800E24D8(1);
            func_800E2AA4((s32)arg1, asset, (s32)arg0->unk50, 0, (f32 *)arg0->actorData, sp34);
        }
    }
}

void func_8080021C_chtntdetonator(Actor *arg0)
{
    f32 sp1C[3];

    if (func_8010D278() == 0xF) {
        if (!ml_vec3f_is_zero((f32 *)arg0->actorData)) {
            func_8010D254(sp1C);
            if (func_800EFC7C((f32 *)arg0->actorData, sp1C) < 4900.0f) {
                if (sp1C[1] < ((DetonatorActor *)arg0)->unk1C + 140.0f) {
                    if (((DetonatorActor *)arg0)->unk1C + -50.0f < sp1C[1]) {
                        func_800904F4(0x42, arg0->unk0);
                    }
                }
            }
        }
    }
}

void func_808002D8_chtntdetonator(Actor *arg0)
{
    f32 sp2C[3];

    ml_vec3f_copy(sp2C, arg0->position);
    sp2C[1] += 270.0f;
    func_800BBCB8(sp2C, 0, 1.5f, 1, _fxgenlist_entrypoint_2());
    func_808003C0_chtntdetonator(arg0);
    func_80800380_chtntdetonator(arg0);
    func_800C4AF0(arg0->position, &D_808006F0_chtntdetonator);
    func_800E1610(0, 30.0f, 0.9f, arg0->position);
    func_80018820(0, 3.0f, 0.25f);
}

void func_80800380_chtntdetonator(Actor *arg0)
{
    func_800BBCB8(arg0->position, 0, arg0->scale, 0xC, &D_80800704_chtntdetonator);
}

void func_808003C0_chtntdetonator(Actor *arg0)
{
    func_800BBCB8(arg0->position, 0, arg0->scale, 0xF, &D_80800754_chtntdetonator);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/detonator/func_80800400_chtntdetonator.s")
#else
/* NONMATCHING: register allocation (actor/propId/temp), frame 8 bytes bigger, one branch-likely/layout difference */
s32 func_80800400_chtntdetonator(Actor *arg0, s32 arg1, s32 arg2)
{
    Actor *actor;
    s32 propId;
    s16 temp;
    s32 idx;

    switch (arg1) {
    case 5:
        actor = 0;
        if (arg0->unk3C != 0) {
            actor = func_80106790(arg0->unk3C);
        }
        propId = actor->unk6C_9;
        temp = -1;
        switch (propId) {
        case 0x145:
            idx = actor->unk74_7 - 0x32;
            temp = D_80800790_chtntdetonator[idx];
            break;
        case 0x14B:
            temp = 0;
            break;
        case 0x14A:
            temp = 0x41;
            break;
        }
        if (temp != -1) {
            Unk80132ED0 *sp28;
            Actor *found;

            sp28 = 0;
            if (propId == 0x145) {
                idx = actor->unk74_7 - 0x32;
                if (idx == 2) {
                    found = _subaddiefind_entrypoint_2(0x2A3, 0);
                    if (found != 0) {
                        sp28 = found->unk0;
                    }
                }
            }
            _capod_entrypoint_13(arg0->unk0, sp28, temp, 0x10);
        }
        func_80102424(arg0, 2);
        _subaddieDll_entrypoint_4(arg0, 1);
        break;
    case 6:
        {
            f32 *v;

            v = (f32 *)arg0->actorData;
            func_80101010(ml_vec3f_is_zero(v) ? arg0->position : v);
        }
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

void func_80800588_chtntdetonator(Actor *arg0)
{
    s32 a;

    a = arg0->unk70_10 == 2;
    if (a || (!a && arg0->unk5F)) {
        _subaddieaudioloop_entrypoint_4(arg0, (f32 *)arg0->actorData, a, (u32 *)&D_80800798_chtntdetonator);
    }
}

s32 chtntdetonator_entrypoint_1(Actor *arg0, s32 arg1)
{
    Actor *actor;

    if (flag_getValue(arg1)) {
        if (_subaddiefind_entrypoint_7(arg0, 0x149, 0x320) != -1) {
            func_800FFA88(arg0->unk3C);
        }
        actor_mark_delete(arg0);
        return 0;
    }
    actor = _subaddiefind_entrypoint_7(arg0, 0x149, 0x320) ? func_80106790(arg0->unk3C) : 0;
    if (actor != 0) {
        actor->unk3C = arg0->unk0;
    }
    return 1;
}
