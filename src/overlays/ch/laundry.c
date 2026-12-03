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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/laundry/func_80800218_chlaundry.s")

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
