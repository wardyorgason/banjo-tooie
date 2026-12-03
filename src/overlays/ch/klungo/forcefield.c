#include "common.h"

extern ActorData D_80800400_chklungoforcefield;
ActorData* chklungoforcefield_entrypoint_0()
{
    return &D_80800400_chklungoforcefield;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/forcefield/func_8080000C_chklungoforcefield.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/forcefield/func_808000F0_chklungoforcefield.s")

extern void func_800C8B84(s32);
extern void func_800E8C08(u8);

void func_808001D4_chklungoforcefield(Actor* arg0)
{
    Actor* p;
    s32 temp;
    u8 b;

    p = arg0;
    temp = p->actorData[0];
    if (temp != 0) {
        func_800C8B84(temp);
        p->actorData[0] = 0;
    }
    b = ((u8*)p)[0x24];
    if (b != 0) {
        func_800E8C08(b);
        ((u8*)p)[0x24] = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/forcefield/func_80800228_chklungoforcefield.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/forcefield/func_80800288_chklungoforcefield.s")
