#include "common.h"
#include "ch/light/fader.h"
#include "core1/1E29B60.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1EA1DA0.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4020.h"
#include "core2/1EE4270.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"

extern ActorData D_80800480_changlerbossflare;
extern s32 D_808004C8_changlerbossflare;
extern s32 D_808004DC_changlerbossflare;
extern s32 D_808004F4_changlerbossflare;
extern s32 D_80800500_changlerbossflare;
extern s32 D_8080053C_changlerbossflare;
extern s32 D_80800550_changlerbossflare;

void func_80800068_changlerbossflare(Actor* arg0);
void func_80800190_changlerbossflare(Actor* arg0);
void func_8080021C_changlerbossflare(Actor* arg0);
void func_808003A4_changlerbossflare(Actor* arg0);

ActorData* changlerbossflare_entrypoint_0()
{
    return &D_80800480_changlerbossflare;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/flare/func_8080000C_changlerbossflare.s")
#else
// NONMATCHING: only the two scratch temp names for the final byte-OR differ (t6/t7 vs t7/t8)
void func_8080000C_changlerbossflare(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808004C8_changlerbossflare);
    func_8010A3E8(arg0, 0.3f);
    arg0->unk54s = func_800C8A98();
    *(u8*)((u8*)arg0 + 0x73) |= 1;
}
#endif

void func_80800068_changlerbossflare(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, (u32*)&D_808004DC_changlerbossflare);
    *(f32*)((u8*)arg0 + 0x18) += time_getDelta() * 300.0f;
    if (arg0->unk70_10 != 1) {
        return;
    }
    func_800C8E54(arg0->unk54s, arg0->scale * 400.0f, arg0->scale * 1000.0f);
    func_800C8E84(arg0->unk54s, (u32*)&D_808004F4_changlerbossflare);
    func_800C8CB8(arg0->unk54s, arg0->position);
    func_8080021C_changlerbossflare(arg0);
    func_808003A4_changlerbossflare(arg0);
    if (func_8010B990(arg0, 0x400007) & 0x20) {
        func_80800190_changlerbossflare(arg0);
    }
}

void func_80800190_changlerbossflare(Actor *);

s32 func_80800154_changlerbossflare(Actor *arg0, s32 arg1, f32 arg2) {
    switch (arg1) {
    case 0x40:
        func_80800190_changlerbossflare(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800190_changlerbossflare(Actor* arg0)
{
    if (arg0->unk54s != 0) {
        arg0->unk54s = _chlightfader_entrypoint_1(arg0->unk54s, 1.4f, 2);
    }
    func_800BBCB8(arg0->position, arg0->position, 1.0f, 0xC, &D_80800500_changlerbossflare);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_8080053C_changlerbossflare);
    actor_disableCollision(arg0);
    actor_mark_delete(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/flare/func_8080021C_changlerbossflare.s")
#else
// NONMATCHING: register allocation (s6/s7, f24/f26) and constant CSE/scheduling only
void func_8080021C_changlerbossflare(Actor* arg0)
{
    f32 sp94[3];
    f32 sp88[3];
    f32 sp7C[3];
    f32 f26;
    f32 f20;
    s32 s5;
    s32 i;

    func_800F1A88((f32 *)((u8 *)arg0 + 0x28), sp94);
    sp94[0] += 90.0f;
    sp94[2] = 0.0f;
    if (func_8001210C(1)) {
        return;
    }
    f26 = func_80103EAC(arg0) * 0.35f;
    s5 = func_800B53A4(4);
    func_800BA3FC(s5, 0x9E2);
    f20 = 0.0f;
    for (i = 0; i < 4; i++) {
        ml_vec3f_getVecFromYaw(sp7C, *(f32*)((u8*)arg0 + 0x18) + f20, f26);
        func_800EF5A0(sp7C, sp94, sp7C[0], sp7C[1], sp7C[2]);
        ml_vec3f_sum(sp88, arg0->position, sp7C);
        func_800BABB8(s5, sp88, 0, 1.0f, &D_80800550_changlerbossflare);
        f20 += 90.0f;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/flare/func_808003A4_changlerbossflare.s")
#else
// NONMATCHING: frame 64 vs 72 and stack slot offsets; temp spill scheduling
void func_808003A4_changlerbossflare(Actor* arg0)
{
    f32 sp34[3];
    f32 sp2C[3];
    f32 mag;

    if (arg0->unk64_20 && func_800F6438(arg0->unk6C_0)) {
        character_getCoords(arg0->unk6C_0, sp34);
        if (ml_vec3f_distance_sq(arg0->position, sp34) < 1440000.0f) {
            arg0->unk64_20 = 0;
        } else {
            func_800F18FC(arg0->rotation, sp34, sp2C);
            mag = ml_vec3f_magnitude(arg0->rotation);
            func_800EEBF0(arg0->position, sp2C, mag);
        }
    }
}
#endif