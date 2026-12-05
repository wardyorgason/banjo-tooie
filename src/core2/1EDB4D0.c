#include "core2/1EDB4D0.h"
#include "core2/1E875C0.h"
#include "core2/1EBA250.h"
#include "core2/1EAD6C0.h"

Unk80132ED0* func_80102394(Actor* arg0);

typedef struct {
    f32 unk0;
    u16 unk4;
    u16 unk6;
} Struct_8010203C;

AnimCtrl *func_801042B8(Actor *);
void func_80104328(Actor *);

s32 func_80101BE0(Actor *arg0, u32 arg1)
{
    Struct_8010203C *p;
    AnimCtrl *a;

    p = (Struct_8010203C *)func_80102394(arg0);
    arg0->unk70_10 = arg1;
    if (p == NULL)
    {
        return 0;
    }
    if (p[arg1].unk4 != 0)
    {
        a = func_80104248(arg0);
        if (a == NULL)
        {
            a = func_801042B8(arg0);
            anctrl_reset(a);
        }
        if (anctrl_getPlaybackType(a) == 3)
        {
            anctrl_setPlaybackType(a, 2);
        }
        anctrl_setIndex(a, p[arg1].unk4);
        anctrl_setDuration(a, p[arg1].unk0);
        func_8008B188(a, 1);
        return 1;
    }
    func_80104328(arg0);
    return 1;
}

void func_80101CDC(Actor *arg0, f32 arg1)
{
    AnimCtrl *a = func_80104248(arg0);
    if (a != NULL)
    {
        anctrl_setDuration(a, arg1);
    }
}

f32 func_8008B2AC(AnimCtrl *);

f32 func_80101D0C(Actor *arg0)
{
    AnimCtrl *a = func_80104248(arg0);
    if (a != NULL)
    {
        return func_8008B2AC(a);
    }
    return 0.0f;
}

void func_80101D4C(Actor *arg0)
{
    AnimCtrl *a = func_80104248(arg0);
    if (a != NULL)
    {
        anctrl_setPlaybackType(a, 1);
    }
}

void func_80101D7C(Actor *arg0)
{
    AnimCtrl *a = func_80104248(arg0);
    if (a != NULL)
    {
        anctrl_setPlaybackType(a, 2);
    }
}

void func_80101DAC(Actor *arg0, s32 arg1)
{
    AnimCtrl *a = func_80104248(arg0);
    if (a != NULL)
    {
        func_8008B4A8(a, arg1);
    }
}

s32 func_80101DDC(Actor *arg0)
{
    AnimCtrl *a = func_80104248(arg0);
    if (a == NULL)
    {
        return 0;
    }
    return anctrl_isStopped(a);
}

s32 func_80101E14(Actor *arg0, f32 arg1)
{
    AnimCtrl *a = func_80104248(arg0);
    if (a == NULL)
    {
        return 0;
    }
    return anctrl_isAt(a, arg1);
}

s32 func_80101E4C(Actor *arg0, f32 *arg1)
{
    s32 i;

    for (i = 0; arg1[i] != -1.0f; i++)
    {
        if (func_80101E14(arg0, arg1[i]))
        {
            return i + 1;
        }
    }
    return 0;
}

void func_8008B2DC(AnimCtrl *, f32);

void func_80101EE4(Actor *arg0, f32 arg1)
{
    AnimCtrl *a = func_80104248(arg0);
    if (a != NULL)
    {
        func_8008B10C(a, arg1);
        func_8008B2DC(a, arg1);
    }
}

f32 func_80101F24(Actor *arg0)
{
    AnimCtrl *a = func_80104248(arg0);
    if (a != NULL)
    {
        return anctrl_getAnimTimer(a);
    }
    return 0.0f;
}

s32 func_80101F64(arg0, arg1)
    Actor *arg0;
    s32 arg1;
{
    Struct_8010203C *p = (Struct_8010203C *)func_80102394(arg0);
    AnimCtrl *a = func_80104248(arg0);

    if (a == NULL)
    {
        return 1;
    }
    if (p != NULL)
    {
        return anctrl_getIndex(a) != p[arg1].unk4;
    }
    return 1;
}

void func_80101FDC(Actor* arg0, u32 arg1)
{
    s32 sp1C;
    AnimCtrl* temp_v0;

    sp1C = func_80101F64();
    if (func_80101BE0(arg0, arg1) != 0)
    {
        temp_v0 = func_80104248(arg0);
        if ((temp_v0 != NULL) && (sp1C != 0))
        {
            anctrl_start(temp_v0);
        }
    }
}

f32 func_8010203C(Actor *arg0, s32 arg1)
{
    Struct_8010203C *p = (Struct_8010203C *)func_80102394(arg0);
    if (p == NULL)
    {
        return 0.0f;
    }
    return p[arg1].unk0;
}

void func_80102078(Actor *arg0, f32 arg1)
{
    AnimCtrl *a = func_80104248(arg0);
    if (a != NULL)
    {
        func_8008B1C8(a, arg1);
    }
}

void func_801020A8(Actor *arg0)
{
    AnimCtrl *a = func_80104248(arg0);
    if (a != NULL)
    {
        func_8008B1C8(a, 0.2f);
    }
}

void func_801020DC(Actor *arg0, s32 arg1)
{
    AnimCtrl *a = func_80104248(arg0);
    if (a != NULL)
    {
        anctrl_setSmoothTransition(a, (arg1 == 1) ? 1 : 0);
    }
}

s32 func_8001210C(s32);

s32 func_80102128(Actor *arg0, s32 arg1, s32 arg2, f32 arg3, s32 arg4)
{
    if (func_8001210C(arg1) == arg2)
    {
        if (rand_percentChance(arg3))
        {
            if (arg4 != -1)
            {
                func_80102424(arg0, arg4);
            }
            return 1;
        }
    }
    return 0;
}

void func_80102190(Actor *arg0, s32 arg1)
{
    if (arg1)
    {
        arg0->unk74_27 = 0;
    }
    else
    {
        arg0->unk74_27 = 1;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDB4D0/func_801021BC.s")
#else
// NONMATCHING: result lives in $a0 (move v0,$a0 at the end) where the original keeps it in $t6/$v0 with the move in the branch delay slot; same loads, offsets, calls
s32 func_801021BC(Actor *arg0, s32 arg1)
{
    Struct_8010203C *p = (Struct_8010203C *)func_80102394(arg0);
    s32 ret;

    ret = p != NULL;
    if (ret)
    {
        ret = p[arg1].unk4 != 0;
    }
    return ret;
}
#endif

s32 func_801039E4(Unk80132ED0 *);
s32 *func_800DF330(void);
s32 func_80103CDC(Actor *, s32);
s32 func_800B26F0(s32);
void *func_800B27E0(void *);
void func_800AE160(s32 *, void *, s32);
void _dbanim_entrypoint_0(s32, s32, s32);
s32 func_80103D00(Actor *, s32);
void func_800DF41C(s32);
void func_800DF72C(s32);

void func_80102204(Actor *arg0)
{
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 *sp20;
    s32 sp1C;
    AnimCtrl *sp18;

    sp18 = func_80104248(arg0);
    if (sp18 != NULL)
    {
        sp2C = func_801039E4(arg0->unk0);
        func_8008B304(sp18);
        sp24 = func_8008B4D4(sp18);
        sp20 = func_800DF330();
        sp1C = func_80103CDC(arg0, sp2C);
        sp28 = func_800B26F0(sp2C);
        func_800AE160(sp20, func_800B27E0((void *)sp2C), sp24);
        _dbanim_entrypoint_0(sp28, sp1C, *sp20);
        if (arg0->unk70_24)
        {
            _dbanim_entrypoint_0(sp28, func_80103D00(arg0, sp2C), *sp20);
        }
        func_800DF41C(0);
        func_800DF72C(0);
    }
}

s32 func_801022E4(Actor *arg0)
{
    AnimCtrl *a = func_80104248(arg0);
    if (a != NULL)
    {
        return anctrl_getIndex(a);
    }
    return 0;
}

s32 func_80102320(Actor *arg0, f32 arg1, f32 arg2)
{
    AnimCtrl *a = func_80104248(arg0);
    f32 t;

    if (a != NULL)
    {
        t = anctrl_getAnimTimer(a);
        return ((arg1 <= t) && (t <= arg2)) ? 1 : 0;
    }
    return 0;
}

Unk80132ED0* func_80102394(Actor* arg0)
{
    if (arg0->unk79_3)
    {
        event_sendToActor(arg0, 0x99, 0);
        return func_80101080();
    }
    return actor_getActorData(arg0)->unk8;
}

s32 func_801023E4(Actor *arg0, s32 arg1)
{
    Struct_8010203C *p = (Struct_8010203C *)func_80102394(arg0);
    if (p == NULL)
    {
        return 0;
    }
    return p[arg1].unk6;
}

void func_80102424(Actor *arg0, s32 arg1)
{
    Struct_8010203C *p;
    AnimCtrl *a;
    s32 t;
    s32 flags;

    p = (Struct_8010203C *)func_80102394(arg0);
    a = func_80104248(arg0);
    if ((a != NULL) && (p != NULL))
    {
        t = p[arg1].unk6;
        anctrl_setSmoothTransition(a, (t & 0x200) ? 0 : 1);
    }
    func_80101FDC(arg0, arg1);
    a = func_80104248(arg0);
    if (a != NULL)
    {
        flags = p[arg1].unk6;
        if (flags & 1)
        {
            anctrl_setPlaybackType(a, 2);
            func_8008B4A8(a, (flags & 0x100) ? 0 : 1);
        }
        if (flags & 2)
        {
            anctrl_setPlaybackType(a, 1);
        }
        if (flags & 4)
        {
            anctrl_setPlaybackType(a, 3);
        }
        if (flags & 8)
        {
            func_8008B188(a, 1);
        }
        if (flags & 0x10)
        {
            func_8008B188(a, 0);
        }
        if (flags & 0x800)
        {
            func_8008B188(a, rand_percentChance(0.5f) ? 1 : 0);
        }
        if (flags & 0x40)
        {
            func_8008B10C(a, 0.0f);
        }
        if (flags & 0x80)
        {
            func_8008B10C(a, 0.999f);
        }
        if (flags & 0x400)
        {
            func_8008B10C(a, rand_f());
        }
        func_80102190(arg0, (flags & 0x20) ? 1 : 0);
    }
}

s32 func_8010262C(Unk80132ED0 *arg0, u32 arg1)
{
    s32 ret;
    s32 sp20;
    s16 sp1E;

    ret = 0;
    if ((arg0->unk10 != 0) && (arg1 != 0))
    {
        sp20 = func_800AE080(arg0->unk10);
        ret = func_800AE6BC(sp20);
        if (ret == 0)
        {
            sp1E = func_800E09B8(arg1);
            func_800AE6FC(sp20, sp1E);
            ret = (s32)func_800E0A28(sp1E);
        }
        func_800E0ACC((Unkfunc_800E0960_1 *)ret);
        func_800E0AF0((Unkfunc_800E0960_1 *)ret, 1.0f);
    }
    return ret;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDB4D0/func_801026CC.s")
#else
// NONMATCHING: commutative add.s operand order (f16+f10 vs original f10+f16); everything else identical
void func_801026CC(Actor *arg0, Vec3s32 arg1, f32 arg2)
{
    f32 *p;
    f32 t;

    p = (f32 *)&arg1;
    if (cheat_isActive(8))
    {
        arg2 *= 1.5f;
    }
    if (arg2 < 100.0f)
    {
        t = p[0];
    }
    else
    {
        t = (arg2 - 100.0f) * p[1] + p[0];
    }
    if (t < p[2])
    {
        t = p[2];
    }
    func_80101CDC(arg0, t);
}
#endif
