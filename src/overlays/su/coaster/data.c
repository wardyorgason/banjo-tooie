#include "common.h"

typedef struct {
    u16 unk0;
    u8 pad2[0x5A];
} SuCoasterDataEntry;

extern SuCoasterDataEntry D_808003C0_sucoasterdata[];
extern SuCoasterDataEntry D_8080041C_sucoasterdata[];

s32 sucoasterdata_entrypoint_0(Actor *arg0)
{
    u32 id;
    s32 i;
    SuCoasterDataEntry *p;

    id = arg0->unk0->unk24_22;
    if (id == D_808003C0_sucoasterdata[0].unk0) {
        return 0;
    }
    for (i = 1; i < 9; i++) {
        if (id == D_808003C0_sucoasterdata[i].unk0) {
            return i;
        }
    }
    return 0;
}

SuCoasterDataEntry *sucoasterdata_entrypoint_1(s32 arg0)
{
    return &D_808003C0_sucoasterdata[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/data/sucoasterdata_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/data/sucoasterdata_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/data/sucoasterdata_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/data/sucoasterdata_entrypoint_5.s")
