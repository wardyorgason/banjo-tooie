#include "ch/egg/splode.h"


typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    f32 unk8;
    f32 unkC;
    s32 unk10;
} EggSplodeData;

f32 func_80800548_cheggsplode(s32);
void func_80800778_cheggsplode(Actor*, s32);
s32 func_808007D4_cheggsplode(s32, s32);
void func_808006F0_cheggsplode(Actor*);
void func_8080035C_cheggsplode(Actor*);
void func_8080041C_cheggsplode(Actor*);
extern u32 D_808009DC_cheggsplode[3];
extern s32 D_80800820_cheggsplode[];
extern s32 D_80800868_cheggsplode[];
extern s32 D_808008E0_cheggsplode[];
extern s32 D_808008B0_cheggsplode[];
extern s32 D_80800980_cheggsplode[];
extern s32 D_808009E8_cheggsplode[];
extern s32 func_8010CC10(f32*, f32);
extern void func_8010CCE0(void);
extern s32 func_8010CCEC(void);
extern void func_800F7A7C(s32, s32, s32, s32, f32*);
extern s32 character_getControllerIndex(s32);
extern void func_8010D930(s32, s32, f32*, s32*);
extern s32 _gcegg_entrypoint_7(s32);
extern void func_80109C4C(f32*, f32, s32, void*, s32, Unk80132ED0*, s32);
extern void func_800C8E54(s32, f32, f32);
extern void func_800CB840(s32, s32);
extern void func_800CB870();
extern f32 time_getDelta(void);
extern s32 _chlightfader_entrypoint_1(s32, f32, s32);
extern s32 func_800B53A4(s32);
extern void func_800BA670(unkStruct800BA198*, s32);
extern void func_800BA22C(s32, s32);
extern u32 character_getActiveIndex(void);

extern ActorData D_80800994_cheggsplode;
ActorData* cheggsplode_entrypoint_0()
{
    return &D_80800994_cheggsplode;
}
void func_8080000C_cheggsplode(Actor* arg0, s32 arg1)
{
    f32 x;
    f32 old;
    f32 unk44;
    EggSplodeData* data;
    s32 idx;
    s32 tmp;
    s32 egg;

    data = (EggSplodeData*)actor_getAdditionalMem(arg0, 0);
    old = data->unk8;
    data->unk8 += time_getDelta();
    unk44 = data->unk8 * 2.2222223f;
    if (0.12f < data->unk8)
    {
        if (old < 0.12f)
        {
            func_800BABB8(0, arg0->position, NULL, 1.0f, D_80800820_cheggsplode);
            func_800BABB8(0, arg0->position, NULL, 1.0f, D_80800868_cheggsplode);
            if (func_800D3948() == 0)
            {
                func_800BABB8(0, arg0->position, NULL, 1.0f, D_808008E0_cheggsplode);
            }
        }
    }
    if (1.0f < unk44)
    {
        unk44 = 1.0f;
        arg0->unk70_10 = 5;
    }
    x = (data->unkC - 50.0f) * unk44 + 50.0f;
    if (data->unk6 == 0)
    {
        if (character_existsAtIndex(data->unk0) != 0)
        {
            if (func_8010CC10(arg0->position, x) != 0)
            {
                tmp = data->unk0;
                egg = _gcegg_entrypoint_7(data->unk4);
                func_8010CCE0();
                idx = func_8010CCEC();
                while (idx != -1)
                {
                    if (func_808007D4_cheggsplode(*(s32 *)&arg0, idx) != 0)
                    {
                        func_800F7A7C(idx, tmp, egg, 5, arg0->position);
                        func_80800778_cheggsplode(arg0, idx);
                    }
                    idx = func_8010CCEC();
                }
            }
        }
    }
    if (data->unk6 == 0)
    {
        func_800CB840(7, *(s32 *)&arg0);
        func_80109C4C(arg0->position, x, 2, NULL, 0, (Unk80132ED0*)arg0->unk0, arg1);
        func_800CB870();
    }
    if (data->unk10 != 0)
    {
        func_800C8E54(data->unk10, 1.5f * x, 3.5f * x);
    }
}

s32 func_808002A8_cheggsplode(Actor* arg0, s32 arg1, s32 arg2)
{
    EggSplodeData* sp1C;
    s32 temp_v0;

    sp1C = (EggSplodeData*)actor_getAdditionalMem(arg0, 0);
    switch (arg1)
    {
    case 0x9F:
    {
        if (func_800D3948() == 0)
        {
            sp1C->unk6 = 1;
        }
        return 1;
    }
    case EVENT_95_ACTOR_SPAWNED:
    {
        if (func_800BF8E4() > 0)
        {
            temp_v0 = func_800C8A98();
            sp1C->unk10 = temp_v0;
            func_800C8E84(temp_v0, &D_808009DC_cheggsplode);
            func_800C8CB8(sp1C->unk10, arg0->position);
        }
        return 1;
    }
    }
    return 0;

}

void func_8080035C_cheggsplode(Actor* arg0)
{
    EggSplodeData* data;
    s32 state;

    data = (EggSplodeData*)actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10)
    {
    case 2:
    case 3:
    {
        func_8080000C_cheggsplode(arg0, 0x26F);
        break;
    }
    case 4:
    {
        func_8080000C_cheggsplode(arg0, 0x270);
        break;
    }
    case 5:
    {
        if (data->unk10 != 0)
        {
            data->unk10 = _chlightfader_entrypoint_1(data->unk10, 1.0f, 2);
        }
        actor_mark_delete(arg0);
        break;
    }
    }
}

void func_8080041C_cheggsplode(Actor* arg0)
{
    EggSplodeData* data;
    s32 idx;

    data = (EggSplodeData*)actor_getAdditionalMem(arg0, 0);
    idx = data->unk0;
    if (character_existsAtIndex(idx) == 0)
    {
        idx = character_getActiveIndex();
    }
    data->unk8 = 0.0f;
    func_800E1610(0, 20.0f, 0.6f, arg0->position);
    func_800187B4(character_getControllerIndex(idx), 0.85f, 0.45f, 0.6f);
    arg0->position[1] += 60.0f;
    func_800BABB8(0, arg0->position, NULL, 1.0f, D_808008B0_cheggsplode);
    if (data->unk4 != 5)
    {
        func_808006F0_cheggsplode(arg0);
    }
    func_8010D930(6, -1, arg0->position, D_80800980_cheggsplode);
    data->unk10 = 0;
    if (character_existsAtIndex(idx) != 0)
    {
        func_80800778_cheggsplode(arg0, idx);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/splode/func_80800548_cheggsplode.s")
#else
// NONMATCHING: 250.0f/190.0f materialised into $f0 instead of $f2 + mov.s
f32 func_80800548_cheggsplode(s32 arg0)
{
    f32 ret;

    if (character_existsAtIndex(arg0) != 0)
    {
        if (func_800F693C(arg0) != 0)
        {
            ret = 250.0f;
        }
        else
        {
            ret = 190.0f;
        }
    }
    else
    {
        ret = 190.0f;
    }
    return ret;
}
#endif

void cheggsplode_entrypoint_1(s32 arg0, s32 arg1, s32 arg2)
{
    Actor* temp_v0;
    EggSplodeData* temp_v0_2;

    temp_v0 = func_801084B0(0x2B2, arg0);
    temp_v0_2 = (EggSplodeData*)actor_getAdditionalMem(temp_v0, 0);
    temp_v0_2->unk6 = 0;
    temp_v0_2->unk4 = arg2;
    temp_v0_2->unk0 = arg1;
    if (arg2 != 4)
    {
        if (arg2 == 6)
        {
            temp_v0->unk70_10 = 3;
            temp_v0_2->unkC = 350.0f;
        }
    }
    else
    {
        temp_v0->unk70_10 = 2;
        temp_v0_2->unkC = func_80800548_cheggsplode(arg1);
    }
}

void cheggsplode_entrypoint_2(f32* arg0, f32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    Actor* sp1C;
    EggSplodeData* temp_v0_2;

    sp1C = func_80108474(0x2B2, arg0, arg1);
    temp_v0_2 = (EggSplodeData*)actor_getAdditionalMem(sp1C, 0);
    temp_v0_2->unk0 = arg2;
    temp_v0_2->unk4 = arg3;
    temp_v0_2->unk6 = (arg4 == 0);
    if (arg3 == 5)
    {
        sp1C->unk70_10 = 4;
        temp_v0_2->unkC = func_80800548_cheggsplode(arg2);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/splode/func_808006F0_cheggsplode.s")
#else
// NONMATCHING: register choice, order and one stack slot differ; same operations
void func_808006F0_cheggsplode(Actor* arg0)
{
    s32 id;
    s32 type;

    id = func_800B53A4(6);
    type = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;
    func_800BA670((unkStruct800BA198*)id, (type == 3) ? 0x875 : 0x9B1);
    func_800BABB8(id, (f32*)((u8*)arg0 + 4), (f32*)((u8*)arg0 + 4), 0.25f, D_808009E8_cheggsplode);
    func_800BA22C(id, 6);
}
#endif

void func_80800778_cheggsplode(Actor* arg0, s32 arg1)
{
    if (func_800D3948() != 0)
    {
        return;
    }
    if (character_existsAtIndex(arg1) == 0)
    {
        return;
    }
    if (func_800F6CC8(arg1) != 0)
    {
        ((EggSplodeData*)actor_getAdditionalMem(arg0, 0))->unk6 = 1;
    }
}

s32 func_808007D4_cheggsplode(s32 arg0, s32 arg1)
{
    if (func_800F6478(arg1) == 0)
    {
        return 0;
    }
    return 1;
}
