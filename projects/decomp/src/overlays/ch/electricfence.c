#include "common.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1EC3810.h"
#include "core2/1EE27C0.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "core2/1E93440.h"
#include "core2/1EA1DA0.h"
#include "ch/light/fader.h"
#include "core2/1EC4CC0.h"
#include "core2/1ECE0B0.h"
#include "core2/1E8F430.h"
#include "core2/1EC8070.h"

extern ActorData D_808004C0_chelectricfence;
ActorData* chelectricfence_entrypoint_0()
{
    return &D_808004C0_chelectricfence;
}
void func_80104004(Actor *, f32 *, f32 *);
void chelectricfence_entrypoint_2(Actor *arg0, f32 *arg1, f32 *arg2);
extern s32 D_80800508_chelectricfence;

void func_8080000C_chelectricfence(Actor *arg0)
{
    if (map_getCurrent() == 0x124) {
        func_8010A624(arg0);
        actor_disableCollision(arg0);
    }
    func_80104004(arg0, (f32 *)((u8 *)arg0 + 0x18), (f32 *)((u8 *)arg0 + 0x28));
}

void func_80800060_chelectricfence(Actor *arg0)
{
    if (timer_reachedZero(&arg0->unk58)) {
        actor_enableCollision(arg0);
    }
    _subaddieaudioloop_entrypoint_5(arg0, (s32)arg0->position, arg0->unk70_10 == 1, -1, &D_80800508_chelectricfence);
    if (arg0->unk70_10 == 1 && arg0->unk7C_12) {
        if (rand_percentChance(0.2f)) {
            chelectricfence_entrypoint_2(arg0, (f32 *)((u8 *)arg0 + 0x18), (f32 *)((u8 *)arg0 + 0x28));
        }
    }
}

typedef struct {
    u8 pad0[0x24];
    u32 unk24_22 : 10;
    u32 pad24 : 22;
} ChElectricFenceMarker;

void chelectricfence_entrypoint_1(Actor *arg0, f32 *arg1);

s32 func_8080010C_chelectricfence(Actor *arg0, s32 arg1, s32 arg2)
{
    f32 pos[3];
    ChElectricFenceMarker *marker;

    switch (arg1) {
        case 0x3F:
            marker = *(ChElectricFenceMarker **)&arg2;
            func_800EC75C((s32)marker, pos);
            chelectricfence_entrypoint_1(arg0, pos);
            arg0->unk58 = 0.2f;
            actor_disableCollision(arg0);
            if (!marker->unk24_22) {
                return 1;
            }
            break;
        case 0x95:
            actor_setCollision(arg0, func_800F6438(character_getActiveIndex()) && !character_includedInTransformMask(character_getActiveIndex(), 0x8000));
            break;
        default:
            return 0;
    }
    return 1;
}

extern s32 D_8080051C_chelectricfence;
extern s32 D_80800558_chelectricfence;
extern s32 D_8080058C_chelectricfence;
extern u32 D_80800598_chelectricfence[3];

void chelectricfence_entrypoint_1(Actor *arg0, f32 *arg1)
{
    s32 light;

    func_800BBCB8(arg1, arg1, 1.0f, 3, &D_80800558_chelectricfence);
    func_800BBCB8(arg1, arg1, 1.0f, 0xC, &D_8080051C_chelectricfence);
    _subaddieaudioquick_entrypoint_2(arg0, arg1, &D_8080058C_chelectricfence);
    light = func_800C8A98();
    func_800C8CB8(light, arg1);
    func_800C8E84(light, D_80800598_chelectricfence);
    func_800C8E54(light, 300.0f, 600.0f);
    _chlightfader_entrypoint_1(light, 0.8f, 5);
}

extern s32 D_808005A4_chelectricfence[];

void chelectricfence_entrypoint_2(Actor *arg0, f32 *arg1, f32 *arg2)
{
    f32 start[3];
    f32 end[3];
    f32 diff[3];
    f32 z;
    s32 bolt;
    f32 scale;

    if (rand_percentChance(0.5f)) {
        z = arg1[2];
    } else {
        z = arg2[2];
    }
    ml_vec3f_assign_value(start, rand_fBounded(arg1[0], arg2[0]), rand_fBounded(arg1[1], arg2[1]), z);
    ml_vec3f_assign_value(end, rand_fBounded(arg1[0], arg2[0]), rand_fBounded(arg1[1], arg2[1]), z);
    func_800EF934(start, start, arg0->rotation[1]);
    ml_vec3f_add(start, arg0->position);
    func_800EF934(end, end, arg0->rotation[1]);
    ml_vec3f_add(end, arg0->position);
    ml_getdiff_vec3f(diff, end, start);
    ml_vec3f_set_length(diff, 400.0f);
    scale = ml_vec3f_distance(end, start) / 500.0f;
    bolt = func_800B5BE4(0x12);
    func_800BABB8(bolt, start, NULL, 1.8f, D_808005A4_chelectricfence);
    func_800BA930((unkStruct800BA198 *)bolt, diff[0], diff[1], diff[2], diff[0], diff[1], diff[2]);
    func_800BA8F8((unkStruct800BA198 *)bolt, scale, scale);
    func_800BA22C(bolt, 1);
}
