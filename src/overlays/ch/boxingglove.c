#include "common.h"

extern ActorData D_80800708_chboxingglove;
ActorData* chboxingglove_entrypoint_0()
{
    return &D_80800708_chboxingglove;
}
extern ActorData D_80800750_chboxingglove;
ActorData* chboxingglove_entrypoint_1()
{
    return &D_80800750_chboxingglove;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boxingglove/func_80800018_chboxingglove.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boxingglove/func_80800168_chboxingglove.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boxingglove/func_808001CC_chboxingglove.s")

void func_808002AC_chboxingglove(Actor* arg0)
{
    f32 y = arg0->position[1];

    *(u8*)((u8*)arg0 + 0x65) &= 0xFFFE;
    arg0->position[1] = y - 70.0f;
    *(f32*)((u8*)arg0 + 0x28) = y;
    arg0->unk58 = 1.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boxingglove/func_808002E0_chboxingglove.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boxingglove/func_808004F8_chboxingglove.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boxingglove/func_80800544_chboxingglove.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boxingglove/func_80800630_chboxingglove.s")
