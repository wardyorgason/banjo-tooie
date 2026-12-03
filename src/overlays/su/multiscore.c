#include "common.h"
#include "ba/deathmatch.h"
#include "core2/1ECE0B0.h"

typedef struct {
    u8 pad0[7];
    u8 unk7;
    s16 unk8;
    u8 padA[0xA];
    f32 unk14;
    f32 unk18;
    u8 pad1C[4];
} MsCell; /* 0x20 */

typedef struct {
    s32 unk0;
    s32 unk4[15];
    MsCell cells[7];
    u8 pad120[0x1C];
} MsData; /* 0x13C */

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} MsScore;

extern s32 D_808014B0_sumultiscore[];

void sumultiscore_entrypoint_9(MsData *arg0, s32 arg1, s32 arg2, s32 arg3);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/sumultiscore_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/sumultiscore_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/func_80800140_sumultiscore.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/sumultiscore_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/sumultiscore_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/sumultiscore_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/sumultiscore_entrypoint_5.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/sumultiscore_entrypoint_6.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/func_80800BFC_sumultiscore.s")

void func_80800D24_sumultiscore(s32 arg0, s32 arg1, MsScore *arg2) {
    arg2->unk8 = character_getCurrentHealth(arg1);
}

void func_80800D54_sumultiscore(s32 arg0, s32 arg1, s32 arg2) {
}
void func_80800D64_sumultiscore(s32 arg0, s32 arg1, MsScore *arg2) {
    s32 idx;

    idx = _badeathmatch_entrypoint_6(character_getPlayerState(arg1));
    arg2->unk2 = D_808014B0_sumultiscore[idx];
    arg2->unk8 = _badeathmatch_entrypoint_9(character_getPlayerState(arg1), idx);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/func_80800DD0_sumultiscore.s")

void func_80800E84_sumultiscore(s32 arg0, s32 arg1, s32 arg2) {
}
void sumultiscore_entrypoint_7(MsData *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 idx = arg0->unk4[arg2];

    arg3 += arg0[arg1].cells[idx].unk8;
    sumultiscore_entrypoint_9(arg0, arg1, arg2, arg3);
}

s16 sumultiscore_entrypoint_8(MsData *arg0, s32 arg1, s32 arg2) {
    s32 idx = arg0->unk4[arg2];

    return arg0[arg1].cells[idx].unk8;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/sumultiscore_entrypoint_9.s")
#else
// NONMATCHING: row+idx*32 sum CSE'd (original recomputes it in the if body); register numbers
void sumultiscore_entrypoint_9(MsData *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 idx;
    MsData *row;

    idx = arg0->unk4[arg2];
    row = &arg0[arg1];
    row->cells[idx].unk8 = arg3;
    if (arg2 == 4) {
        row->cells[idx].unk14 = 1.0f;
    }
}
#endif

void sumultiscore_entrypoint_10(MsData *arg0, s32 arg1) {
    s32 idx = arg0->unk4[5];

    arg0[arg1].cells[idx].unk7 = 1;
}

void sumultiscore_entrypoint_11(MsData *arg0, s32 arg1, s32 arg2, f32 arg3) {
    s32 idx = arg0->unk4[arg2];

    arg0[arg1].cells[idx].unk18 = arg3;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/sumultiscore_entrypoint_12.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/func_80801160_sumultiscore.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/func_808011E0_sumultiscore.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/func_80801340_sumultiscore.s")
