#include "common.h"

extern ActorData D_80800290_chrainripples;
ActorData* chrainripples_entrypoint_0()
{
    return &D_80800290_chrainripples;
}
f32 func_808001FC_chrainripples(Actor* arg0);

void func_8080000C_chrainripples(Actor* arg0) {
    ((f32*)arg0->actorData)[5] = func_808001FC_chrainripples(arg0) + 4.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/rainripples/func_80800040_chrainripples.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/rainripples/func_808001FC_chrainripples.s")
