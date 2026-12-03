#include "common.h"

extern ActorData D_808005D0_changlerbossbubble;
ActorData* changlerbossbubble_entrypoint_0()
{
    return &D_808005D0_changlerbossbubble;
}
extern f32 func_800EC75C(s32, f32*);
extern void ml_vec3s_clear(s16*);

void func_8080000C_changlerbossbubble(Actor* arg0)
{
    f32 sp1C[3];

    func_800EC75C((s32)arg0->unk0, &sp1C);
    ml_vec3s_clear((s16*)((u8*)arg0->unk0 + 0x1E));
    *(f32*)((u8*)arg0 + 0x34) = 0.75f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/bubble/func_80800054_changlerbossbubble.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/bubble/func_80800194_changlerbossbubble.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/bubble/func_80800200_changlerbossbubble.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/bubble/func_80800334_changlerbossbubble.s")

extern f32 func_800F5BF0(s32, f32*);

void func_80800450_changlerbossbubble(Actor* arg0)
{
    func_800F5BF0(*(s32*)((u8*)arg0 + 0x6C) & 0x1FF, arg0->position);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/bubble/func_80800480_changlerbossbubble.s")
