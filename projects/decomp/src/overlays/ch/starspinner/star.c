#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1ECA640.h"
#include "core2/1ECB9F0.h"
#include "core2/1E9A960.h"
#include "core2/1EDB4D0.h"
#include "su/baddieaudioloop.h"
#include "gl/cutDll.h"

s32 _chstarspinnerctrl_entrypoint_3(Actor *, f32 *);
s32 _chstarspinnerctrl_entrypoint_4(Actor *, void *, s32);
f32 *func_80800660_chstarspinnerstar(Actor *);
s32 func_80800454_chstarspinnerstar(Actor *, f32);

extern ActorData D_808006B0_chstarspinnerstar;
extern f32 B_80800710_chstarspinnerstar[];
extern u32 D_808006F8_chstarspinnerstar[];

ActorData* chstarspinnerstar_entrypoint_0()
{
    return &D_808006B0_chstarspinnerstar;
}
typedef struct {
    f32 home[3];
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    s32 unk30;
    f32 unk34;
} ChStarSpinnerStarLocal;

#define STAR_LOCAL(a) ((ChStarSpinnerStarLocal *)&(a)->actorData)

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/star/func_8080000C_chstarspinnerstar.s")
#else
// NONMATCHING: register allocation only (original keeps arg0 in s1 and the flag/speed temps in s0; mine spills them)
void func_8080000C_chstarspinnerstar(Actor *arg0) {
    f32 delta;
    s32 active;
    s32 temp;
    f32 vol;

    delta = time_getDelta();
    active = flag_getValue(0xEA) || _glcutDll_entrypoint_20();
    STAR_LOCAL(arg0)->unk30 = _chstarspinnerctrl_entrypoint_4(arg0, func_80800660_chstarspinnerstar(arg0), STAR_LOCAL(arg0)->unk30);
    switch (arg0->unk70_10) {
    case 1:
        if (active && arg0->unk64_20) {
            func_80101FDC(arg0, 2);
            arg0->unk58 = 1.5f;
        }
        break;
    case 2:
        if (flag_getValue(0x679)) {
            temp = 0x1E;
        } else {
            temp = 0x50;
        }
        STAR_LOCAL(arg0)->unk34 = temp * STAR_LOCAL(arg0)->unk28;
        arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] + delta * STAR_LOCAL(arg0)->unk34);
        func_80800454_chstarspinnerstar(arg0, delta);
        if (!arg0->unk64_20 || !active) {
            arg0->unk58 -= delta;
            if (arg0->unk58 < 0.0f || !active) {
                if (STAR_LOCAL(arg0)->unk2C > 0.0f) {
                    STAR_LOCAL(arg0)->unk2C = -STAR_LOCAL(arg0)->unk2C;
                }
                func_80101FDC(arg0, 3);
            }
        } else {
            arg0->unk58 = 1.5f;
        }
        break;
    case 3:
        if (flag_getValue(0x679)) {
            temp = 0x1E;
        } else {
            temp = 0x50;
        }
        STAR_LOCAL(arg0)->unk34 = temp * STAR_LOCAL(arg0)->unk28;
        arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] + delta * STAR_LOCAL(arg0)->unk34);
        if (func_80800454_chstarspinnerstar(arg0, delta)) {
            arg0->position[1] = STAR_LOCAL(arg0)->home[1];
            func_80101FDC(arg0, 1);
        }
        if (arg0->unk64_20 && active) {
            func_80101FDC(arg0, 2);
            arg0->unk58 = 1.5f;
        }
        break;
    }
    arg0->unk64_20 = 0;
    active = active && (s32)arg0->unk70_10 >= 2;
    if (active || (!active && arg0->unk5F)) {
        vol = ml_map_f(arg0->position[1] - STAR_LOCAL(arg0)->home[1], 0.0f, 1900.0f, 0.8f, 1.2f);
        func_800C4B64(vol);
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, active, D_808006F8_chstarspinnerstar);
        _subaddieaudioloop_entrypoint_0(arg0, vol);
    }
}
#endif

Actor *_subaddiefind_entrypoint_0(f32 *, s32, s32, s32);
void func_8010A624(Actor *);
void ml_vec3f_copy(f32 *, f32 *);

void func_80800320_chstarspinnerstar(Actor *arg0) {
    arg0->unk3C = _subaddiefind_entrypoint_0(arg0->position, 0x337, -1, 0)->unk0;
    STAR_LOCAL(arg0)->unk30 = _chstarspinnerctrl_entrypoint_3(arg0, func_80800660_chstarspinnerstar(arg0));
    arg0->unk54 = arg0->rotation[1];
    ml_vec3f_copy(STAR_LOCAL(arg0)->home, arg0->position);
    if (1.0f == arg0->rotation[1]) {
        STAR_LOCAL(arg0)->unk28 = -1.0f;
    } else {
        STAR_LOCAL(arg0)->unk28 = 1;
    }
    arg0->rotation[1] = 0.0f;
    STAR_LOCAL(arg0)->unk2C = 1.0;
    if (map_getCurrent() != 0xE6) {
        func_8010A624(arg0);
    }
}

void func_808005F8_chstarspinnerstar(Actor *arg0, s32 arg1);

s32 func_808003F8_chstarspinnerstar(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x91:
        arg0->unk64_20 = 1;
        break;
    case 0x1F:
        func_808005F8_chstarspinnerstar(arg0, *(s32 *)&arg2);
        break;
    default:
        return 0;
    }
    return 1;
}

f32 mlAbsF(f32);

s32 func_80800454_chstarspinnerstar(Actor *arg0, f32 arg1)
{
    f32 d;
    f32 diff;
    f32 absd;
    f32 step;
    f32 cur;

    if (STAR_LOCAL(arg0)->unk2C < 0.0f) {
        d = STAR_LOCAL(arg0)->home[1];
    } else {
        d = STAR_LOCAL(arg0)->home[1] + 1900.0f;
    }
    diff = (d - arg0->position[1]) * 0.05f;
    absd = mlAbsF(diff);
    step = (flag_getValue(0x679) ? 400 : 1000) * STAR_LOCAL(arg0)->unk2C * arg1;
    if (absd < 4.0f) {
        if (diff < 0.0f) {
            diff = -4.0f;
        } else {
            diff = 4.0f;
        }
    } else if (mlAbsF(step) < absd) {
        diff = step;
    }
    arg0->position[1] += diff;
    cur = STAR_LOCAL(arg0)->unk2C;
    if (cur < 0.0f) {
        if (arg0->position[1] < STAR_LOCAL(arg0)->home[1]) {
            STAR_LOCAL(arg0)->unk2C = -cur;
            return 1;
        }
    } else {
        if (STAR_LOCAL(arg0)->home[1] + 1900.0f < arg0->position[1]) {
            STAR_LOCAL(arg0)->unk2C = -cur;
            return 1;
        }
    }
    return 0;
}

void func_808005F8_chstarspinnerstar(Actor *arg0, s32 arg1)
{
    u8 var_v0;

    func_801015D0(arg0);
    var_v0 = func_800D731C(arg0->unk0->unk14);
    if (var_v0 != 0) {
        if (flag_getValue(0xEA) == 0) {
            if (_glcutDll_entrypoint_20() == 0) {
                func_800DBE60(var_v0, 0, 0);
            }
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/star/func_80800660_chstarspinnerstar.s")
#else
// NONMATCHING: same instructions; IDO puts B_ in a0 for the second address (mine v0) and schedules sw ra later
f32 *func_80800660_chstarspinnerstar(Actor *arg0)
{
    ml_vec3f_copy(B_80800710_chstarspinnerstar, arg0->position);
    B_80800710_chstarspinnerstar[1] = B_80800710_chstarspinnerstar[1];
    return B_80800710_chstarspinnerstar;
}
#endif
