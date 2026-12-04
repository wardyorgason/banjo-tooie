#include "common.h"

extern ActorData D_80800E28_chnutsnbolts;
ActorData* chnutsnbolts_entrypoint_0()
{
    return &D_80800E28_chnutsnbolts;
}
extern ActorData D_80800E70_chnutsnbolts;
ActorData* chnutsnbolts_entrypoint_1()
{
    return &D_80800E70_chnutsnbolts;
}
extern ActorData D_80800EB8_chnutsnbolts;
ActorData* chnutsnbolts_entrypoint_2()
{
    return &D_80800EB8_chnutsnbolts;
}
extern void _subaddierouteDll_entrypoint_3(Actor*, void*, f32*);
void func_8080092C_chnutsnbolts(Actor*, s32);

void func_80800024_chnutsnbolts(Actor* arg0)
{
    void* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddierouteDll_entrypoint_3(arg0, (u8*)mem + 8, arg0->position);
    func_8080092C_chnutsnbolts(arg0, 2);
    *(f32*)((u8*)mem + 0x1C) = 0.0f;
    *(f32*)&arg0->actorData[3] = 0.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nutsnbolts/func_80800080_chnutsnbolts.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nutsnbolts/func_808005D0_chnutsnbolts.s")

extern void _subaddiefx_entrypoint_1(Actor*, void*);

void func_808008FC_chnutsnbolts(Actor* arg0)
{
    _subaddiefx_entrypoint_1(arg0, actor_getAdditionalMem(arg0, 0));
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nutsnbolts/func_8080092C_chnutsnbolts.s")

extern s32 _subaddierouteDll_entrypoint_4(Actor*);
extern s32 rand_percentChance(f32);
extern s32 func_8010C9B0(f32*, u32);
extern s32 func_8010C500(Actor*);

s32 func_80800A88_chnutsnbolts(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk64_29) {
        func_8080092C_chnutsnbolts(arg0, arg2);
        return 1;
    }
    if (0.0f < arg0->unk58) {
        return 0;
    }
    if (mem[0x16] != 0) {
        func_8080092C_chnutsnbolts(arg0, arg2);
        return 1;
    }
    if (arg1 != 0 || (_subaddierouteDll_entrypoint_4(arg0) != 0 && rand_percentChance(0.2f) != 0)) {
        if (func_8010C9B0(arg0->position, 0x5DC) != 0 && func_8010C500(arg0) != 0) {
            func_8080092C_chnutsnbolts(arg0, arg2);
            return 1;
        }
    }
    return 0;
}

extern u32 D_80800CC0_chnutsnbolts[];
extern u32 D_80800F2C_chnutsnbolts[];
extern u32 D_80800F3C_chnutsnbolts[];
extern u32 D_80800F48_chnutsnbolts[];
extern u32 D_80800F58_chnutsnbolts[];

extern void _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
extern void _subaddieaudioquick_entrypoint_4(Actor*, f32*, u32*, u32*);

void func_80800B80_chnutsnbolts(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800CC0_chnutsnbolts, D_80800F3C_chnutsnbolts);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800F2C_chnutsnbolts, 0.2f);
}

void func_80800BD4_chnutsnbolts(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800CC0_chnutsnbolts, 0.65f);
}

void func_80800C04_chnutsnbolts(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800F48_chnutsnbolts, 0.7f);
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800CC0_chnutsnbolts, D_80800F58_chnutsnbolts);
}
