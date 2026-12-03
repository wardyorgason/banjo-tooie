#include "common.h"

extern ActorData D_808002A0_chfloater;
extern void* actor_getAdditionalMem(Actor*, u32);
extern void _mlwave_entrypoint_1(void*);
extern f32 _mlwave_entrypoint_5(void*, f32, f32);
extern f32 ml_normalizeAngle_f(f32);

ActorData* chfloater_entrypoint_0()
{
    return &D_808002A0_chfloater;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/floater/func_8080000C_chfloater.s")
#else
// NONMATCHING: frame 0x38 vs 0x30; mem/p1 stack slots shifted by 8, otherwise identical
void func_8080000C_chfloater(Actor* arg0) {
    u8* mem;
    u8* p1;

    mem = actor_getAdditionalMem(arg0, 0);
    _mlwave_entrypoint_1(mem);
    p1 = mem + 0x1C;
    _mlwave_entrypoint_1(p1);
    _mlwave_entrypoint_1(mem + 0x38);
    arg0->rotation[2] = ml_normalizeAngle_f(*(f32*)((u8*)arg0 + 0x28) + _mlwave_entrypoint_5(p1, -7.5f, 7.5f));
    arg0->rotation[0] = ml_normalizeAngle_f(*(f32*)((u8*)arg0 + 0x2C) + _mlwave_entrypoint_5(mem, -3.0f, 3.0f));
    arg0->position[1] = *(f32*)((u8*)arg0 + 0x30) + _mlwave_entrypoint_5(mem + 0x38, -20.0f, 20.0f);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/floater/func_808000C0_chfloater.s")
