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
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/laundry/chlaundry_entrypoint_1.s")

extern s32 D_8080048C_chlaundry;
extern void func_8010D930(s32, s32, f32*, s32*);
extern void _fxsparkle_entrypoint_1(f32*, u32);

void func_808003A0_chlaundry(Actor* arg0)
{
    func_8010D930(0, -1, arg0->position, &D_8080048C_chlaundry);
    _fxsparkle_entrypoint_1(arg0->position, 0xD);
}
