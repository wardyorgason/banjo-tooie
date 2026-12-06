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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/data/sucoasterdata_entrypoint_2.s")
#else
// NONMATCHING: jump table label/rodata position only
s32 sucoasterdata_entrypoint_2(s32 arg0)
{
    switch (arg0) {
    case 0:
        return 60;
    case 1:
        return 60;
    case 2:
        return 90;
    case 3:
        return 120;
    case 4:
        return 50;
    case 5:
        return 120;
    case 6:
        return 80;
    case 7:
        return 40;
    case 8:
        return 120;
    default:
        return 0;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/data/sucoasterdata_entrypoint_3.s")
#else
// NONMATCHING: jump table label/rodata position only
s32 sucoasterdata_entrypoint_3(s32 arg0)
{
    switch (arg0) {
    case 0:
        return 240;
    case 1:
        return 210;
    case 2:
        return 180;
    case 3:
        return 300;
    case 4:
        return 120;
    case 5:
        return 300;
    case 6:
        return 200;
    case 7:
        return 170;
    case 8:
        return 200;
    default:
        return 0;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/data/sucoasterdata_entrypoint_4.s")
#else
// NONMATCHING: jump table label/rodata position only
s32 sucoasterdata_entrypoint_4(s32 arg0)
{
    switch (arg0) {
    case 0:
        return 320;
    case 1:
        return 300;
    case 2:
        return 340;
    case 3:
        return 360;
    case 4:
        return 400;
    case 5:
        return 380;
    case 6:
        return 420;
    case 7:
        return 440;
    case 8:
        return 460;
    default:
        return 0;
    }
}
#endif

extern u8 D_8080084C_sucoasterdata[];
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/data/sucoasterdata_entrypoint_5.s")
#else
// NONMATCHING: jump table label/rodata position only
extern u8 D_80800990_sucoasterdata[];
extern u8 D_808006FC_sucoasterdata[];
extern u8 D_80800750_sucoasterdata[];
extern u8 D_808007A4_sucoasterdata[];
extern u8 D_808007F8_sucoasterdata[];
extern u8 D_808008A0_sucoasterdata[];
extern u8 D_808008F4_sucoasterdata[];
extern u8 D_80800948_sucoasterdata[];

u8 *sucoasterdata_entrypoint_5(s32 arg0, s32 arg1, s32 *arg2)
{
    switch (arg0) {
    case 0:
        *arg2 = 7;
        return D_8080084C_sucoasterdata;
    case 1:
        *arg2 = 7;
        return D_80800990_sucoasterdata;
    case 3:
        switch (arg1) {
        case 0x327:
            *arg2 = 7;
            return D_808006FC_sucoasterdata;
        case 0x328:
            *arg2 = 7;
            return D_80800750_sucoasterdata;
        case 0x329:
            *arg2 = 7;
            return D_808007A4_sucoasterdata;
        case 0x32A:
            *arg2 = 7;
            return D_808007F8_sucoasterdata;
        }
        *arg2 = 0;
        break;
    case 5:
        *arg2 = 7;
        return D_808008A0_sucoasterdata;
    case 6:
        *arg2 = 7;
        return D_808008F4_sucoasterdata;
    case 7:
        *arg2 = 6;
        return D_80800948_sucoasterdata;
    default:
        *arg2 = 0;
        break;
    }
    return NULL;
}
#endif
