#include "common.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
} subaddielink_Struct;

void subaddielink_entrypoint_0(subaddielink_Struct *arg0)
{
    arg0->unk4 = 0;
    arg0->unk0 = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/link/subaddielink_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/link/subaddielink_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/link/subaddielink_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/link/subaddielink_entrypoint_4.s")

void subaddielink_entrypoint_5(subaddielink_Struct *arg0, subaddielink_Struct *arg1)
{
    arg1->unk0 = arg0->unk0;
    arg1->unk4 = arg0->unk4;
}
