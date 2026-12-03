#include "common.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE27C0.h"
#include "su/baddieDll.h"
#include "su/coaster.h"

extern ActorData D_80800408_chdiggerground;
extern s32 D_80800450_chdiggerground[];

s32 _sucoaster_entrypoint_0(Actor*, s32);
void _sucoaster_entrypoint_2(Actor*);
void _sucoaster_entrypoint_10(Actor*, s32);
void _sucoaster_entrypoint_20(Actor*, s32);
void func_808000C4_chdiggerground(Actor*);
void func_80800214_chdiggerground(Actor*);

ActorData* chdiggerground_entrypoint_0()
{
    return &D_80800408_chdiggerground;
}

void func_8080000C_chdiggerground(Actor* arg0)
{
    if (!arg0->unk64_20) {
        return;
    }
    if (actor_getAdditionalMem(arg0, 0) == 0) {
        func_808000C4_chdiggerground(arg0);
        event_sendToActor(arg0, EVENT_95_ACTOR_SPAWNED, 0);
    }
    _sucoaster_entrypoint_2(arg0);
}

void func_80800070_chdiggerground(Actor* arg0)
{
    if (arg0->unk6C_21 != 0) {
        func_80101FDC(arg0, 1);
        func_808000C4_chdiggerground(arg0);
        arg0->unk64_20 = 1;
    }
    func_8010A3E8(arg0, 0.75f);
}

void func_808000C4_chdiggerground(Actor* arg0)
{
    s32 a1;

    _subaddieDll_entrypoint_1(arg0);
    if (_sucoaster_entrypoint_0(arg0, 0) != 0) {
        if (rand_percentChance(0.65f) != 0) {
            a1 = 3;
        } else {
            a1 = 2;
        }
        _sucoaster_entrypoint_10(arg0, a1);
        if (arg0->unk6C_21 == 0) {
            arg0->unk6C_0 = func_800D9058(1.5f);
        }
        arg0->unk64_24 = 1;
        actor_enableCollision(arg0);
    }
}

s32 func_80800168_chdiggerground(Actor* arg0, s32 arg1, s32 arg2)
{
    if (actor_getAdditionalMem(arg0, 0) == 0) {
        return 0;
    }
    if (arg1 == 0xB6) {
        func_80800214_chdiggerground(arg0);
    }
    return _sucoaster_entrypoint_21(arg0, arg1, arg2);
}

void func_808001C8_chdiggerground(Actor* arg0, s32 arg1)
{
    if (actor_getAdditionalMem(arg0, 0) == 0) {
        func_80101870(arg0, (void*)arg1);
    } else {
        _sucoaster_entrypoint_20(arg0, arg1);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/digger/ground/func_80800214_chdiggerground.s")
