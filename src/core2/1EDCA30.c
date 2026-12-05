#include "common.h"

s32 func_800D6C34(s32);
s32 func_800D70F8(s32, s32);
s32 func_800AE080(s16);
void func_80104504(Actor *);
void *asset_load(s32);
s32 func_800D6B0C(s32);
s32 func_800AE0E8(s16);
void func_800D62E4();
s32 func_800B2824(s32);
void func_80103328(Actor *);
s32 func_80103140(Actor *, u16, u16);
void func_80104328(Actor *);
s32 func_80100A74(s32, s32);
s32 func_800B2840(void *);
Actor *func_80106790(Unk80132ED0 *);
void func_800DF7F8(s32, f32, f32);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_apply_scale(f32 vec[3], f32 scale);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_vec3i_to_vec3f(f32 dst[3], s32 src[3]);
void func_800B2198(s32, s32 *, s32 *);
void _subaddiecustomhits_entrypoint_0(Actor *, void *);
void _subaddiecustomhits_entrypoint_1();
void func_80103508(Actor *);
void *func_80103964(Unk80132ED0 *);
void func_8010381C(Actor *);
void func_80103930(s32);
void func_80103938(Actor *);
s32 func_801039E4(Unk80132ED0 *);
s32 func_800D58FC(s32);
s32 func_801039A4();
ActorData *actor_getActorData(Actor *);
void _subaddiefade_entrypoint_9(Actor *, f32 *);
u8 func_80100D24(s32, s32, s32, s32, s32, f32 *);
void func_800B25D8(s32, s32, s32);
s32 func_800D6CEC(s32);
s32 func_80102FA0(ActorData *, s32);
void *func_800DBFF8(void);
void func_80105DFC(Actor *);
s32 func_800AE020(void);
s32 func_800D88F8(void);
void func_80102424(Actor *, s32);
void func_80104460(Actor *);
s32 func_80103C94(Actor *);
s32 func_80103D24(Actor *);

typedef struct {
    u8 pad0[0x7B];
    u8 unk7B_6 : 2;
    u8 unk7B_0 : 6;
    u8 pad7C[0x1A];
    u16 unk96_15 : 1;
    u16 unk96_0 : 15;
} Actor1EDCA30_7B;
void func_80100E18(s32);
void func_800DBFD8(void *);
void func_80106138(Actor *);
void func_800ADFE0(s32);
void func_800D8954(s32);
s32 event_sendToActor(Actor *, s32, s32);
s32 func_800B2248(void *);
void func_800B237C(void *, f32 *, f32 *);
void ml_vec3f_to_vec3s(s16 dst[3], f32 src[3]);

typedef struct {
    u8 pad0[0x80];
    u16 unk80;
} Actor1EDCA30_80;

typedef struct {
    u8 pad0[0x18];
    u16 unk18_5 : 11;
    u16 unk18_0 : 5;
} Unk1EDCA30_18;

typedef struct {
    u8 pad0[0x12];
    u16 unk12;
    u16 unk14;
} Unk1EDCA30Model;
s32 func_80103D48(Actor *);
s32 func_80103D70(Actor *);

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8_2 : 30;
    u32 unk8_1 : 1;
    u32 unk8_0 : 1;
} Unk1EDCA30_8;

typedef struct {
    u8 pad0[0x60];
    s16 unk60;
} Actor1EDCA30_60;

typedef struct {
    u8 pad0[0x60];
    u32 unk60_16 : 16;
    u32 unk60_0 : 16;
    u32 unk64;
    u32 unk68_16 : 16;
    u32 unk68_0 : 16;
    u8 pad6C[0x1C];
    s16 unk88;
    s16 unk8A;
} Actor1EDCA30;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80103140.s")
#else
// NONMATCHING: registers, stack slots/frame and branch-likely only
s32 func_80103140(Actor *arg0, u16 arg1, u16 arg2)
{
    Unk80132ED0 *obj;
    s32 old;
    s32 init;
    s32 ret;

    obj = arg0->unk0;
    if (obj->unk14 == arg1 && obj->unk16 == arg2)
    {
        return (s32)obj->unk14;
    }
    old = obj->unk14;
    init = arg0->unk70_3;
    func_8010381C(arg0);
    func_80103938(arg0);
    arg0->unk74_31 = 0;
    arg0->unk0->unkC = 0;
    ((Actor1EDCA30 *)arg0)->unk68_16 = 0;
    ((Actor1EDCA30 *)arg0)->unk68_0 = 0;
    *(s16 *)((u8 *)arg0 + 0x62) = 0;
    *(u16 *)((u8 *)arg0->unk0 + 0x18) &= 0x1F;
    if (arg0->unk8C != 0)
    {
        func_80104328(arg0);
    }
    ret = func_800D58FC(arg1);
    arg0->unk0->unk14 = arg1;
    arg0->unk0->unk16 = arg2;
    if (ret == 0)
    {
        *(u8 *)((u8 *)arg0->unk0->unk0 + 0xB) |= 2;
    }
    else
    {
        *(u8 *)((u8 *)arg0->unk0->unk0 + 0xB) &= 0xFFFD;
    }
    if (ret == 0)
    {
        func_80103328(arg0);
    }
    func_80103930(arg0);
    if (init && !arg0->unk70_3 && ret == 0)
    {
        func_801039E4(arg0->unk0);
        func_800D62E4(arg0->unk0->unk14);
    }
    return old;
}
#endif

s32 func_801032B0(Actor *arg0, u16 arg1, u16 arg2)
{
    s32 ret;
    s32 sp18;

    sp18 = arg0->unk8C;
    arg0->unk8C = 0;
    ret = func_80103140(arg0, arg1, arg2);
    if (arg0->unk8C)
    {
        func_80104328(arg0);
    }
    arg0->unk8C = sp18;
    return ret;
}

void func_80103328(Actor *arg0)
{
    s32 sp44[3];
    s32 sp38[3];
    f32 sp2C[3];
    Unk1EDCA30Model *model;
    f32 sp24;
    s32 sp20;

    if (((Actor1EDCA30 *)arg0)->unk68_16 == 0)
    {
        sp20 = (s32)func_80103964(arg0->unk0);
        if (sp20)
        {
            func_800D62E4(arg0->unk0->unk14);
            model = (Unk1EDCA30Model *)func_800B2840(sp20);
            ((Actor1EDCA30 *)arg0)->unk68_16 = model->unk12;
            ((Actor1EDCA30 *)arg0)->unk68_0 = model->unk14;
            ((Actor1EDCA30 *)arg0)->unk60_0 = func_800B2248(model);
            func_800B2198((s32)model, sp44, sp38);
            ((Actor1EDCA30 *)arg0)->unk88 = sp44[1];
            ((Actor1EDCA30 *)arg0)->unk8A = sp38[1];
            func_800B237C(model, sp2C, &sp24);
            ml_vec3f_to_vec3s(&arg0->unk0->unk1E, sp2C);
            ((Unk1EDCA30_18 *)arg0->unk0)->unk18_5 = (u32)sp24;
        }
    }
}

s32 func_8010347C(Unk80132ED0 *arg0)
{
    Actor *actor;

    actor = func_80106790(arg0);
    func_80103328(actor);
    func_800DF7F8(arg0->unk14, ((Actor1EDCA30 *)actor)->unk68_16, ((Actor1EDCA30 *)actor)->unk68_0);
    return 0;
}

void func_80103508(Actor *arg0)
{
    ActorData *sp5C;
    Unk80132ED0 *sp58;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    f32 sp3C[3];

    if (arg0->unk70_3)
    {
        return;
    }
    sp58 = arg0->unk0;
    sp5C = actor_getActorData(arg0);
    sp50 = func_801039A4(sp58);
    if (!sp50)
    {
        sp50 = func_801039E4(sp58);
    }
    func_80103328(arg0);
    if (sp58->unk16)
    {
        sp54 = (s32)asset_load(sp58->unk16);
    }
    else
    {
        sp54 = 0;
    }
    sp4C = ((Actor1EDCA30_7B *)arg0)->unk7B_6 ? 1 : 0;
    sp48 = arg0->unk70_24 ? 2 : (arg0->unk70_21 ? 1 : 0);
    if ((sp4C || sp48) && !((Actor1EDCA30_60 *)arg0)->unk60)
    {
        if (((Actor1EDCA30_7B *)arg0)->unk96_15)
        {
            _subaddiefade_entrypoint_9(arg0, sp3C);
        }
        ((Actor1EDCA30_60 *)arg0)->unk60 = func_80100D24(sp50, sp58->unk14, sp48, sp4C, sp58->unk16, ((Actor1EDCA30_7B *)arg0)->unk96_15 ? sp3C : NULL);
    }
    if (sp54 && sp48 >= 2)
    {
        func_800B25D8(func_80103D24(arg0), func_800B2840(sp50), sp54);
    }
    if (sp54)
    {
        func_800B25D8(func_80103C94(arg0), func_800B2840(sp50), sp54);
        func_800D6CEC(sp58->unk16);
    }
    if (!sp58->unk4 && func_80102FA0(sp5C, 0x40))
    {
        sp58->unk4 = func_800DBFF8();
    }
    if (!arg0->unk90 && func_80102FA0(sp5C, 0x1000))
    {
        func_80105DFC(arg0);
    }
    if (!sp58->unk10 && func_80102FA0(sp5C, 0x20))
    {
        sp58->unk10 = func_800AE020();
    }
    if (!((Actor1EDCA30_80 *)arg0)->unk80 && func_80102FA0(sp5C, 0x4000))
    {
        ((Actor1EDCA30_80 *)arg0)->unk80 = func_800D88F8();
    }
    if (!arg0->unk8C && arg0->unk74_23)
    {
        func_80102424(arg0, arg0->unk70_10);
    }
    if (!arg0->unk8E && func_80102FA0(sp5C, 0x40000))
    {
        func_80104460(arg0);
    }
    arg0->unk70_3 = 1;
    event_sendToActor(arg0, 0x29, sp50);
}

void func_8010381C(Actor *arg0)
{
    Unk80132ED0 *sp24;

    sp24 = arg0->unk0;
    if (!arg0->unk70_3)
    {
        return;
    }
    if (((Actor1EDCA30_60 *)arg0)->unk60)
    {
        func_80100E18(((Actor1EDCA30_60 *)arg0)->unk60);
        ((Actor1EDCA30_60 *)arg0)->unk60 = 0;
    }
    if (sp24->unk4)
    {
        func_800DBFD8(sp24->unk4);
        sp24->unk4 = 0;
    }
    if (arg0->unk90)
    {
        func_80106138(arg0);
    }
    if (sp24->unk10)
    {
        func_800ADFE0(sp24->unk10);
        sp24->unk10 = 0;
    }
    if (((Actor1EDCA30_80 *)arg0)->unk80)
    {
        func_800D8954((s16)((Actor1EDCA30_80 *)arg0)->unk80);
        ((Actor1EDCA30_80 *)arg0)->unk80 = 0;
    }
    if (arg0->unk74_23 && arg0->unk8C)
    {
        func_80104328(arg0);
    }
    if (arg0->unk8E)
    {
        func_80104504(arg0);
    }
    arg0->unk70_3 = 0;
    event_sendToActor(arg0, 0x2A, 0);
}

void func_80103930(s32 arg0) 
{
}
void func_80103938(Actor *arg0)
{
    if (arg0->unk8E)
    {
        func_80104504(arg0);
    }
}

void *func_80103964(Unk80132ED0 *arg0)
{
    if (arg0->unk14 == 0 || arg0->unk14 == 0xFFFF)
    {
        return NULL;
    }
    return asset_load(arg0->unk14);
}

s32 func_801039A4(arg0)
    Unk80132ED0 *arg0;
{
    if (arg0->unk14 == 0 || arg0->unk14 == 0xFFFF)
    {
        return 0;
    }
    return func_800D6B0C(arg0->unk14);
}

s32 func_801039E4(Unk80132ED0 *arg0)
{
    s32 sp24;
    Actor *actor;

    sp24 = (s32)func_80103964(arg0);
    if (!sp24)
    {
        return 0;
    }
    actor = func_80106790(arg0);
    func_80103D48(actor);
    func_80103508(actor);
    if (!actor->unk74_31 && !arg0->unkC)
    {
        if (((Unk1EDCA30_8 *)arg0->unk0)->unk8_1)
        {
            if (func_800B2824(sp24))
            {
                _subaddiecustomhits_entrypoint_0(actor, _subaddiecustomhits_entrypoint_1);
            }
        }
        actor->unk74_31 = 1;
    }
    func_80103D70(actor);
    return sp24;
}

void func_80103AA0()
{
    func_801039A4();
}

void func_80103AC0(Actor *arg0)
{
    func_800D6C34(arg0->unk0->unk14);
}

void *func_80103AE4(Unk80132ED0 *arg0)
{
    if (arg0->unk14 == 0 || arg0->unk14 == 0xFFFF)
    {
        return NULL;
    }
    return asset_load(arg0->unk14);
}

s32 func_80103B24(Actor *arg0, s32 arg1, s32 arg2)
{
    if (!arg2)
    {
        return 0;
    }
    if (arg0->unk70_24 && ((Actor1EDCA30_60 *)arg0)->unk60)
    {
        return func_80100A74(((Actor1EDCA30_60 *)arg0)->unk60, arg0->unk70_23 ^ arg1);
    }
    if (arg0->unk70_21 && ((Actor1EDCA30_60 *)arg0)->unk60)
    {
        return func_80100A74(((Actor1EDCA30_60 *)arg0)->unk60, 0);
    }
    return func_800B2840(arg2);
}

s32 func_80103BBC(Actor *arg0)
{
    return func_80103B24(arg0, 0, func_801039A4(arg0->unk0));
}

s32 func_80103BF0(Actor *arg0, s32 arg1, s32 arg2)
{
    if (!arg2)
    {
        arg2 = (s32)func_80103964(arg0->unk0);
    }
    if (!arg2)
    {
        return 0;
    }
    if (arg0->unk70_24)
    {
        return func_80100A74(((Actor1EDCA30_60 *)arg0)->unk60, arg0->unk70_23 ^ arg1);
    }
    if (arg0->unk70_21)
    {
        return func_80100A74(((Actor1EDCA30_60 *)arg0)->unk60, 0);
    }
    return func_800B2840(arg2);
}

s32 func_80103C94(Actor *arg0)
{
    return func_80103BF0(arg0, 0, 0);
}

s32 func_80103CB8(Actor *arg0, s32 arg1)
{
    return func_80103BF0(arg0, 0, arg1);
}

s32 func_80103CDC(Actor *arg0, s32 arg1)
{
    return func_80103B24(arg0, 0, arg1);
}

void func_80103D00(s32 arg0,s32 arg1)
{
    func_80103B24(arg0,0x1,arg1);
}

s32 func_80103D24(Actor *arg0)
{
    return func_80103BF0(arg0, 1, 0);
}

s32 func_80103D48(Actor *arg0)
{
    return func_800D70F8(arg0->unk0->unk14, 1);
}

s32 func_80103D70(Actor *arg0)
{
    return func_800D70F8(arg0->unk0->unk14, 0);
}

s32 func_80103D98(Unk80132ED0 *arg0)
{
    s32 tmp;

    if (!func_800AE0E8(arg0->unk10))
    {
        return 0;
    }
    tmp = func_801039A4(arg0);
    if (!tmp)
    {
        return 0;
    }
    func_800D62E4(arg0->unk14, tmp);
    return func_800B2824(tmp);
}

void func_80103DFC(Actor *arg0, f32 arg1[3])
{
    if (arg0->unk0->unk14 == 0xFFFF)
    {
        ml_vec3f_copy(arg1, arg0->position);
    }
    else
    {
        func_80103328(arg0);
        ml_vec3f_copy(arg1, arg0->position);
        arg1[1] += arg0->scale * (((Actor1EDCA30 *)arg0)->unk88 + (((Actor1EDCA30 *)arg0)->unk8A - ((Actor1EDCA30 *)arg0)->unk88) * 0.5f);
    }
}

f32 func_80103EAC(Actor *arg0)
{
    func_80103328(arg0);
    return arg0->scale * ((Actor1EDCA30 *)arg0)->unk60_0;
}

f32 func_80103EF4(Actor *arg0)
{
    func_80103328(arg0);
    return (((Actor1EDCA30 *)arg0)->unk8A - ((Actor1EDCA30 *)arg0)->unk88) * arg0->scale;
}

f32 func_80103F38(Actor *arg0, f32 *arg1)
{
    func_80103328(arg0);
    if (arg1)
    {
        ml_vec3s_to_vec3f(arg1, &arg0->unk0->unk1E);
        ml_vec3f_apply_scale(arg1, arg0->scale);
        ml_vec3f_add(arg1, arg0->position);
    }
    return ((Actor1EDCA30 *)arg0)->unk68_16 * arg0->scale;
}

f32 func_80103FB8(Actor *arg0)
{
    func_80103328(arg0);
    return ((Actor1EDCA30 *)arg0)->unk68_0 * arg0->scale;
}

s32 func_80104004(Actor *arg0, f32 arg1[3], f32 arg2[3])
{
    s32 sp2C[3];
    s32 sp20[3];
    s32 model;
    s32 tmp;

    tmp = func_801039E4(arg0->unk0);
    if (!tmp)
    {
        return 0;
    }
    func_800D62E4(arg0->unk0->unk14, tmp);
    model = func_800B2840(tmp);
    func_800B2198(model, sp2C, sp20);
    ml_vec3i_to_vec3f(arg1, sp2C);
    ml_vec3i_to_vec3f(arg2, sp20);
    ml_vec3f_apply_scale(arg1, arg0->scale);
    ml_vec3f_apply_scale(arg2, arg0->scale);
    return 1;
}

s32 func_801040A8(Actor *arg0)
{
    return func_800AE080(arg0->unk0->unk10);
}
