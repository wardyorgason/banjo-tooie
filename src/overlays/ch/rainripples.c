#include "common.h"
#include "core2/1EC8070.h"
#include "core2/1E97EF0.h"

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

f32 func_808001FC_chrainripples(Actor* arg0) {
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_vec3f_copy(sp34, arg0->position);
    ml_vec3f_copy(sp28, arg0->position);
    sp34[1] += 100.0f;
    sp28[1] -= 100.0f;
    if (func_800BEF00(sp34, sp28, sp1C, 0x1F00)) {
        return sp28[1];
    }
    return arg0->position[1];
}
