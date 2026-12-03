#include "common.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} ScorePointsVecF;

extern void _chbaddiesetup_entrypoint_6(s32*, s32, s32, s32, s32, s32, s32);
extern void _chscorepoints_entrypoint_1(void);

extern ActorData D_808003C0_chscorepoints;
ActorData* chscorepoints_entrypoint_0()
{
    return &D_808003C0_chscorepoints;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/scorepoints/func_8080000C_chscorepoints.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/scorepoints/func_808000BC_chscorepoints.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/scorepoints/func_8080019C_chscorepoints.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/scorepoints/chscorepoints_entrypoint_1.s")

void chscorepoints_entrypoint_2(s32 arg0, s32 arg1, ScorePointsVecF* arg2, s32 arg3)
{
    _chbaddiesetup_entrypoint_6((s32*)_chscorepoints_entrypoint_1, arg0, arg1, arg2->unk0, arg2->unk4, arg2->unk8, arg3);
}
