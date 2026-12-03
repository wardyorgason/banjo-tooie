#include "ba/snowll.h"

/* called with no arguments in this overlay */
s32 player_getCurrentHealth();

/* snowball-specific state, reached through PlayerState offset 0x110 (padding in playerstate.h) */
typedef struct ba_snowball_s {
    u8 pad0[0x8];
    f32 unk8;
    f32 unkC;
    u8 pad10[0xC];
    f32 unk1C;
    u8 pad20[0xC];
    u8 unk2C;
} BaSnowball;

typedef struct ba_snowball_player_s {
    u8 pad0[0x110];
    BaSnowball* unk110;
} BaSnowballPlayer;

extern f32 D_80801020_basnowball[];

s32 basnowball_entrypoint_0() 
{
    return 0x30;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/func_80800008_basnowball.s")

f32 func_80800084_basnowball(s32 arg0)
{
    return D_80801020_basnowball[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/func_80800098_basnowball.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/func_808000C0_basnowball.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/func_80800110_basnowball.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/func_80800150_basnowball.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/func_808001B8_basnowball.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/basnowball_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/basnowball_entrypoint_2.s")

f32 basnowball_entrypoint_3(PlayerState* arg0)
{
    return ((BaSnowballPlayer*)arg0)->unk110->unk8;
}

f32 basnowball_entrypoint_4(PlayerState* arg0)
{
    return ((BaSnowballPlayer*)arg0)->unk110->unk1C;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/basnowball_entrypoint_5.s")

s32 basnowball_entrypoint_6()
{
    return player_getCurrentHealth() >= 5;
}

void basnowball_entrypoint_7(PlayerState* arg0)
{
    ((BaSnowballPlayer*)arg0)->unk110->unk2C = 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/basnowball_entrypoint_8.s")

void basnowball_entrypoint_9(PlayerState* arg0, f32 arg1)
{
    ((BaSnowballPlayer*)arg0)->unk110->unkC = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/basnowball_entrypoint_10.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/func_808007CC_basnowball.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/func_8080099C_basnowball.s")

void basnowball_entrypoint_11(s32 arg0)
{
    func_800F796C(arg0, 0x3);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/basnowball_entrypoint_12.s")
