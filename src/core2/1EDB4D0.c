#include "core2/1EDB4D0.h"

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDB4D0/func_80101BE0.s")

void func_80101CDC(Actor *arg0, f32 arg1)
{
    AnimCtrl *a = func_80104248(arg0);
    if (a != NULL)
    {
        anctrl_setDuration(a, arg1);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDB4D0/func_80101D0C.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDB4D0/func_80101E4C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDB4D0/func_80101EE4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDB4D0/func_80101F24.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDB4D0/func_80101F64.s")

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

Unk80132ED0* func_80102394(Actor* arg0);

typedef struct {
    f32 unk0;
    s32 unk4;
} Struct_8010203C;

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

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDB4D0/func_801020DC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDB4D0/func_80102128.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDB4D0/func_801021BC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDB4D0/func_80102204.s")

s32 func_801022E4(Actor *arg0)
{
    AnimCtrl *a = func_80104248(arg0);
    if (a != NULL)
    {
        return anctrl_getIndex(a);
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDB4D0/func_80102320.s")

Unk80132ED0* func_80102394(Actor* arg0)
{
    if (arg0->unk79_3)
    {
        event_sendToActor(arg0, 0x99, 0);
        return func_80101080();
    }
    return actor_getActorData(arg0)->unk8;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDB4D0/func_801023E4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDB4D0/func_80102424.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDB4D0/func_8010262C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDB4D0/func_801026CC.s")
