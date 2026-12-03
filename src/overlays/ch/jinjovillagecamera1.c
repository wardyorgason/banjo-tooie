#include "common.h"

s32 _chjinjo_entrypoint_2(s32);
extern u8 D_80800488_chjinjovillagecamera1[];

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jinjovillagecamera1/func_80800000_chjinjovillagecamera1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jinjovillagecamera1/func_80800078_chjinjovillagecamera1.s")

void func_808002BC_chjinjovillagecamera1(s32 arg0)
{
    s32 idx = _chjinjo_entrypoint_2(-1);

    if (idx == -1) {
        return;
    }
    func_800BF744(9, 0);
    func_800BF744(D_80800488_chjinjovillagecamera1[idx], 1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jinjovillagecamera1/func_80800310_chjinjovillagecamera1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jinjovillagecamera1/func_808003C0_chjinjovillagecamera1.s")

extern ActorData D_80800494_chjinjovillagecamera1;
ActorData* chjinjovillagecamera1_entrypoint_0()
{
    return &D_80800494_chjinjovillagecamera1;
}
