#include "common.h"

extern ActorData D_808000B0_chlavafall;
ActorData* chlavafall_entrypoint_0()
{
    return &D_808000B0_chlavafall;
}
void func_8080000C_chlavafall(Actor *arg0) {
    arg0->unk7A_14 = 2;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/fall/func_80800020_chlavafall.s")
