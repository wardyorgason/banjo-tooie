#include "sc/infobar.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ u8 unkA;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ s16 unk30;
    /* 0x32 */ u8 unk32;
} InfoBar; /* size 0x34 */

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/infobar/func_80800000_scinfobar.s")

void func_808000B0_scinfobar(InfoBar *this)
{
    this->unk2C = this->unk2E = this->unk30 = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/infobar/func_808000C4_scinfobar.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/infobar/func_80800144_scinfobar.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/infobar/scinfobar_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/infobar/scinfobar_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/infobar/scinfobar_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/infobar/scinfobar_entrypoint_3.s")

void scinfobar_entrypoint_4(InfoBar *this, s32 arg1)
{
    this->unk28 = arg1;
}

void scinfobar_entrypoint_5(InfoBar *this, s32 arg1)
{
    this->unkA = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/infobar/scinfobar_entrypoint_6.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/infobar/scinfobar_entrypoint_7.s")

void scinfobar_entrypoint_8(InfoBar *this, s32 arg1)
{
    if (this->unk2) {
        this->unk2C = arg1;
    } else {
        this->unk20 = arg1;
    }
}

void scinfobar_entrypoint_9(InfoBar *this, s32 arg1)
{
    if (this->unk2) {
        this->unk2E = arg1;
    } else {
        this->unk24 = arg1;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/infobar/scinfobar_entrypoint_10.s")

s32 scinfobar_entrypoint_11(InfoBar *this)
{
    return this->unk14 * this->unk8;
}

s32 scinfobar_entrypoint_12(InfoBar *this)
{
    return this->unk8;
}

f32 scinfobar_entrypoint_13(InfoBar *this)
{
    return this->unk14;
}

s32 scinfobar_entrypoint_14(InfoBar *this)
{
    return this->unk28;
}

s32 scinfobar_entrypoint_15(InfoBar *this)
{
    return this->unk1;
}

s32 scinfobar_entrypoint_16(InfoBar *this)
{
    return this->unk4;
}

s32 scinfobar_entrypoint_17(InfoBar *this)
{
    return this->unkA;
}

f32 scinfobar_entrypoint_18(InfoBar *this)
{
    return this->unkC;
}

s32 scinfobar_entrypoint_19(InfoBar *this)
{
    return this->unk20;
}

s32 scinfobar_entrypoint_20(InfoBar *this)
{
    return this->unk24;
}

s32 scinfobar_entrypoint_21(InfoBar *this)
{
    return this->unk0 == 0x64;
}

s32 scinfobar_entrypoint_22(InfoBar *this)
{
    return this->unk0 == 0x66;
}

s32 scinfobar_entrypoint_23(InfoBar *this)
{
    return this->unk0 == 0x65;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/infobar/func_80800608_scinfobar.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/infobar/func_808006EC_scinfobar.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/infobar/scinfobar_entrypoint_24.s")
