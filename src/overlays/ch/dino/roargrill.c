#include "common.h"
#include "core2/1EE4020.h"

void func_80800000_chdinoroargrill(Actor *arg0)
{
    ((f32 *)arg0->actorData)[4] = 0.0f;
    func_8010A800(arg0, 0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/roargrill/func_80800028_chdinoroargrill.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/roargrill/func_80800124_chdinoroargrill.s")

extern ActorData D_80800258_chdinoroargrill;
ActorData* chdinoroargrill_entrypoint_0()
{
    return &D_80800258_chdinoroargrill;
}
