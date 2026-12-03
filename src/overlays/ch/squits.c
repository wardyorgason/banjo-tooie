#include "common.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
    f32 unk2C;
} ChsquitsActor;

extern ActorData D_808006D8_chsquits;
ActorData* chsquits_entrypoint_0()
{
    return &D_808006D8_chsquits;
}

void func_8080000C_chsquits(Actor* arg0)
{
    ChsquitsActor* a = (ChsquitsActor*)arg0;

    arg0->unk6C_0 = 1;
    a->unk2C = rand_fBounded(5.0f, 8.0f);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/squits/func_80800054_chsquits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/squits/func_80800108_chsquits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/squits/func_808001A4_chsquits.s")

void func_808003C4_chsquits(Actor*);
void func_80800564_chsquits(Actor*);

void func_80800358_chsquits(Actor* arg0)
{
    ChsquitsActor* a = (ChsquitsActor*)arg0;

    switch (arg0->unk6C_0)
    {
        case 1:
            if (timer_reachedZero_dupe(&a->unk2C) != 0)
            {
                arg0->unk6C_0 = 0;
                func_80800564_chsquits(arg0);
            }
            break;
        case 0:
            func_808003C4_chsquits(arg0);
            break;
    }
}

extern s32 func_800C4B7C(s32);
extern s32 func_800C4B70(s32);
extern s32 func_800C4B64(f32);

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    f32 unk8;
} ChsquitsSub;

typedef struct {
    ChsquitsSub* unk0;
    s32 unk4;
    f32 unk8;
} ChsquitsEntry;

extern ChsquitsEntry D_80800694_chsquits[];
extern s32 D_80800720_chsquits;

s32 func_80800528_chsquits(f32, f32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/squits/func_808003C4_chsquits.s")
#else
// NONMATCHING: the -0.05f/0.05f constants load from .rodata instead of R_808005A4/R_808005A8_chsquits, and the timer result spill slot is 0x50 instead of 0x54
void func_808003C4_chsquits(Actor* arg0)
{
    ChsquitsActor* a = (ChsquitsActor*)arg0;
    ChsquitsEntry* e = &D_80800694_chsquits[a->unk28];
    f32 start = a->unk2C;
    s32 t;
    s32 i;

    t = timer_reachedValueInc(&a->unk2C, e->unk8);
    for (i = 0; i < e->unk4; i++)
    {
        ChsquitsSub* p = &e->unk0[i];

        if (func_80800528_chsquits(a->unk2C, start, *(s32*)&p->unk8) != 0)
        {
            func_800C4B7C(p->unk0);
            func_800C4B70(p->unk2);
            func_800C4B64(rand_fBounded(-0.05f, 0.05f) + p->unk4);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800720_chsquits);
        }
    }
    if (t != 0)
    {
        arg0->unk6C_0 = 1;
        a->unk2C = rand_fBounded(5.0f, 8.0f);
    }
}
#endif

s32 func_80800528_chsquits(f32 arg0, f32 arg1, s32 arg2)
{
    f32 v = *(f32*)&arg2;

    if (v < arg0)
    {
        if (arg1 <= v)
        {
            return 1;
        }
    }
    return 0;
}

void func_80800564_chsquits(Actor* arg0)
{
    ChsquitsActor* a = (ChsquitsActor*)arg0;

    a->unk28 = rand_iBounded(0, 4);
    a->unk2C = 0.0f;
}
