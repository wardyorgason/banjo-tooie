#include "common.h"
#include "core2/1EA9160.h"
#include "core2/1ED8C80.h"
#include "core2/1EA78C0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDFED0.h"

extern ActorData D_80800D00_chcactusofstrength;
ActorData* chcactusofstrength_entrypoint_0()
{
    return &D_80800D00_chcactusofstrength;
}
extern ActorData D_80800D48_chcactusofstrength;
ActorData* chcactusofstrength_entrypoint_1()
{
    return &D_80800D48_chcactusofstrength;
}
extern ActorData D_80800D90_chcactusofstrength;
ActorData* chcactusofstrength_entrypoint_2()
{
    return &D_80800D90_chcactusofstrength;
}
s32 func_800D9058(f32);
u32 _gcaudiolist_entrypoint_0(u32);

void func_8080094C_chcactusofstrength(Actor *);
void func_808006BC_chcactusofstrength(Actor *);
void func_80800718_chcactusofstrength(Actor *);
void func_80800780_chcactusofstrength(Actor *);
void func_80800824_chcactusofstrength(Actor *, f32);
void _sudeflect_entrypoint_0(f32 *, f32, f32, s32);
s32 timer_reachedZero(f32 *);
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
extern s32 D_80800DD8_chcactusofstrength[];
void func_800FC618(s32, s32);
f32 sqrtf(f32);
void _capod_entrypoint_13(Unk80132ED0 *, Unk80132ED0 *, u32, u32);

void func_80800024_chcactusofstrength(Actor *arg0)
{
    switch (arg0->unk70_10) {
    case 2:
        if (func_80101DDC(arg0)) {
            if (arg0->unk6C_0) {
                arg0->unk6C_0--;
            } else {
                func_80102424(arg0, 3);
                arg0->unk6C_0 = func_800D9058(0.5f);
            }
        }
        break;
    case 3:
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 1);
            _gcaudiolist_entrypoint_0(0);
            func_80103110(arg0, 0);
        }
        break;
    }
}

void func_80800108_chcactusofstrength(s32 arg0) 
{
}
s32 func_8008FCC8(Unk80132ED0 *);

void func_80800110_chcactusofstrength(Actor *arg0, s32 arg1)
{
    s32 v;

    if (arg0->unk70_10 == 1) {
        switch (func_8008FCC8(arg0->unk0)) {
        case 1:
            v = 1;
            break;
        case 0xB:
            v = 2;
            break;
        default:
            v = 4;
            break;
        }
        if (v != -1) {
            func_80102424(arg0, 2);
            _gcaudiolist_entrypoint_0(0);
            func_80103110(arg0, 1);
            arg0->unk6C_0 = 8;
            event_sendToActorsOfType(0x13B, 0xA, v);
        }
    }
}

s32 func_808001C4_chcactusofstrength(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x40:
        func_80800110_chcactusofstrength(arg0, *(s32 *)&arg2);
        break;
    default:
        return 0;
    }
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cactusofstrength/func_80800200_chcactusofstrength.s")
#else
// NONMATCHING: case 3 omits the redundant reload of actorData[3] before the -50 compare (value forwarded in a register), fp register numbers
void func_80800200_chcactusofstrength(Actor *arg0)
{
    f32 sp34[3];
    f32 d3;

    ml_vec3f_copy(sp34, arg0->position);
    ml_translateAngleDist(sp34, 135.0f, -55.0f);
    _sudeflect_entrypoint_0(sp34, 60.0f, 75.0f, 2);
    func_8080094C_chcactusofstrength(arg0);
    switch (arg0->unk70_10) {
    case 1:
        func_808006BC_chcactusofstrength(arg0);
        break;
    case 2:
        func_80800824_chcactusofstrength(arg0, 20.0f);
        if (arg0->unk58 > 0.0f) {
            if (timer_reachedZero(&arg0->unk58)) {
                break;
            }
            break;
        }
        arg0->position[1] += ((f32 *)arg0->actorData)[3];
        if (((f32 *)arg0->actorData)[5] <= arg0->position[1]) {
            arg0->position[1] = ((f32 *)arg0->actorData)[5];
            func_80800718_chcactusofstrength(arg0);
            arg0->unk64_16 = 0;
            func_80101FDC(arg0, 4);
        } else {
            ((f32 *)arg0->actorData)[3] -= 5.0f;
            if (((f32 *)arg0->actorData)[3] <= 0.0f) {
                func_80101FDC(arg0, 1);
            }
        }
        break;
    case 3:
        func_80800824_chcactusofstrength(arg0, -20.0f);
        d3 = ((f32 *)arg0->actorData)[3];
        arg0->position[1] += d3;
        if (d3 > 0.0f) {
            d3 = d3 - 10.0f;
        } else {
            d3 = d3 - 5.0f;
        }
        ((f32 *)arg0->actorData)[3] = d3;
        if (((f32 *)arg0->actorData)[3] < -50.0f) {
            ((f32 *)arg0->actorData)[3] = -50.0f;
        }
        if (arg0->position[1] <= ((f32 *)arg0->actorData)[4]) {
            arg0->position[1] = ((f32 *)arg0->actorData)[4];
            func_80800780_chcactusofstrength(arg0);
        }
        break;
    }
}
#endif

void func_808003EC_chcactusofstrength(Actor *arg0)
{
    *(s32 *)&arg0->unk50 = 0;
    ((f32 *)arg0->actorData)[4] = arg0->position[1];
    ((f32 *)arg0->actorData)[5] = 1200.0f;
    if (collectable_isSpawned(0x1E, 1)) {
        actor_mark_delete(arg0);
    }
}

void func_808004F8_chcactusofstrength(Actor *, s32);
u32 character_getActiveIndex(void);
Actor *_subaddiefind_entrypoint_0(f32 *, s32, s32, s32);
void func_800F7F98(u32, s32);

s32 func_80800440_chcactusofstrength(Actor *arg0, s32 arg1, s32 arg2)
{
    Actor *found;

    switch (arg1) {
    case 0xA:
        func_808004F8_chcactusofstrength(arg0, arg2);
        break;
    case 0xB:
        if (arg2 == 2) {
            actor_mark_delete(arg0);
        }
        func_800F7F98(character_getActiveIndex(), 0);
        return 3;
    case 0x95:
        found = _subaddiefind_entrypoint_0(arg0->position, 0x13A, -1, 0);
        if (found != NULL) {
            arg0->unk3C = found->unk0;
        }
        break;
    default:
        return 0;
    }
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cactusofstrength/func_808004F8_chcactusofstrength.s")
#else
// NONMATCHING: spill slots of scale/state/dist are 4 apart and the two floats come from .rodata, not the R_ labels
void func_808004F8_chcactusofstrength(Actor *arg0, s32 arg1)
{
    s32 state;
    f32 scale;
    f32 dist;

    scale = 0.0f;
    state = *(s32 *)&arg0->unk50;
    dist = ((f32 *)arg0->actorData)[5] - ((f32 *)arg0->actorData)[4];
    if (state) {
        if (!func_800CEAA8(0)) {
            return;
        }
    }
    if (*(s32 *)&arg0->unk50 & arg1) {
        return;
    }
    switch (arg1) {
    case 1:
        *(s32 *)&arg0->unk50 |= 1;
        scale = dist * 0.25f;
        break;
    case 2:
        *(s32 *)&arg0->unk50 |= 2;
        scale = dist * 0.25f;
        break;
    case 4:
        *(s32 *)&arg0->unk50 |= 4;
        scale = dist * 0.50001f;
        break;
    }
    if (!state) {
        func_800CE8D8(0, 20.0f, 0x14);
        func_800CE88C(0, 1);
        _subaddieDll_entrypoint_4(arg0, 1);
    }
    func_80101FDC(arg0, 2);
    ((f32 *)arg0->actorData)[3] = sqrtf(10.0f * scale);
    if ((*(s32 *)&arg0->unk50 & 7) != 7) {
        func_800FC618(0xE, -1);
        arg0->unk58 = 0.2f;
        _capod_entrypoint_13(arg0->unk0, NULL, 0xAA, 0x800);
        func_800F7F98(character_getActiveIndex(), 1);
    } else {
        func_800FC618(0x10, -1);
        _capod_entrypoint_13(arg0->unk0, NULL, 2, 0x800);
        func_800F7F98(character_getActiveIndex(), 1);
    }
}
#endif

void func_808006BC_chcactusofstrength(Actor *arg0)
{
    if (((s32 *)arg0)[0x50 / 4] == 0) {
        return;
    }
    if (func_800CEAD0(0) == 0) {
        return;
    }
    if (func_800CEAA8(0)) {
        func_800CE88C(0, 0);
    }
    func_80101FDC(arg0, 3);
}

void _mlwave_entrypoint_0(void *, f32, f32);

void func_80800718_chcactusofstrength(Actor *arg0)
{
    Actor *a;

    a = func_80106790(arg0->unk3C);
    func_80101FDC(a, 2);
    func_80103110(a, 1);
    a->unk58 = 2.5f;
    _mlwave_entrypoint_0(func_80100074(a, 1, 0x1C), 100.0f, 80.0f);
}

void func_800B4470(f32 *, f32 *, s32 *, s32, f32, f32, s32, s32, s32);
void func_800C4104(s32, f32, s32, f32 *, f32, f32);
void _subaddieDll_entrypoint_4(Actor *, u32);

void func_80800780_chcactusofstrength(Actor *arg0)
{
    func_800B4470(arg0->position, NULL, NULL, 1, 0.5f, 0.0f, 0x7D, 0xFA, 0);
    func_800C4104(0x417, 1.0f, 0x7D00, arg0->position, 1250.0f, 2500.0f);
    func_80101FDC(arg0, 1);
    *(s32 *)&arg0->unk50 = 0;
    _subaddieDll_entrypoint_4(arg0, 1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cactusofstrength/func_80800824_chcactusofstrength.s")
#else
// NONMATCHING: every local stack slot is 4-8 bytes high and the frame is 8 too big
void func_80800824_chcactusofstrength(Actor *arg0, f32 arg1)
{
    s32 pad;
    f32 sp80[3];
    f32 sp74[3];
    f32 sp68[3];
    s32 handle;
    s32 i;

    ml_vec3f_copy(sp74, arg0->position);
    ml_vec3f_copy(sp68, sp74);
    sp68[1] += arg1;
    handle = func_800B53A4(2);
    for (i = 0; i < 2; i++) {
        ml_vec3f_getVecFromYaw(sp80, rand_fBounded(0.0f, 270.0f), 20.0f);
        ml_vec3f_add(sp80, sp74);
        func_800BABB8(handle, sp80, sp68, 1.0f, D_80800DD8_chcactusofstrength);
    }
}
#endif

extern u32 D_80800E08_chcactusofstrength[];
void _subaddieaudioloop_entrypoint_2(Actor *);
s32 _subaddieaudioloop_entrypoint_4(Actor *, f32 *, u32, u32 *);
f32 mlAbsF(f32);
f32 ml_min_f(f32, f32);
f32 ml_max_f(f32, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void func_800C31DC(u8, f32);
void func_800C3BDC(u8);
u8 func_800C4350(u8, f32 *, s16 *);

void func_8080094C_chcactusofstrength(Actor *arg0)
{
    s32 pad;
    f32 pitch;

    switch (arg0->unk70_10) {
    case 2:
    case 3:
        if (!arg0->unk5F) {
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800E08_chcactusofstrength);
        }
        if (arg0->unk5F) {
            pitch = mlAbsF(((f32 *)arg0->actorData)[3]);
            pitch = ml_min_f(pitch, 20.0f);
            pitch = ml_max_f(5.0f, pitch);
            pitch = ml_map_f(pitch, 5.0f, 20.0f, 1.1f, 1.4f);
            func_800C4350(arg0->unk5F, arg0->position, NULL);
            func_800C31DC(arg0->unk5F, pitch);
            func_800C3BDC(arg0->unk5F);
        }
        break;
    default:
        _subaddieaudioloop_entrypoint_2(arg0);
        break;
    }
}

extern s32 D_80800E18_chcactusofstrength[];
void _subaddieaudioquick_entrypoint_2(Actor *, f32[3], s32 *);
void _mlwave_entrypoint_1(void *);
f32 _mlwave_entrypoint_5(void *, f32, f32);
s32 _mlwave_entrypoint_8(void *, f32);
void _chexploder_entrypoint_3(void *, void *, u32);
s32 timer_reachedZero(f32 *);
void ml_translateAngleDist(f32 *, f32, f32);

void func_80800A44_chcactusofstrength(Actor *arg0)
{
    s32 pad;
    void *mem;
    f32 pos[3];

    if (arg0->unk70_10 == 2) {
        mem = actor_getAdditionalMem(arg0, 1);
        _mlwave_entrypoint_1(mem);
        arg0->rotation[2] = _mlwave_entrypoint_5(mem, -20.0f, 20.0f);
        if (_mlwave_entrypoint_8(mem, 0.75f) || _mlwave_entrypoint_8(mem, 0.25f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800E18_chcactusofstrength);
        }
        if (timer_reachedZero(&arg0->unk58)) {
            ml_vec3f_copy(pos, (f32 *)arg0->actorData);
            ml_translateAngleDist(pos, arg0->rotation[1], -60.0f);
            pos[1] -= 40.0f;
            _chexploder_entrypoint_3(arg0, pos, 3);
        }
    }
}

void func_80800B24_chcactusofstrength(Actor *arg0)
{
    if (collectable_isSpawned(0x1E, 1)) {
        actor_mark_delete(arg0);
    } else {
        ml_vec3f_copy((f32 *)arg0->actorData, arg0->position);
        arg0->position[1] += 225.0f;
    }
}

Actor *_subaddiefind_entrypoint_0(f32 *, s32, s32, s32);
void func_80800C18_chcactusofstrength(Actor *);

s32 func_80800B90_chcactusofstrength(Actor *arg0, s32 arg1, f32 arg2)
{
    Actor *found;

    switch (arg1) {
    case 0x90:
        func_80800C18_chcactusofstrength(arg0);
        actor_mark_delete(arg0);
        break;
    case 0x95:
        found = _subaddiefind_entrypoint_0(arg0->position, 0x13B, -1, 0);
        if (found != NULL) {
            arg0->unk3C = found->unk0;
        }
        break;
    default:
        return 0;
    }
    return 1;
}

extern s32 D_80800E24_chcactusofstrength[];
extern s32 D_80800E64_chcactusofstrength[];
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);

void func_80800C18_chcactusofstrength(Actor *arg0)
{
    Actor *a;

    a = func_80106790(arg0->unk3C);
    func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800E24_chcactusofstrength);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800E64_chcactusofstrength);
    collectable_spawnItem(0x1E, 1, NULL, 1, NULL);
    *(s32 *)&a->unk50 = 0;
    if (func_800CEAA8(0)) {
        func_800CE88C(0, 0);
    }
}
