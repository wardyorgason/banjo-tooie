#include "common.h"

void func_80102FDC(Actor*, f32);

extern ActorData D_80800500_chdingpot;
ActorData* chdingpot_entrypoint_0()
{
    return &D_80800500_chdingpot;
}
void func_8080000C_chdingpot(Actor* arg0)
{
    func_80102FDC(arg0, arg0->scale * 0.5f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dingpot/func_80800040_chdingpot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dingpot/func_8080021C_chdingpot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dingpot/func_808002B4_chdingpot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dingpot/func_80800350_chdingpot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dingpot/func_80800388_chdingpot.s")
