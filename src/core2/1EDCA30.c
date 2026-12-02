#include "common.h"

s32 func_800D6C34(s32);
s32 func_800D70F8(s32, s32);
s32 func_800AE080(s16);
void func_80104504(Actor *);

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80103140.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_801032B0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80103328.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_8010347C.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80103964.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_801039A4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_801039E4.s")

void func_80103AA0()
{
    func_801039A4();
}

void func_80103AC0(Actor *arg0)
{
    func_800D6C34(arg0->unk0->unk14);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80103AE4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80103B24.s")

s32 func_80103BBC(Actor *arg0)
{
    return func_80103B24(arg0, 0, func_801039A4(arg0->unk0));
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80103BF0.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80103D98.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80103DFC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80103EAC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80103EF4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80103F38.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80103FB8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDCA30/func_80104004.s")

s32 func_801040A8(Actor *arg0)
{
    return func_800AE080(arg0->unk0->unk10);
}
