#include "common.h"

typedef struct {
    u16 unk0;
    u8 pad2[0x26];
} SuCoasterFlyData;

extern SuCoasterFlyData D_80800290_sucoasterflydata[];

s32 sucoasterflydata_entrypoint_0(Actor *arg0)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (arg0->unk0->unk24_22 == D_80800290_sucoasterflydata[i].unk0) {
            return i;
        }
    }
    return 0;
}

SuCoasterFlyData *sucoasterflydata_entrypoint_1(s32 arg0)
{
    return &D_80800290_sucoasterflydata[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/flydata/sucoasterflydata_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/flydata/sucoasterflydata_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/flydata/sucoasterflydata_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/flydata/sucoasterflydata_entrypoint_5.s")
