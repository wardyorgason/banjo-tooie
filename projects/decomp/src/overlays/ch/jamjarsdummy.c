#include "common.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "su/baddiefade.h"

void func_80800000_chjamjarsdummy(Actor* arg0, s32 arg1);
void _chswappy_entrypoint_0(Actor*, s32);
f32 time_getDelta(void);
f32 ml_map_f(f32, f32, f32, f32, f32);
void actor_mark_delete(Actor*);

void func_80800000_chjamjarsdummy(Actor* arg0, s32 arg1)
{
    arg0->unk79_4 = arg1;

    switch (arg0->unk79_4)
    {
    case 0:
        arg0->unk58 = 2.0f;
        _subaddiefade_entrypoint_8(arg0, 0xFF);
        break;
    case 1:
        switch (arg0->unk6C_0)
        {
        case 0:
            arg0->unk58 = 5.0f;
            break;
        case 1:
            arg0->unk58 = 5.0f;
            break;
        case 2:
            arg0->unk58 = 5.0f;
            break;
        }
        break;
    case 2:
        arg0->unk58 = 2.0f;
        *(f32*)&arg0->actorData[4] = 0.0f;
        break;
    }
}

void func_808000E0_chjamjarsdummy(Actor* arg0)
{
    s32 amt1;
    s32 amt2;

    *(f32*)&arg0->actorData[4] += time_getDelta();

    if (arg0->unk6C_0 == 2)
    {
        _chswappy_entrypoint_0(arg0, 0);
    }

    switch (((u32)*(u8*)((u8*)arg0 + 0x79)) >> 4)
    {
    case 0:
        amt1 = (s32)ml_map_f(*(f32*)&arg0->actorData[4], 0.0f, arg0->unk58, 0.0f, 255.0f);
        _subaddiefade_entrypoint_8(arg0, amt1);
        if (amt1 >= 0xFF)
        {
            func_80800000_chjamjarsdummy(arg0, 1);
        }
        break;
    case 1:
        if (func_800DA9E4(FLAG3_9F1_UNK, 0) != 0)
        {
            actor_mark_delete(arg0);
        }

        if (arg0->unk58 < *(f32*)&arg0->actorData[4])
        {
            func_80800000_chjamjarsdummy(arg0, 2);
        }
        break;
    case 2:
        amt2 = (s32)ml_map_f(*(f32*)&arg0->actorData[4], 0.0f, arg0->unk58, 255.0f, 0.0f);
        _subaddiefade_entrypoint_8(arg0, amt2);
        if (amt2 <= 0)
        {
            actor_mark_delete(arg0);
        }
        break;
    }
}

void func_80800238_chjamjarsdummy(s32 arg0) 
{
}
typedef struct
{
    u16 unk0;
    s16 unk2;
} UNKD_8080032C_chjamjarsdummy;

extern UNKD_8080032C_chjamjarsdummy D_8080032C_chjamjarsdummy[];

void func_80800240_chjamjarsdummy(Actor* arg0)
{
    func_80103140(arg0, D_8080032C_chjamjarsdummy[arg0->unk6C_0].unk0, arg0->unk0->unk16);
    func_80102424(arg0, D_8080032C_chjamjarsdummy[arg0->unk6C_0].unk2);
    func_80800000_chjamjarsdummy(arg0, 0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jamjarsdummy/func_808002AC_chjamjarsdummy.s")
#else
// NONMATCHING: temporaries get t8/t9 where the original uses t9/t0
void func_808002AC_chjamjarsdummy(Actor* arg0, void* arg1)
{
    if (arg0->unk6C_0 == 2)
    {
        *(u8*)((u8*)arg0 + 0x7E) |= 0x10;
    }
    else
    {
        func_80101870(arg0, arg1);
    }
}
#endif

extern ActorData D_80800338_chjamjarsdummy;
ActorData* chjamjarsdummy_entrypoint_0()
{
    return &D_80800338_chjamjarsdummy;
}
