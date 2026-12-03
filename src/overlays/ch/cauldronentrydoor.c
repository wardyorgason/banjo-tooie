#include "ch/cauldronentrydoor.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cauldronentrydoor/func_80800000_chcauldronentrydoor.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cauldronentrydoor/func_808000C8_chcauldronentrydoor.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cauldronentrydoor/func_80800168_chcauldronentrydoor.s")

s32 flag_getValue(s32);

void func_808001FC_chcauldronentrydoor(Actor* arg0)
{
    arg0->unk6C_0 = 0;
    *(f32 *)&arg0->actorData[0] = 0.0f;
    if (flag_getValue(0x436)) {
        *(f32 *)&arg0->actorData[1] = 360.0f;
    } else {
        *(f32 *)&arg0->actorData[1] = 270.0f;
    }
    *(f32 *)&arg0->actorData[2] = 0.5f;
    arg0->rotation[0] = *(f32 *)&arg0->actorData[1];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cauldronentrydoor/func_80800274_chcauldronentrydoor.s")

void func_80800370_chcauldronentrydoor(s32 arg0) 
{
}
void chcauldronentrydoor_entrypoint_0()
{
    func_800E1720();
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cauldronentrydoor/func_80800398_chcauldronentrydoor.s")

extern ActorData D_80800550_chcauldronentrydoor;
ActorData* chcauldronentrydoor_entrypoint_1()
{
    return &D_80800550_chcauldronentrydoor;
}
extern ActorData D_80800598_chcauldronentrydoor;
ActorData* chcauldronentrydoor_entrypoint_2()
{
    return &D_80800598_chcauldronentrydoor;
}
