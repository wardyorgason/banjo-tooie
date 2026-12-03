#include "common.h"

extern ActorData D_80800400_chlaundry;
ActorData* chlaundry_entrypoint_0()
{
    return &D_80800400_chlaundry;
}
extern void* actor_getAdditionalMem(Actor*, u32);
extern s32 func_800A940C(s32);
extern f32 func_800C5190(s32);

f32 func_8080000C_chlaundry(Actor* arg0)
{
    f32 f;

    f = func_800C5190(func_800A940C(*(u8*)actor_getAdditionalMem(arg0, 0)));
    if (2.0f < f)
    {
        f = 2.0f;
    }
    return f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/laundry/func_80800058_chlaundry.s")

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 pad2[2];
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ f32 unk18;
} ChLaundryMem;

extern f32 time_getDelta(void);
extern void func_80800058_chlaundry(Actor*, f32);
extern void actor_mark_delete(Actor*);
void func_808003A0_chlaundry(Actor*);

void func_80800218_chlaundry(Actor* arg0)
{
    f32 prev;
    f32 delta;
    ChLaundryMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    prev = mem->unk4;
    delta = time_getDelta();

    func_80800058_chlaundry(arg0, delta);
    mem->unk4 = prev + delta;
    if (mem->unk1)
    {
        func_808003A0_chlaundry(arg0);
        actor_mark_delete(arg0);
    }
}

s32 func_80800288_chlaundry(s32 arg0, s32 arg1, s32 arg2) 
{
    return 0;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/laundry/chlaundry_entrypoint_1.s")
#else
// NONMATCHING: frame 8 bytes larger, stack slot offsets, store order
extern Actor* func_80108454(s32, s32*, s32);
extern void ml_vec3f_to_vec3i(s32*, f32*);
extern void ml_vec3f_copy(f32*, f32*);
extern s32 func_800FAB50(f32*, f32*, s32, s32, f32);
extern s32 func_800B5BE4(s32);
extern s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
extern s32 D_80800448_chlaundry;

Actor* chlaundry_entrypoint_1(f32* arg0, f32* arg1, f32* arg2, s32 arg3)
{
    f32 sp40[3];
    s32 sp34[3];
    ChLaundryMem* mem;
    Actor* actor;
    f32* pos;

    func_800FAB50(arg0, arg1, sp40, 0x24200A1, 15.0f);
    ml_vec3f_to_vec3i(sp34, arg1);
    actor = func_80108454(0x162, sp34, 0);
    mem = actor_getAdditionalMem(actor, 0);
    pos = actor->position;
    ml_vec3f_copy(mem->unkC, pos);
    mem->unk1 = 0;
    mem->unk0 = arg3;
    mem->unk4 = 0.0f;
    actor->scale = 0.5f;
    *(f32*)((u8*)actor + 0x34) = -800.0f;
    mem->unk8 = -22000.0f;
    ml_vec3f_copy((f32*)((u8*)actor + 0x28), arg2);
    mem->unk18 = 0.0f;
    func_800BABB8(func_800B5BE4(0x19), pos, 0, 1.0f, &D_80800448_chlaundry);
    return actor;
}
#endif

extern s32 D_8080048C_chlaundry;
extern void func_8010D930(s32, s32, f32*, s32*);
extern void _fxsparkle_entrypoint_1(f32*, u32);

void func_808003A0_chlaundry(Actor* arg0)
{
    func_8010D930(0, -1, arg0->position, &D_8080048C_chlaundry);
    _fxsparkle_entrypoint_1(arg0->position, 0xD);
}
