#include "common.h"

/* prototypes for this unit */
s32 _glcutDll_entrypoint_20();
s32 flag_getValue(s32);
void ml_vec3f_assign_value(f32*, f32, f32, f32);
void func_808008B4_chdinofamilysmall(Actor*, s32);

void func_80800000_chdinofamilysmall(Actor* arg0)
{
    if (_glcutDll_entrypoint_20() != 0) {
        func_808008B4_chdinofamilysmall(arg0, 0xA);
    } else if (flag_getValue(0x15F) == 0) {
        func_808008B4_chdinofamilysmall(arg0, 1);
    } else {
        func_808008B4_chdinofamilysmall(arg0, 9);
    }
    *(f32*)((u8*)arg0 + 0x34) = arg0->position[1];
    ml_vec3f_assign_value((f32*)&arg0->actorData[4], 1.0f, 1.0f, 1.0f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familysmall/func_80800090_chdinofamilysmall.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familysmall/func_808008B4_chdinofamilysmall.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familysmall/func_80800AF4_chdinofamilysmall.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familysmall/func_80800C10_chdinofamilysmall.s")

extern ActorData D_80800F20_chdinofamilysmall;
ActorData* chdinofamilysmall_entrypoint_0()
{
    return &D_80800F20_chdinofamilysmall;
}
