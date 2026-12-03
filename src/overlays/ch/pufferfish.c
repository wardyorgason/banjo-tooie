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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/pufferfish/func_80800040_chpufferfish.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/pufferfish/func_808003C8_chpufferfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/pufferfish/func_80800518_chpufferfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/pufferfish/func_8080086C_chpufferfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/pufferfish/func_8080093C_chpufferfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/pufferfish/func_80800AB0_chpufferfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/pufferfish/func_80800E20_chpufferfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/pufferfish/func_80800F30_chpufferfish.s")

extern ActorData D_808012A8_chpufferfish;
ActorData* chpufferfish_entrypoint_0()
{
    return &D_808012A8_chpufferfish;
}