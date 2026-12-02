#include "common.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1EB2840.h"
#include "core2/1EE4270.h"
#include "core2/1E9A960.h"
#include "core2/1EBAA10.h"
#include "core1/1E2F380.h"
#include "core2/1ED8C80.h"
#include "core2/1EB3750.h"
#include "core1/1E2B200.h"
#include "core2/1ECA640.h"

void func_80800294_chballoonbomb(Actor *arg0);
void func_80800354_chballoonbomb(Actor *arg0);
void func_80800394_chballoonbomb(Actor *arg0, s32 arg1, s32 arg2);
void func_80800400_chballoonbomb(Actor *arg0);
void func_80800440_chballoonbomb(Actor *arg0);
extern s32 D_8080050C_chballoonbomb[];
extern s32 D_808004F8_chballoonbomb[];
s32 *_fxgenlist_entrypoint_2(void);
s32 func_8008FF18(void);
void func_80800230_chballoonbomb(Actor *arg0, f32 arg1, s32 arg2);
extern s32 D_80800540_chballoonbomb[];
extern s32 D_8080057C_chballoonbomb[];

extern ActorData D_808004B0_chballoonbomb;
ActorData* chballoonbomb_entrypoint_0()
{
    return &D_808004B0_chballoonbomb;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/balloonbomb/func_8080000C_chballoonbomb.s")

void func_80800118_chballoonbomb(Actor *arg0) {
    f32 *sp24;
    f32 sp20;

    sp24 = actor_getAdditionalMem(arg0, 0);
    sp20 = time_getDelta();
    if (arg0->unk64_17) {
        return;
    }
    if (flag_getValue(0)) {
        func_80800294_chballoonbomb(arg0);
        return;
    }
    if (flag_getValue(0x641)) {
        return;
    }
    if (func_8008FF18() == 0) {
        arg0->rotation[1] = ml_normalizeAngle_f(sp24[0] * sp20 + arg0->rotation[1]);
        func_80800230_chballoonbomb(arg0, sp20, 1);
        arg0->scale = func_800F15F8(arg0->scale, 1.4f, sp20 * 1.5f);
    }
}

s32 func_808001F8_chballoonbomb(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x40) {
        func_80800294_chballoonbomb(arg0);
        return 1;
    }
    return 0;
}

void func_80800230_chballoonbomb(Actor *arg0, f32 arg1, s32 arg2) {
    ((f32 *)arg0->actorData)[5] -= 500.0f * time_getDelta();
    if (func_8010B990(arg0, 0x500007) & 0x20) {
        func_80800294_chballoonbomb(arg0);
    }
}

void func_80800294_chballoonbomb(Actor *arg0) {
    if (arg0->unk64_20) {
        return;
    }
    func_80800440_chballoonbomb(arg0);
    func_800BBCB8(arg0->position, NULL, 1.0f, 1, _fxgenlist_entrypoint_2());
    func_800C4AF0(arg0->position, D_808004F8_chballoonbomb);
    if (arg0->unk6C_0 >= 4) {
        func_800E1610(0, 30.0f, 0.9f, arg0->position);
        func_80018820(0, 2.0f, 0.15f);
    }
    arg0->unk64_20 = 1;
    actor_mark_delete(arg0);
}

void func_80800354_chballoonbomb(Actor *arg0) {
    func_800BBCB8(arg0->position, arg0->position, arg0->scale, 8, D_8080050C_chballoonbomb);
}

void func_80800394_chballoonbomb(Actor *arg0, s32 arg1, s32 arg2) {
    s32 sp24;

    sp24 = func_800B53A4(arg2);
    func_800BA670((unkStruct800BA198 *)sp24, arg1);
    func_800BABB8(sp24, arg0->position, arg0->position, arg0->scale, D_80800540_chballoonbomb);
    func_800BA22C(sp24, arg2);
}

void func_80800400_chballoonbomb(Actor *arg0) {
    func_800BBCB8(arg0->position, NULL, arg0->scale, 1, D_8080057C_chballoonbomb);
}

void func_80800440_chballoonbomb(Actor *arg0) {
    func_80800394_chballoonbomb(arg0, 0x93F, 2);
    func_80800394_chballoonbomb(arg0, 0x940, 3);
    func_80800394_chballoonbomb(arg0, 0x941, 4);
    func_80800400_chballoonbomb(arg0);
    func_80800354_chballoonbomb(arg0);
}
