#include "common.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4020.h"

extern ActorData D_80800180_chspiralgrill;
ActorData* chspiralgrill_entrypoint_0()
{
    return &D_80800180_chspiralgrill;
}

void func_8080000C_chspiralgrill(Actor *arg0)
{
    func_8010A800(arg0, 0);
    func_80109EEC(arg0, 0x40);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spiralgrill/func_8080003C_chspiralgrill.s")
