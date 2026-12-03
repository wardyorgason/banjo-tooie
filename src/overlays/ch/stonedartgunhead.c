#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800000_chstonedartgunhead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_808000A8_chstonedartgunhead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_808001B4_chstonedartgunhead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800224_chstonedartgunhead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800364_chstonedartgunhead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800908_chstonedartgunhead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800AA4_chstonedartgunhead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800B6C_chstonedartgunhead.s")

extern ActorData D_80800F10_chstonedartgunhead;
ActorData* chstonedartgunhead_entrypoint_0()
{
    return &D_80800F10_chstonedartgunhead;
}
void ml_vec3f_copy(f32*, f32*);
void func_80800BE8_chstonedartgunhead(Actor* arg0)
{
    ml_vec3f_copy((f32*)((u8*)arg0 + 0x18), arg0->position);
    arg0->unk58 = 4.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800C28_chstonedartgunhead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800D50_chstonedartgunhead.s")

extern ActorData D_80800FB0_chstonedartgunhead;
ActorData* chstonedartgunhead_entrypoint_1()
{
    return &D_80800FB0_chstonedartgunhead;
}
