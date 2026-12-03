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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/squits/func_808003C4_chsquits.s")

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
