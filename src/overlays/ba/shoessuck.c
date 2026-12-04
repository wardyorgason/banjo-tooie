#include "common.h"
#include "ba/playerstate.h"
#include "ba/roll.h"
#include "ba/physics.h"
#include "ba/yaw.h"
#include "gc/cubesearch.h"
#include "gs/propctrl.h"
#include "gl/splinefind.h"
#include "core2/1E6F080.h"
#include "core2/1E75710.h"
#include "core2/1E75920.h"
#include "core2/1EA0210.h"
#include "core2/1EAF950.h"
#include "core2/1EA1270.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECB9F0.h"
#include "core1/1E2B200.h"

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
} BaShoessuckStruct;

extern BaShoessuckStruct D_80800740_bashoessuck[];
extern BaShoessuckStruct D_80800800_bashoessuck[];

s32 func_80092BC4(PlayerState *);
void func_800932BC(PlayerState *, f32);
void func_800932CC(PlayerState *, s32);
f32 func_800F1C98(f32 *, f32 *);
f32 func_800C82CC(void *, f32 *);
s32 _bashoes_entrypoint_9(PlayerState *, f32 *);
void _bashoes_entrypoint_10(PlayerState *, f32);
void _bashoes_entrypoint_11(PlayerState *, s32);
s32 _bamovespline_entrypoint_4(PlayerState *);
void _bamovespline_entrypoint_0(PlayerState *, f32 *);
void _bamovespline_entrypoint_7(PlayerState *, s32);
void _bamovespline_entrypoint_8(PlayerState *);
void _bamovespline_entrypoint_9(PlayerState *, f32);
Prop *_gccubesearch_entrypoint_5(PropId *, f32 *);

s32 bashoessuck_entrypoint_0(PlayerState *, f32 *);
void bashoessuck_entrypoint_1(PlayerState *, f32 *);
void bashoessuck_entrypoint_2(PlayerState *);
void bashoessuck_entrypoint_4(PlayerState *);
s32 bashoessuck_entrypoint_5(PlayerState *, f32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/shoessuck/bashoessuck_entrypoint_0.s")
#else
// NONMATCHING: frame 8 bytes small; 0.8f lands in .rodata; loop rotation order; s-regs
s32 bashoessuck_entrypoint_0(PlayerState *arg0, f32 *arg1)
{
    BaShoessuckStruct *e;
    f32 sp80[3];
    f32 sp74[3];
    f32 sp68[3];
    f32 sp5C[3];
    s32 i;

    player_getCoords(arg0, sp80);
    for (e = D_80800740_bashoessuck; e != D_80800800_bashoessuck; e++) {
        for (i = 0; i < 3; i++) {
            sp74[i] = sp80[i] + e->unk0[i];
        }
        for (i = 0; i < 3; i++) {
            sp68[i] = e->unkC[i] + sp80[i];
        }
        if (func_800C6A7C(sp74, sp68, sp5C, 0x20020) && sp5C[1] < 0.8f) {
            ml_vec3f_copy(arg1, sp5C);
            return 1;
        }
    }
    ml_vec3f_assign_value(arg1, 0.0f, 0.0f, 1.0f);
    return 0;
}
#endif

void bashoessuck_entrypoint_1(PlayerState *arg0, f32 *arg1)
{
    Prop *p;

    player_getCoords(arg0, arg1);
    p = _gccubesearch_entrypoint_1(0x16D, arg1);
    if (p != NULL) {
        _gspropctrl_entrypoint_11(p, arg1);
    }
}

void bashoessuck_entrypoint_2(PlayerState *arg0)
{
    func_800932CC(arg0, 0);
    func_8009BF5C(arg0, 0.0f);
    baroll_setIdeal(arg0, 0.0f);
    func_800961AC(arg0, 1);
}

void bashoessuck_entrypoint_3(s32 arg0)
{
    func_800961AC(arg0,0xA);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/shoessuck/bashoessuck_entrypoint_4.s")

typedef struct {
    s16 unk0[4];
} BsPropId;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/shoessuck/bashoessuck_entrypoint_5.s")
#else
// NONMATCHING: frame 8 bytes small (0x70 vs 0x78), spill offsets, one scheduling swap, 1764.0f in .rodata
s32 _glsplinefind_entrypoint_3(f32*);

s32 bashoessuck_entrypoint_5(PlayerState *arg0, f32 *arg1)
{
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 targetYaw;
    f32 dist;
    f32 dy;
    f32 yaw;
    s32 spline;
    Unk800C7A68* anim;
    Prop* p;

    if (_bashoes_entrypoint_9(arg0, arg1)) {
        return 0;
    }
    func_8009BB24(arg0, sp58);
    sp58[1] = 0.0f;
    if (ml_vec3f_magnitude_sq(sp58) < 1.0f) {
        return 0;
    }
    yaw = yaw_get(arg0);
    p = _gccubesearch_entrypoint_5((PropId*)D_80800800_bashoessuck, arg1);
    if (p == NULL) {
        return 0;
    }
    _gspropctrl_entrypoint_11(p, sp34);
    spline = _glsplinefind_entrypoint_3(sp34);
    func_800C7A68(func_800D7520(spline), 1.0f, (s32)arg1);
    p = _gccubesearch_entrypoint_5((PropId*)D_80800800_bashoessuck, arg1);
    if (p == NULL) {
        return 0;
    }
    switch (*(u16*)((u8*)p + 8)) {
    case 0x16B:
        _bashoes_entrypoint_11(arg0, 1);
        break;
    case 0x16C:
        _bashoes_entrypoint_11(arg0, 2);
        break;
    }
    player_getCoords(arg0, sp4C);
    anim = func_800D7520(spline);
    dist = func_800C82CC(anim, sp4C);
    func_800C7A68(anim, dist, (s32)sp40);
    if (ml_vec3f_distance_sq(sp4C, sp40) < 1764.0f) {
        baphysics_set_type(arg0, (BaPhysicsType)0x12);
        _bamovespline_entrypoint_7(arg0, spline);
        _bamovespline_entrypoint_9(arg0, dist);
        return 1;
    }
    func_800F1E6C(sp4C, sp34, &targetYaw);
    if (mlAbsF(func_800F1DCC(targetYaw, yaw)) > 45.0f) {
        return 0;
    }
    dy = sp4C[1] - sp34[1];
    if (mlAbsF(dy) > 20.0f) {
        return 0;
    }
    if (func_800EFB8C(sp4C, sp34) < dy) {
        return 0;
    }
    baphysics_set_type(arg0, (BaPhysicsType)0x12);
    _bamovespline_entrypoint_7(arg0, spline);
    _bamovespline_entrypoint_8(arg0);
    return 1;
}
#endif
