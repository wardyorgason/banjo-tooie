#include "common.h"

extern void _capod_entrypoint_22(void);

extern ActorData D_80800430_chdiggerbossdoor;
ActorData* chdiggerbossdoor_entrypoint_0()
{
    return &D_80800430_chdiggerbossdoor;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/digger/bossdoor/func_8080000C_chdiggerbossdoor.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/digger/bossdoor/func_808000B0_chdiggerbossdoor.s")

void func_808002A8_chdiggerbossdoor(Actor *arg0)
{
    if (arg0->unk6C_0) {
        _capod_entrypoint_22();
        arg0->unk6C_0 = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/digger/bossdoor/func_808002E8_chdiggerbossdoor.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/digger/bossdoor/func_80800370_chdiggerbossdoor.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/digger/bossdoor/chdiggerbossdoor_entrypoint_1.s")
