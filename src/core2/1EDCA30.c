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

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80103140.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80103328.s")

s32 func_8010347C(Unk80132ED0 *arg0)
{
    Actor *actor;

    actor = func_80106790(arg0);
    func_80103328(actor);
    func_800DF7F8(arg0->unk14, ((Actor1EDCA30 *)actor)->unk68_16, ((Actor1EDCA30 *)actor)->unk68_0);
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80103508.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_8010381C.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_801039E4.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80103DFC.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80104004.s")

s32 func_801040A8(Actor *arg0)
{
    return func_800AE080(arg0->unk0->unk10);
}
