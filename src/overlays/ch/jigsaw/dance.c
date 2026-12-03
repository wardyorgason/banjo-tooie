#include "common.h"

void func_800C8B84(s32);
s32 collectable_getSpecialColorIdx_DUPE(s32, s32);
s32 func_800C8A98(void);
void func_800CF9E4(s32, s32, s32);
void func_800C8CB8(s32, f32[3]);

void func_80800000_chjigsawdance(Actor* arg0)
{
    s32 idx;

    idx = collectable_getSpecialColorIdx_DUPE((s32)arg0->unk50, 1);
    if (idx != -1)
    {
        arg0->unk6C_0 = func_800C8A98();
        func_800CF9E4((s32)arg0->unk50, 1, arg0->unk6C_0);
        func_800C8CB8(arg0->unk6C_0, arg0->position);
    }
    else
    {
        arg0->unk6C_0 = 0;
    }
}

void func_808000AC_chjigsawdance(Actor* arg0)
{
    if (arg0->unk6C_0 != 0)
    {
        func_800C8B84(arg0->unk6C_0);
        arg0->unk6C_0 = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/dance/func_808000F0_chjigsawdance.s")

void chjigsawdance_entrypoint_0(Actor* arg0, s32 arg1)
{
    arg0->unk50 = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/dance/chjigsawdance_entrypoint_1.s")

extern ActorData D_80800488_chjigsawdance;
ActorData* chjigsawdance_entrypoint_2()
{
    return &D_80800488_chjigsawdance;
}
