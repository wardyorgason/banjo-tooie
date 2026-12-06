#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1E9A960.h"
#include "core2/1EA9160.h"
#include "core2/1EDB4D0.h"
#include "core2/1EC8070.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1EB57A0.h"
#include "core2/1EAAD80.h"
#include "core2/1EB5E70.h"
#include "core2/1ED4E30.h"
#include "core2/1EDAEA0.h"
#include "core2/1ED8C80.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/expression.h"
#include "gc/dialogcamera.h"

extern s32 D_80800E10_chblackeye[];
extern s32 D_80800E20_chblackeye[];
extern s32 D_80800E68_chblackeye[];
extern s32 D_80800E80_chblackeye[];
extern s32 D_80800EAC_chblackeye[];
extern s32 D_80800EB8_chblackeye[];
extern s32 D_80800EE0_chblackeye[];
extern s32 D_80800F18_chblackeye[];
extern s32 D_80800F6C_chblackeye[];
extern s16 D_80800EA0_chblackeye[];
extern s32 D_8080102C_chblackeye[];
extern s32 D_8080103C_chblackeye[];

void func_80800000_chblackeye(Actor* arg0, s32* arg1);

void func_80800000_chblackeye(Actor* arg0, s32* arg1)
{
    if (flag_getValue(0) == 0)
    {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, arg1);
    }
}

void func_8080003C_chblackeye(Actor* arg0)
{
    f32 delta;

    delta = time_getDelta();
    if (0.0f < *(f32*)&arg0->actorData[3]) {
        *(f32*)&arg0->actorData[3] -= delta;
    } else {
        func_800C4B7C(D_80800EA0_chblackeye[rand_iBounded(0, 5)]);
        func_80800000_chblackeye(arg0, D_80800E68_chblackeye);
        *(f32*)&arg0->actorData[3] = rand_fBounded(2.5f, 5.0f);
    }
    if (0.0f < *(f32*)&arg0->actorData[7]) {
        *(f32*)&arg0->actorData[7] -= delta;
    } else {
        func_80800000_chblackeye(arg0, D_80800E80_chblackeye);
        *(f32*)&arg0->actorData[7] = rand_fBounded(2.5f, 5.0f);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/blackeye/func_80800128_chblackeye.s")
#else
// NONMATCHING: spill slot 0x2C vs 0x28, id in v1 vs a1 (extra move), bnez vs bnezl, scheduling
typedef struct {
    u8 pad[0x6C];
    u16 unk6C;
    u16 unk6E;
} BlackeyeUnk6C;

void func_80800128_chblackeye(Actor* arg0, s32 arg1)
{
    s32 var;
    s16 id;
    u32 x;

    var = 4;
    if (func_800DA9E4(0xE4, 1) == 0)
    {
        var = 0xC;
        id = 0x100C;
    }
    else if (arg1 != 0 && collectable_isCollected(0x19, 7) == 0)
    {
        var = 0xC;
        x = arg0->unk6C_0;
        id = x + 0x1010;
        if (x < 2)
        {
            ((BlackeyeUnk6C*)arg0)->unk6E = (((BlackeyeUnk6C*)arg0)->unk6E & 0xFE00) | ((x + 1) & 0x1FF);
        }
        else
        {
            ((BlackeyeUnk6C*)arg0)->unk6E = ((BlackeyeUnk6C*)arg0)->unk6E & 0xFE00;
        }
    }
    else
    {
        id = rand_iBounded(0x100D, 0x1010);
    }
    _subaddiedialog_entrypoint_11(arg0->unk0, id, var, (f32*)D_80800EAC_chblackeye, 0x6E);
    *(u8*)((u8*)arg0 + 0x74) |= 0x40;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/blackeye/func_80800224_chblackeye.s")
#else
// NONMATCHING: only f-register numbers, one spill slot (40 vs 44) and frame size 72 vs 64 differ
void func_80800224_chblackeye(Actor* arg0)
{
    f32* p1;
    f32* p2;
    f32 a;
    f32 b;
    s32 i;

    p1 = (f32*)arg0->actorData;
    p2 = (f32*)&arg0->actorData[4];
    ml_vec3f_assign_value(p1, -250.0f, 0.0f, -200.0f);
    ml_vec3f_assign_value(p2, 250.0f, 450.0f, -950.0f);
    ml_vec3f_apply_scale(p1, arg0->scale);
    ml_vec3f_apply_scale(p2, arg0->scale);
    func_800EF934(p1, p1, arg0->rotation[1]);
    func_800EF934(p2, p2, arg0->rotation[1]);
    ml_vec3f_add(p2, arg0->position);
    ml_vec3f_add(p1, arg0->position);
    for (i = 0; i < 3; i++)
    {
        a = ((f32*)arg0->actorData)[i];
        b = ((f32*)arg0->actorData)[4 + i];
        if (a < b)
        {
            ((f32*)arg0->actorData)[4 + i] = a;
            ((f32*)arg0->actorData)[i] = b;
        }
    }
}
#endif

void func_80800314_chblackeye(Actor* arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    switch (arg1)
    {
        case 1:
            ml_vec3f_copy((f32*)arg0->actorData, arg0->position);
            ml_translateAngleDist((f32*)arg0->actorData, arg0->rotation[1] + 180.0f, arg0->scale * 350.0f);
            break;
        case 2:
        case 3:
            func_80800224_chblackeye(arg0);
            break;
    }
}

void func_808003C0_chblackeye(Actor* arg0)
{
    arg0->unk64_20 = 1;
    arg0->unk64_19 = collectable_isCollected(0x19, 7);
    if (arg0->unk64_19 == 0)
    {
        func_80800314_chblackeye(arg0, 1);
        return;
    }
    func_80800314_chblackeye(arg0, 3);
}

void func_80800444_chblackeye(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/blackeye/func_80800478_chblackeye.s")
#else
// NONMATCHING: register numbers (v1 vs t1) and .rodata vs R_ float labels only
void func_80800478_chblackeye(Actor* arg0)
{
    f32 sp3C[3];
    s32 obj;
    s16 a;
    s16 b;

    obj = func_800B53A4(4);
    a = arg0->scale * -5.0f;
    b = arg0->scale * 5.0f;
    func_800BA6B0(obj, a, -10, a, b, -15, b);
    func_800BA4D0((unkStruct800BA198*)obj, (s16)(arg0->scale * 350.0f));
    func_800BA7C4((unkStruct800BA198*)obj, arg0->scale * 0.06f, arg0->scale * 0.1f);
    func_800BA7FC((unkStruct800BA198*)obj, arg0->scale * 0.03f, arg0->scale * 0.03f);
    func_800BA994((unkStruct800BA198*)obj, 0x19, arg0->rotation[1] + 155.0f, 0x19, 45,
                  arg0->rotation[1] + 205.0f, 75);
    func_800DBEFC((UNKfunc_800DBEB0_ARG0*)arg0->unk0->unk4, 4, sp3C);
    func_800BABB8(obj, sp3C, 0, 1.0f, D_80800EB8_chblackeye);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/blackeye/func_8080061C_chblackeye.s")
#else
// NONMATCHING: only t-register numbers, and the float labels are .rodata here vs R_80800DCC/DD0/DD4 (earlier float function in this file is still a pragma)
void func_8080061C_chblackeye(Actor* arg0)
{
    f32 sp3C[3];
    s32 obj;
    s16 a;
    s16 b;

    obj = func_800B53A4(0xA);
    a = arg0->scale * -30.0f;
    b = arg0->scale * 30.0f;
    func_800BA6B0(obj, a, 0, a, b, 0, b);
    func_800BA4D0((unkStruct800BA198*)obj, (s16)(arg0->scale * 350.0f));
    func_800BA7C4((unkStruct800BA198*)obj, arg0->scale * 0.06f, arg0->scale * 0.1f);
    func_800BA7FC((unkStruct800BA198*)obj, arg0->scale * 0.03f, arg0->scale * 0.03f);
    func_800DBEFC((UNKfunc_800DBEB0_ARG0*)arg0->unk0->unk4, 4, sp3C);
    func_800BABB8(obj, sp3C, 0, 1.0f, D_80800EE0_chblackeye);
    func_80800000_chblackeye(arg0, D_80800E10_chblackeye);
}
#endif

void func_80800774_chblackeye(Actor* arg0)
{
    f32 sp2C[3];

    ml_vec3f_assign_value(sp2C, 0.0f, 40.0f, -800.0f);
    ml_vec3f_apply_scale(sp2C, arg0->scale);
    func_800EF934(sp2C, sp2C, arg0->rotation[1]);
    ml_vec3f_add(sp2C, arg0->position);
    func_800BBCB8(sp2C, sp2C, 1.0f, 3, D_80800F18_chblackeye);
    func_800BBCB8(sp2C, sp2C, 1.0f, 1, D_80800F6C_chblackeye);
    func_80800000_chblackeye(arg0, D_80800E20_chblackeye);
    arg0->unk64_20 = 0;
}

extern s32 D_80800E00_chblackeye[];
extern s32 D_80800E50_chblackeye[];
extern s32 D_80800E60_chblackeye[];
extern f32 D_80800FB8_chblackeye[];
extern f32 D_80800FF8_chblackeye[];
extern f32 D_80801004_chblackeye[];
extern f32 D_8080101C_chblackeye[];
extern f32 D_80801024_chblackeye[];
void func_8008FA94(s32, s32);
void func_80800128_chblackeye(Actor*, s32);
void func_80800478_chblackeye(Actor*);
void func_8080061C_chblackeye(Actor*);

void func_80800838_chblackeye(Actor* arg0)
{
    f32 sp44;
    f32 sp38[3];
    f32 sp2C[3];

    if (!arg0->unk70_3) {
        return;
    }
    _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    func_8080003C_chblackeye(arg0);
    switch (arg0->unk70_10) {
        case 1:
            if (arg0->unk7C_12 && func_80101E4C(arg0, D_80800FB8_chblackeye)) {
                func_8080061C_chblackeye(arg0);
            }
            if (func_80101E4C(arg0, D_80800FF8_chblackeye)) {
                func_80800000_chblackeye(arg0, D_80800E00_chblackeye);
            } else if (func_80101E4C(arg0, D_80801004_chblackeye)) {
                func_80800000_chblackeye(arg0, D_80800E50_chblackeye);
            }
            func_8008FB10((f32*)&arg0->actorData[0], arg0->scale * 600.0f, 0.0f, arg0->scale * 250.0f);
            break;
        case 2:
            sp44 = func_80101F24(arg0);
            if (func_80101E4C(arg0, D_8080101C_chblackeye)) {
                func_80800000_chblackeye(arg0, D_80800E00_chblackeye);
            } else if (func_80101E4C(arg0, D_80801024_chblackeye)) {
                func_80800000_chblackeye(arg0, D_80800E50_chblackeye);
            } else if (func_80101E14(arg0, 0.04f)) {
                func_80800000_chblackeye(arg0, D_80800E60_chblackeye);
            } else if (func_80101DDC(arg0)) {
                func_80800314_chblackeye(arg0, 3);
            } else if (func_80101E14(arg0, 0.815f)) {
                func_80800774_chblackeye(arg0);
            }
            if (arg0->unk7C_12 && sp44 > 0.73f && sp44 < 0.83f) {
                func_80800478_chblackeye(arg0);
            }
            func_8008FA94((s32)&arg0->actorData[4], (s32)&arg0->actorData[0]);
            break;
        case 3:
            func_8008FA94((s32)&arg0->actorData[4], (s32)&arg0->actorData[0]);
            break;
    }
    if (arg0->unk7C_12) {
        func_800DBEFC((UNKfunc_800DBEB0_ARG0*)arg0->unk0->unk4, 4, sp38);
        func_8008FB10(sp38, 10.0f, -50.0f, 50.0f);
    }
    if (!arg0->unk74_30) {
        if (func_8010CAC0(arg0->position, 500) && func_8008FA60(1, 0)) {
            sp2C[0] = arg0->position[0];
            sp2C[1] = arg0->position[1] + 100.0f;
            sp2C[2] = arg0->position[2];
            if (_subaddiedialog_entrypoint_4(sp2C, 500, 0)) {
                func_80800128_chblackeye(arg0, 1);
            } else if (arg0->unk58 <= 0.0f) {
                func_80800128_chblackeye(arg0, 0);
            }
        }
    }
    if (0.0f < arg0->unk58 && !arg0->unk74_30) {
        arg0->unk58 -= time_getDelta();
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/blackeye/func_80800BC4_chblackeye.s")
#else
// NONMATCHING: return-1 tail: li v0,1 hoisted into the branch delay path and the shared trailing li v0,1 is dropped
typedef struct {
    s16 unk0;
    s16 unk2;
} BlackeyeArg2;

s32 func_80800BC4_chblackeye(Actor* arg0, s32 arg1, BlackeyeArg2 arg2)
{
    f32 sp34[3];
    f32 sp28[3];

    switch (arg1)
    {
        case 0x29:
            _suexpression_entrypoint_7(arg0, 1, 0x6E);
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 15.0f);
            return 1;
        case 0x2A:
            _suexpression_entrypoint_8(arg0, 1);
            return 1;
        case 0x2E:
            arg0->unk74_30 = 0;
            if (arg2.unk0 == 0x1012)
            {
                inventory_addValue(0x4E, 2);
                collectable_collectItem(0x19, 7);
                collectable_collectItem(0x1A, 7);
                func_800FC660(0xE);
                arg0->unk64_19 = 1;
                func_80800314_chblackeye(arg0, 2);
            }
            arg0->unk58 = 25.0f;
            break;
        case 0x52:
            switch (arg0->unk70_10)
            {
                case 1:
                case 2:
                    ml_vec3f_copy(sp34, arg0->position);
                    ml_translateAngleDist(sp34, arg0->rotation[1], -150.0f);
                    _gcdialogcamera_entrypoint_3((f32*)D_8080102C_chblackeye, arg0->scale);
                    _gcdialogcamera_entrypoint_4(sp34);
                    break;
                case 3:
                    ml_vec3f_copy(sp28, arg0->position);
                    ml_translateAngleDist(sp28, arg0->rotation[1], -450.0f);
                    _gcdialogcamera_entrypoint_3((f32*)D_8080103C_chblackeye, arg0->scale);
                    _gcdialogcamera_entrypoint_4(sp28);
                    break;
            }
            return 1;
        case 0x1F:
            func_801015D0(arg0);
            func_800DF744(3, arg0->unk64_20);
            func_800DF744(4, 1);
            return 1;
        default:
            return 0;
    }
    return 1;
}
#endif

extern ActorData D_8080104C_chblackeye;
ActorData* chblackeye_entrypoint_0()
{
    return &D_8080104C_chblackeye;
}
