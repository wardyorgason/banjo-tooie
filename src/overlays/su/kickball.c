#include "common.h"

void* actor_getAdditionalMem(Actor*, u32);
extern f32 D_80801234_sukickball[];

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/func_80800000_sukickball.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_5.s")

s32 sukickball_entrypoint_6(Actor* arg0, s32 arg1)
{
    u8* p = (u8*)actor_getAdditionalMem(arg0, 0) + arg1;

    return *(u8*)(p + 0xA) == 2;
}

s32 sukickball_entrypoint_7(Actor* arg0, s32 arg1)
{
    u8* p = (u8*)actor_getAdditionalMem(arg0, 0) + arg1;

    return *(u8*)(p + 0xA) == 1;
}

s32 sukickball_entrypoint_8(Actor* arg0, s32 arg1)
{
    u8* p = (u8*)actor_getAdditionalMem(arg0, 0) + arg1 * 4;

    return *(s32*)(p + 0x10);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_9.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_10.s")

void sukickball_entrypoint_11(Actor* arg0, s32 arg1)
{
    u8* p = (u8*)actor_getAdditionalMem(arg0, 0) + arg1;

    *(u8*)(p + 0x34) = 0;
}

s32 sukickball_entrypoint_12(Actor* arg0, s32 arg1)
{
    u8* p = (u8*)actor_getAdditionalMem(arg0, 0) + arg1;

    return *(u8*)(p + 0x34);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_13.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_14.s")

f32 sukickball_entrypoint_15(s32 arg0)
{
    return D_80801234_sukickball[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_16.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_17.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_18.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_19.s")
