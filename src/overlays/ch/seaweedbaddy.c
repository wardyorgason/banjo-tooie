#include "common.h"
#include "su/deflect.h"
#include "su/baddierouteDll.h"
#include "su/baddieDll.h"
#include "su/chase.h"
#include "core2/1EE5DF0.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EE06E0.h"
#include "ch/exploder.h"
#include "su/baddieaudioquick.h"
#include "core2/1EDCA30.h"
#include "core2/1ECA640.h"
#include "core1/1E2B200.h"

extern ActorData D_80800EB4_chseaweedbaddy;
ActorData* chseaweedbaddy_entrypoint_0()
{
    return &D_80800EB4_chseaweedbaddy;
}
extern ActorData D_80800EFC_chseaweedbaddy;
ActorData* chseaweedbaddy_entrypoint_1()
{
    return &D_80800EFC_chseaweedbaddy;
}
typedef struct {
    f32 unk0[3];
    f32 unkC;
    s32 unk10;
    f32 unk14[3];
} SeaweedExtra2;

f32 time_getDelta(void);
s32 timer_reachedZero(f32*);
s32 func_80101DDC(Actor*);
f32 _subaddiejoy_entrypoint_9(Actor*, f32*, s32);
f32 func_80102D78(Actor*, f32*);
f32 func_800F1FF0(f32, f32, f32, f32, f32);
f32 func_800F15F8(f32, f32, f32);
s32 func_8010B990(Actor*, s32);
s32 func_8080082C_chseaweedbaddy(Actor*);
s32 func_80800910_chseaweedbaddy(Actor*);
void func_80800710_chseaweedbaddy(Actor*, s32);
void func_80800CE0_chseaweedbaddy(Actor*, f32);
extern u32 D_80800F44_chseaweedbaddy;
extern u32 D_80800F50_chseaweedbaddy;
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_80800018_chseaweedbaddy.s")
#else
// NONMATCHING: frame 72 vs 80; local stack slots (delta/sp48/extra/pointer) all shifted down; jump table in .rodata
void func_80800018_chseaweedbaddy(Actor* arg0)
{
    f32 delta;
    f32 sp48;
    SeaweedExtra2* extra;
    f32* p;
    f32 prevRot;
    f32 ret;

    sp48 = 0.0f;
    extra = actor_getAdditionalMem(arg0, 1);
    if (arg0->unk7A_2) {
        return;
    }
    delta = time_getDelta();
    timer_reachedZero(&arg0->unk58);
    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
    case 1:
        if (func_8080082C_chseaweedbaddy(arg0)) {
            func_80800710_chseaweedbaddy(arg0, 2);
        }
        break;
    case 2:
        sp48 = 700.0f;
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800F44_chseaweedbaddy, 0.2f);
        if (func_80101DDC(arg0)) {
            func_80800710_chseaweedbaddy(arg0, 3);
        }
        break;
    case 3:
        sp48 = 700.0f;
        p = (f32*)arg0->actorData;
        func_8010D254(p);
        if (arg0->unk64_29) {
            ret = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
            extra->unkC = arg0->unk54;
            ml_vec3f_getVecFromYaw((f32*)(arg0->actorData + 4), extra->unkC, ret * 350.0f);
            func_8010B990(arg0, 0x205027);
        } else {
            if (_subaddierouteDll_entrypoint_4(arg0)) {
                arg0->unk54 = func_80102D78(arg0, p);
                p = extra->unk14;
                _subaddierouteDll_entrypoint_7(arg0, p, extra->unkC, arg0->unk54, 100.0f, 0x5000);
                extra->unk10 = *(u16*)((u8*)p + 6);
            }
            extra->unkC = func_800F1FF0(extra->unkC, arg0->unk54, 0.2f, 2.0f, time_getDelta() * 450.0f);
            ml_vec3f_getVecFromYaw((f32*)(arg0->actorData + 4), extra->unkC, 350.0f);
            func_8010B990(arg0, 0x5307);
        }
        if (func_80800910_chseaweedbaddy(arg0)) {
            func_80800710_chseaweedbaddy(arg0, 6);
        }
        break;
    case 4:
        if (func_80101DDC(arg0)) {
            func_80800710_chseaweedbaddy(arg0, 5);
        }
        break;
    case 5:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800F50_chseaweedbaddy, 0.2f);
        if (func_80101DDC(arg0)) {
            func_80800710_chseaweedbaddy(arg0, 6);
        }
        break;
    case 6:
        sp48 = 300.0f;
        if (_subaddierouteDll_entrypoint_4(arg0)) {
            arg0->unk54 = func_80102D78(arg0, (f32*)arg0->actorData);
            p = extra->unk14;
            _subaddierouteDll_entrypoint_7(arg0, p, extra->unkC, arg0->unk54, 100.0f, 0x5000);
            extra->unk10 = *(u16*)((u8*)p + 6);
        }
        p = (f32*)arg0->actorData;
        extra->unkC = func_800F1FF0(extra->unkC, arg0->unk54, 0.2f, 2.0f, time_getDelta() * 450.0f);
        ml_vec3f_getVecFromYaw((f32*)(arg0->actorData + 4), extra->unkC, 350.0f);
        func_8010B990(arg0, 0x5307);
        if (ml_vec3f_distance_sq(arg0->position, p) < 6400.0f) {
            func_80800710_chseaweedbaddy(arg0, 7);
        } else if (func_8080082C_chseaweedbaddy(arg0)) {
            func_80800710_chseaweedbaddy(arg0, 3);
        }
        break;
    case 7:
        if (func_80101DDC(arg0)) {
            func_80800710_chseaweedbaddy(arg0, 1);
        }
        break;
    }
    prevRot = arg0->rotation[1];
    arg0->unk50 = func_800F15F8(arg0->unk50, sp48, delta * 800.0f);
    arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] + arg0->unk50 * delta);
    func_80800CE0_chseaweedbaddy(arg0, prevRot);
}
#endif

void func_8080043C_chseaweedbaddy(Actor* arg0)
{
    _sudeflect_entrypoint_1(arg0->position, arg0->scale * 120.0f, arg0->scale * 100.0f, 0.0f, 0xA);
}

typedef struct {
    f32 unk0[3];
    u8 padC[4];
    s32 unk10;
    f32 unk14[3];
} SeaweedExtra;

extern void func_808009BC_chseaweedbaddy(Actor*);
void func_80800498_chseaweedbaddy(Actor* arg0)
{
    SeaweedExtra* extra;

    if (rand_percentChance(0.4f)) {
        func_808009BC_chseaweedbaddy(arg0);
    }
    _subaddieDll_entrypoint_1(arg0);
    func_80107200(arg0);
    extra = actor_getAdditionalMem(arg0, 1);
    _subaddierouteDll_entrypoint_3(arg0, (u8*)extra + 0x14, arg0->position);
    extra->unk10 = 0;
    ml_vec3f_copy(extra->unk0, arg0->position);
    func_80102FDC(arg0, arg0->scale * 0.7f);
    arg0->unk50 = 0.0f;
    func_80101EE4(arg0, rand_f());
}

void _subaddiefade_entrypoint_3(Actor*);
void func_808007E4_chseaweedbaddy(Actor*, s32);
void func_80800BCC_chseaweedbaddy(Actor*);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_80800554_chseaweedbaddy.s")
#else
// NONMATCHING: arg2 kept in a2 instead of spilled/reloaded from 0x20(sp), switch/delay-slot scheduling, case 2 shared-return branch shape
s32 func_80800554_chseaweedbaddy(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x3F:
        func_808007E4_chseaweedbaddy(arg0, arg2);
        return 1;
    case 0x40:
        _chexploder_entrypoint_3(arg0, (u8*)arg0 + 4, 4);
        return 1;
    case 0x90:
        func_80800BCC_chseaweedbaddy(arg0);
        return 1;
    case 0x95:
        _subaddierouteDll_entrypoint_1(arg0);
        return 1;
    case 0x8F:
        if (arg2 == 0) {
            func_80800710_chseaweedbaddy(arg0, 1);
        }
        return 1;
    case 0x2:
        if (_subaddieDll_entrypoint_3(arg0) == 0) {
            if (func_80107070(arg0, 1) != 0) {
                return 1;
            }
            _subaddiefade_entrypoint_3(arg0);
            return 1;
        }
        func_80800710_chseaweedbaddy(arg0, 6);
        return 1;
    }
    return 0;
}
#endif

extern f32 rand_f(void);
extern void func_80101EE4(Actor*, f32);
extern void func_80102FDC(Actor*, f32);
void func_8080065C_chseaweedbaddy(Actor* arg0)
{
    func_80102FDC(arg0, arg0->scale * 0.7f);
    func_80101EE4(arg0, rand_f());
}

extern void func_800DF744(s32, s32);
extern void func_80101870(Actor*, void*);
void func_808006A8_chseaweedbaddy(Actor* arg0, void* arg1)
{
    func_800DF744(1, 0);
    func_800DF744(2, 0);
    func_800DF744(3, 1);
    func_800DF744(4, 0);
    func_800DF744(5, 1);
    func_80101870(arg0, arg1);
}

void func_80800710_chseaweedbaddy(Actor* arg0, s32 arg1)
{
    f32* extra;

    extra = actor_getAdditionalMem(arg0, 1);
    switch (arg1) {
    case 1:
        _subaddieDll_entrypoint_4(arg0, 0);
        goto tail;
    case 2:
        _subaddieDll_entrypoint_4(arg0, 1);
        goto tail;
    case 3:
        func_8010D254((f32*)arg0->actorData);
        extra[3] = func_8010CD28(arg0);
        break;
    case 4:
    case 5:
        break;
    case 6:
        ml_vec3f_copy((f32*)arg0->actorData, extra);
        arg0->unk58 = 1.4f;
        break;
    case 7:
        arg0->unk58 = 1.4f;
        break;
    }
    tail:
    func_80102424(arg0, arg1);
}

typedef struct {
    u8 pad0[0x72];
    u16 unk72;
    u8 pad74[4];
    u32 pad78 : 29;
    u32 unk78_2 : 1;
    u32 pad78_0 : 2;
} SeaweedActor;

extern void func_80800710_chseaweedbaddy(Actor*, s32);
void func_808007E4_chseaweedbaddy(Actor* arg0, s32 arg1)
{
    SeaweedActor* a = (SeaweedActor*)arg0;

    if (!a->unk78_2 && ((u32)a->unk72 >> 10) != 4) {
        func_80800710_chseaweedbaddy(arg0, 4);
    }
}

extern s32 func_801072A8(Actor*);
extern s32 func_8010C668(Actor*, f32*, f32, f32);
s32 func_8080082C_chseaweedbaddy(Actor* arg0)
{
    if (0.0f < arg0->unk58) {
        return 0;
    }
    if (arg0->unk64_29) {
        return 1;
    }
    if (func_801072A8(arg0)) {
        return 0;
    }
    if (!_subaddierouteDll_entrypoint_4(arg0)) {
        return 0;
    }
    if (!func_8010C9FC(arg0->position, 0x3E8, 0x1F4, -0x32)) {
        return 0;
    }
    if (!func_8010C668(arg0, arg0->position, 1000.0f, -200.0f)) {
        return 0;
    }
    return _suchase_entrypoint_0() == (Unk80132ED0*)arg0->unk0;
}

s32 func_80800910_chseaweedbaddy(Actor* arg0)
{
    if (arg0->unk64_29) {
        return 0;
    }
    if (!_subaddierouteDll_entrypoint_4(arg0)) {
        return 0;
    }
    if (!func_8010C9FC(arg0->position, 0x3E8, 0x1F4, -0x32)) {
        return 1;
    }
    if (!func_8010C668(arg0, arg0->position, 1000.0f, -200.0f)) {
        return 1;
    }
    return _suchase_entrypoint_0() != (Unk80132ED0*)arg0->unk0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_808009BC_chseaweedbaddy.s")
#else
// NONMATCHING: loop end pointer strength-reduced (original recomputes &list[count] each pass), registers/frame size, 3500.0f in .rodata not R_80800E2C
s32 _subaddiefind_entrypoint_5(s32, Actor **, s32, f32 *, f32, f32 (*)(f32 *, f32 *));
void func_808009BC_chseaweedbaddy(Actor* arg0)
{
    Actor* list[8];
    Actor** p;
    Actor* best;
    f32 tmp[3];
    f32 fs1;
    f32 fs2;
    s32 count;

    count = _subaddiefind_entrypoint_5(0x35D, list, 8, arg0->position, 3500.0f, ml_vec3f_distance_sq);
    if (count > 0) {
        p = list;
        do {
            if (mlAbsF((*p)->position[1] - arg0->position[1]) > 800.0f) {
                count--;
                *p = list[count];
            } else {
                p++;
            }
        } while (p < &list[count]);
    }
    if (count != 0) {
        best = list[rand_iBounded(0, count)];
        ml_vec3f_copy(tmp, arg0->position);
        ml_vec3f_copy(arg0->position, best->position);
        ml_vec3f_copy(best->position, tmp);
        fs1 = best->rotation[1];
        fs2 = arg0->rotation[1];
        arg0->rotation[1] = fs1;
        best->rotation[1] = fs2;
        fs1 = arg0->unk74_7;
        arg0->unk74_7 = best->unk74_7;
        best->unk74_7 = fs1;
        func_80103014(best);
    }
}
#endif

extern void _chexploder_entrypoint_10(Actor*, void*);
extern void _chexploder_entrypoint_14(Actor*, s32);
extern s32 D_80800F9C_chseaweedbaddy[];
extern s32 D_80800F5C_chseaweedbaddy[];
extern s32 D_80800F90_chseaweedbaddy[];
extern s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);
void func_80800BCC_chseaweedbaddy(Actor* arg0)
{
    f32 sp30[4];
    Actor* a;

    a = func_80106790((Unk80132ED0*)func_80101080());
    _chexploder_entrypoint_9(a, 1, 0);
    _chexploder_entrypoint_9(a, 2, 0);
    _chexploder_entrypoint_9(a, 3, 0);
    _chexploder_entrypoint_9(a, 4, 1);
    _chexploder_entrypoint_9(a, 5, 0);
    _chexploder_entrypoint_10(a, D_80800F9C_chseaweedbaddy);
    _chexploder_entrypoint_6(a, 500.0f, 600.0f);
    _chexploder_entrypoint_14(a, 3);
    func_80103DFC(arg0, sp30);
    func_800BBCB8(sp30, sp30, arg0->scale, 4, D_80800F5C_chseaweedbaddy);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800F90_chseaweedbaddy);
    if (!func_80107070(arg0, 3)) {
        actor_mark_delete(arg0);
    }
}

extern f32 D_80800FAC_chseaweedbaddy[];
extern f32 D_80800FB4_chseaweedbaddy[];
extern void func_800C4B64(f32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_80800CE0_chseaweedbaddy.s")
#else
// NONMATCHING: register numbers swapped (s1/s2) and 1.15f lands in .rodata instead of R_80800E30 (func_808009BC above still a pragma)
void func_80800CE0_chseaweedbaddy(Actor* arg0, f32 arg1)
{
    f32* p;
    s32 flag;

    flag = 0;
    for (p = D_80800FAC_chseaweedbaddy; p != D_80800FB4_chseaweedbaddy; p++) {
        if (ml_absNormalizeAngle_f(arg1) <= *p) {
            if (*p < ml_absNormalizeAngle_f(arg0->rotation[1])) {
                flag = 1;
                break;
            }
        }
    }
    if (flag && 100.0f < arg0->unk50) {
        func_800C4B64(ml_map_f(arg0->unk50, 100.0f, 700.0f, 1.0f, 1.15f));
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, (s32*)D_80800FB4_chseaweedbaddy);
    }
}
#endif
