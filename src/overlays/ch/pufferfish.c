#include "common.h"

s32 _subaddieDll_entrypoint_1(Actor*);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
void actor_mark_delete(Actor*);
s32 actor_disableCollision(Actor*);
void func_80101CDC(Actor*, f32);
s32 func_80107070(Actor*, s32);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
void* func_800CC63C(s32, s32);
f32 func_80102D78(Actor*, f32*);
void func_80102924(Actor*, f32);
void func_80800274_chpufferfish(Actor*, s32);
void func_8080086C_chpufferfish(Actor*, s32);
void func_8080093C_chpufferfish(Actor*, s32);
f32 func_80101F24(Actor*);
void func_80102424(Actor*, s32);
void func_80101EE4(Actor*, f32);
s32 func_80101DDC(Actor*);
s32 func_80101E14(Actor*, f32);
s32 func_8010C9B0(f32[3], u32);
s32 timer_reachedZero_dupe(f32*);
s32 _subaddiejoy_entrypoint_6(Actor*, s32);
void _subaddieaudioloop_entrypoint_0(Actor*, f32);
void _subaddieaudioloop_entrypoint_2(Actor*);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
f32 ml_mapNormal_f(f32, f32, f32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
s32 _subaddieskeleton_entrypoint_2(Unk80132ED0*, s32, f32*);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
s32 _fxairbub_entrypoint_1(f32[3], f32, f32, f32);
void func_800BA994(s32, s16, s16, s16, s16, s16, s16);
void func_800BA22C(s32, s32);
void func_80102950(Actor*, f32);
void func_8010CE28(Actor*, f32*);
f32 ml_normalizeAngle_f(f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 func_800F1DCC(f32, f32);
f32 func_800F15F8(f32, f32, f32);
f32 func_800F1FF0(f32, f32, f32, f32, f32);
void func_80102BAC(Actor*, f32, f32, f32);
void func_80102C58(Actor*, f32, f32, f32);
s32 _subaddieDll_entrypoint_11(Actor*, s32, s32);

extern s32 D_80801298_chpufferfish;

extern s32 D_80801288_chpufferfish;
extern s32 D_80801238_chpufferfish;
extern s32 D_8080119C_chpufferfish;
extern s32 D_808011D0_chpufferfish;
extern s32 D_80801204_chpufferfish;

void func_80800000_chpufferfish(Actor* arg0)
{
    if (_subaddieDll_entrypoint_1(arg0) == 0)
    {
        actor_mark_delete(arg0);
    }
    else
    {
        *(f32 *)&arg0->actorData[7] = arg0->scale;
    }
}

void func_80800518_chpufferfish(Actor*);
void func_8010D690(Actor*);
void func_80800F30_chpufferfish(Actor*);
void func_80800AB0_chpufferfish(Actor*, s32, f32, f32);
void func_80800E20_chpufferfish(Actor*);
s32 func_8010BA80(Actor*, s32, s32);
s32 func_8010C500(Actor*);
s32 func_8008FCC8(Unk80132ED0*);

void func_80800040_chpufferfish(Actor* arg0)
{
    func_80800518_chpufferfish(arg0);
    func_8010D690(arg0);
    switch (arg0->unk79_4) {
    case 0:
        if (arg0->unk64_29) {
            func_80800F30_chpufferfish(arg0);
            return;
        }
        func_80800AB0_chpufferfish(arg0, 1, 300.0f, 300.0f);
        func_80800E20_chpufferfish(arg0);
        if (func_8010BA80(arg0, 0x26, 0x10)) {
            arg0->unk54 += 10.0f;
        }
        if (func_8010C500(arg0)) {
            if (arg0->unk58 == 0.0f) {
                if (func_8008FCC8(arg0->unk0) == 0x14) {
                    func_80800274_chpufferfish(arg0, 2);
                } else {
                    func_80800274_chpufferfish(arg0, 1);
                }
            }
        }
        break;
    case 1:
        func_80800AB0_chpufferfish(arg0, 2, 600.0f, 600.0f);
        func_80800E20_chpufferfish(arg0);
        if (func_8010BA80(arg0, 0x26, 0x10)) {
            arg0->unk54 += 10.0f;
        }
        if (func_8010C500(arg0) == 0) {
            func_80800274_chpufferfish(arg0, 0);
        }
        break;
    case 2:
        func_80800AB0_chpufferfish(arg0, 4, 450.0f, 550.0f);
        func_80800E20_chpufferfish(arg0);
        if (func_8010BA80(arg0, 0x26, 0x10)) {
            arg0->unk54 += 10.0f;
        }
        if (func_8010C500(arg0) && func_8008FCC8(arg0->unk0) == 0x14) {
            break;
        }
        if (arg0->unk58 == 0.0f) {
            func_80800274_chpufferfish(arg0, 0);
        }
        break;
    case 3:
    case 4:
    default:
        break;
    }
}

void func_80800274_chpufferfish(Actor* arg0, s32 arg1)
{
    switch (arg1)
    {
    case 0:
        arg0->unk58 = 5.0f;
        break;
    case 1:
        break;
    case 3:
        func_8080086C_chpufferfish(arg0, 2);
        func_80101CDC(arg0, 0.5f);
        actor_disableCollision(arg0);
        break;
    case 4:
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80801288_chpufferfish);
        func_800BBCB8(arg0->position, arg0->position, arg0->scale, 10, &D_80801238_chpufferfish);
        func_800BBCB8(arg0->position, arg0->position, arg0->scale, 2, &D_8080119C_chpufferfish);
        func_800BBCB8(arg0->position, arg0->position, arg0->scale, 0x10, &D_808011D0_chpufferfish);
        func_800BBCB8(arg0->position, arg0->position, arg0->scale, 6, &D_80801204_chpufferfish);
        if (func_80107070(arg0, 3) == 0)
        {
            actor_mark_delete(arg0);
        }
        break;
    }
    arg0->unk79_4 = arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/pufferfish/func_808003C8_chpufferfish.s")
#else
// NONMATCHING: constant 1 kept in v0 vs at for beql compare (register choice)
s32 func_808003C8_chpufferfish(Actor* arg0, s32 arg1, s32 arg2)
{
    f32* p;
    f32 f;

    switch (arg1) {
    case 0x3E:
        p = func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1);
        f = func_80102D78(arg0, p);
        func_80102924(arg0, f);
        func_80800274_chpufferfish(arg0, 2);
        return 1;
    case 0x40:
        func_80800274_chpufferfish(arg0, 3);
        return 1;
    case 0x8F:
        switch (arg2) {
        case 2:
        case 3:
            break;
        case 1:
        case 4:
            func_80800274_chpufferfish(arg0, 0);
            func_8080086C_chpufferfish(arg0, 1);
            break;
        }
        return 1;
    case 1:
        func_80800274_chpufferfish(arg0, 0);
        if (arg0->unk70_10 != 1) {
            func_8080086C_chpufferfish(arg0, 4);
        }
        *(f32*)&arg0->actorData[5] = 2.0f;
        return 1;
    case 2:
        func_80800274_chpufferfish(arg0, 0);
        func_80107070(arg0, 1);
        return 1;
    }
    return 0;
}
#endif

void func_80800518_chpufferfish(Actor* arg0)
{
    f32 temp;
    f32 temp2;
    f32 s;

    switch (arg0->unk70_10)
    {
    case 1:
        if (func_80101F24(arg0) > 0.1f && func_80101F24(arg0) < 0.7f && rand_f() < 0.5f)
        {
            func_8080093C_chpufferfish(arg0, 1);
        }
        if (arg0->unk64_29)
        {
            if (timer_reachedZero_dupe((f32 *)&arg0->actorData[5]) && _subaddiejoy_entrypoint_6(arg0, 1))
            {
                func_8080086C_chpufferfish(arg0, 2);
            }
        }
        else if (timer_reachedZero_dupe(&arg0->unk58) && func_8010C9B0(arg0->position, 500))
        {
            func_8080086C_chpufferfish(arg0, 2);
        }
        break;
    case 3:
        if (func_80101F24(arg0) > 0.1f && func_80101F24(arg0) < 0.7f && rand_f() < 0.5f)
        {
            func_8080093C_chpufferfish(arg0, 1);
        }
        if (arg0->unk64_29)
        {
            if (_subaddiejoy_entrypoint_6(arg0, 0))
            {
                func_8080086C_chpufferfish(arg0, 4);
            }
        }
        else if (func_80101E14(arg0, 0.999f))
        {
            func_8080086C_chpufferfish(arg0, 4);
        }
        break;
    case 2:
        temp = func_80101F24(arg0);
        s = *(f32 *)&arg0->actorData[7];
        arg0->scale = ml_mapNormal_f(temp, s, s + s);
        if (func_80101DDC(arg0))
        {
            _subaddieaudioloop_entrypoint_2(arg0);
            if (arg0->unk79_4 == 3)
            {
                func_80800274_chpufferfish(arg0, 4);
            }
            else
            {
                func_8080086C_chpufferfish(arg0, 3);
            }
        }
        else
        {
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, &D_80801298_chpufferfish);
            _subaddieaudioloop_entrypoint_0(arg0, ml_mapNormal_f(temp, 0.8f, 1.4f));
        }
        break;
    case 4:
        temp2 = func_80101F24(arg0);
        s = *(f32 *)&arg0->actorData[7];
        arg0->scale = ml_mapNormal_f(temp2, s, s + s);
        if (func_80101E14(arg0, 0.1f))
        {
            _subaddieaudioloop_entrypoint_2(arg0);
            func_8080086C_chpufferfish(arg0, 1);
        }
        else
        {
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, &D_80801298_chpufferfish);
            _subaddieaudioloop_entrypoint_0(arg0, ml_mapNormal_f(temp2, 0.8f, 1.4f));
        }
        func_8080093C_chpufferfish(arg0, 1);
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/pufferfish/func_8080086C_chpufferfish.s")
#else
// NONMATCHING: case-3 compare constant in v1 vs at, delay-slot nop
void func_8080086C_chpufferfish(Actor* arg0, s32 arg1) {
    s32 state;

    state = arg0->unk70_10;
    func_80102424(arg0, arg1);
    switch (arg1) {
    case 1:
        arg0->scale = *(f32*)&arg0->actorData[7];
        break;
    case 2:
        if (state == 1) {
            func_80101EE4(arg0, 0.0f);
        }
        break;
    case 3:
        arg0->scale = *(f32*)&arg0->actorData[7] * 2.0f;
        break;
    case 4:
        if (state == 1) {
            func_80101EE4(arg0, 0.999f);
        }
        arg0->unk58 = 5.0f;
        *(f32*)&arg0->actorData[5] = 2.0f;
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/pufferfish/func_8080093C_chpufferfish.s")
#else
// NONMATCHING: load scheduling and one commutative add operand order only
void func_8080093C_chpufferfish(Actor* arg0, s32 arg1)
{
    f32 v[3];
    s32 handle;
    f32 f;
    f32 y;
    f32 x;

    if (_subaddieskeleton_entrypoint_2(arg0->unk0, 4, v) == 0)
    {
        return;
    }
    x = rand_fBounded(-20.0f, 20.0f);
    y = rand_fBounded(-20.0f, 20.0f);
    ml_vec3f_assign_value(v, x + v[0], y + v[1], rand_fBounded(-20.0f, 20.0f) + v[2]);
    handle = _fxairbub_entrypoint_1(v, 1.0f, v[1] + 1000.0f, arg0->scale);
    f = *(f32 *)&arg0->actorData[3];
    func_800BA994(handle, (s16)arg0->rotation[0], (s16)(arg0->rotation[1] - 35.0f), (s16)(f * 1.5f), (s16)arg0->rotation[0], (s16)(arg0->rotation[1] + 35.0f), (s16)(f * 2.0f));
    func_800BA22C(handle, arg1);
}
#endif

typedef struct {
    f32 unk0;
    f32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} PufferNode;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/pufferfish/func_80800AB0_chpufferfish.s")
#else
// NONMATCHING: .rodata vs R_ labels for float literals, operand order of one mul.s
void func_80800AB0_chpufferfish(Actor* arg0, s32 arg1, f32 arg2, f32 arg3)
{
    f32 vec[3];
    s32 flag;
    PufferNode* node;

    node = func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (node->unk4 + (f32)node->unkE <= arg0->position[1])
    {
        flag = 1;
        func_80102950(arg0, 355.0f);
    }
    else if (arg0->position[1] <= node->unk4 - (f32)node->unkE)
    {
        flag = 1;
        func_80102950(arg0, 5.0f);
    }
    else
    {
        flag = 0;
    }
    if (arg1 & 6)
    {
        func_8010CE28(arg0, vec);
        if (arg1 & 2)
        {
            func_80102924(arg0, vec[1]);
        }
        else
        {
            func_80102924(arg0, ml_normalizeAngle_f(vec[1] - 180.0f));
        }
        vec[0] = ml_normalizeAngle_f(-vec[0]);
        if (vec[0] > 25.0f && vec[0] < 180.0f)
        {
            vec[0] = 25.0f;
        }
        else if (vec[0] < 335.0f && vec[0] > 180.0f)
        {
            vec[0] = 335.0f;
        }
        func_80102950(arg0, vec[0]);
    }
    if (timer_reachedZero_dupe((f32 *)&arg0->actorData[2]))
    {
        *(f32 *)&arg0->actorData[2] = *(f32 *)&arg0->actorData[4] = rand_fBounded(2.0f, 4.0f);
        *(f32 *)&arg0->actorData[0] = rand_fBounded(arg2, arg3);
        if (flag == 0)
        {
            func_80102950(arg0, rand_fBounded(-8.333333f, 8.333333f));
        }
        if (arg1 & 5)
        {
            func_80102924(arg0, rand_fBounded(-35.0f, 35.0f) + arg0->rotation[1]);
        }
    }
    if (_subaddieDll_entrypoint_11(arg0, (s32)arg0->unk54, (s32)(arg0->scale * 3.0f * *(f32 *)&arg0->actorData[3])) == 0)
    {
        func_80102924(arg0, func_80102D78(arg0, (f32 *)node));
        *(f32 *)&arg0->actorData[2] = *(f32 *)&arg0->actorData[4] = rand_fBounded(2.0f, 4.0f);
    }
    *(f32 *)&arg0->actorData[1] = ml_normalizeAngle_f(ml_map_f(func_800F1DCC(arg0->rotation[1], arg0->unk54), -180.0f, 180.0f, -15.0f, 15.0f));
    func_80102BAC(arg0, 0.05f, 0.05f, 4.0f);
    func_80102C58(arg0, 0.05f, 0.01f, 0.5f);
    *(f32 *)&arg0->actorData[13] = func_800F1FF0(*(f32 *)&arg0->actorData[13], *(f32 *)&arg0->actorData[1], 0.01f, 0.005f, 0.1f);
}
#endif

void func_80800E20_chpufferfish(Actor* arg0)
{
    f32 t;
    f32 v;

    t = ml_map_f(*(f32 *)&arg0->actorData[2], *(f32 *)&arg0->actorData[4], 0.0f, 0.0f, 1.0f);
    if (t < 0.2f)
    {
        v = ml_map_f(t, 0.0f, 0.2f, 0.0f, *(f32 *)&arg0->actorData[0]);
    }
    else if (t < 0.5f)
    {
        v = ml_map_f(t, 0.2f, 0.5f, *(f32 *)&arg0->actorData[0], *(f32 *)&arg0->actorData[0] * 0.75f);
    }
    else
    {
        v = ml_map_f(t, 0.5f, 1.0f, *(f32 *)&arg0->actorData[0] * 0.75f, 0.0f);
    }
    *(f32 *)&arg0->actorData[3] = func_800F15F8(*(f32 *)&arg0->actorData[3], v, 4.0f);
}

f32 _subaddiejoy_entrypoint_3(Actor*);
f32 func_800F1828(f32*, f32*);
void func_8010D254(f32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/pufferfish/func_80800F30_chpufferfish.s")
#else
// NONMATCHING: float register numbers (f2/f12 vs f14/f0), .rodata vs R_ label
void func_80800F30_chpufferfish(Actor* arg0) {
    f32 sp3C[3];
    f32 sp38;
    f32 f;

    sp38 = _subaddiejoy_entrypoint_3(arg0) * 300.0f;
    func_8010D254(sp3C);
    *(f32*)&arg0->actorData[14] = func_800F1828(arg0->position, sp3C);
    if (*(f32*)&arg0->actorData[14] > 30.0f && *(f32*)&arg0->actorData[14] <= 180.0f) {
        *(f32*)&arg0->actorData[14] = 30.0f;
    } else if (*(f32*)&arg0->actorData[14] > 180.0f && *(f32*)&arg0->actorData[14] <= 330.0f) {
        *(f32*)&arg0->actorData[14] = 330.0f;
    }
    if (*(f32*)&arg0->actorData[3] <= sp38) {
        *(f32*)&arg0->actorData[3] = sp38;
    } else {
        f = *(f32*)&arg0->actorData[3];
        *(f32*)&arg0->actorData[3] = f - f * 0.02f;
        if (*(f32*)&arg0->actorData[3] < 30.0f) {
            *(f32*)&arg0->actorData[3] = 0.0f;
        }
    }
    *(f32*)&arg0->actorData[0] = *(f32*)&arg0->actorData[3];
    *(f32*)&arg0->actorData[1] = ml_normalizeAngle_f(ml_map_f(func_800F1DCC(arg0->rotation[1], arg0->unk54), -180.0f, 180.0f, -15.0f, 15.0f));
    func_80102BAC(arg0, 0.5f, 0.5f, 5.0f);
    func_80102C58(arg0, 0.5f, 0.5f, 5.0f);
    *(f32*)&arg0->actorData[13] = func_800F1FF0(*(f32*)&arg0->actorData[13], *(f32*)&arg0->actorData[1], 0.01f, 0.005f, 0.1f);
    func_8010BA80(arg0, 0x200006, 0x20);
}
#endif

extern ActorData D_808012A8_chpufferfish;
ActorData* chpufferfish_entrypoint_0()
{
    return &D_808012A8_chpufferfish;
}