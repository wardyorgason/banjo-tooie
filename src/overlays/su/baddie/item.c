#include "common.h"
#include "su/baddielink.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s32 unk8[2];
    /* 0x10 */ f32 unk10;
} SuBaddieItem;

void subaddieitem_entrypoint_0(SuBaddieItem *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    arg0->unk0 = 0;
    arg0->unk4 = arg1;
    arg0->unk6 = arg2;
    arg0->unk1 = arg3;
    arg0->unk2 = 0;
    arg0->unk3 = 0;
    arg0->unk10 = 0.0f;
    _subaddielink_entrypoint_0(arg0->unk8);
}

void subaddieitem_entrypoint_1(SuBaddieItem *arg0, s32 arg1)
{
    arg0->unk2 = arg1;
}

void subaddieitem_entrypoint_2(SuBaddieItem *arg0)
{
    func_80090658(1, arg0);
    arg0->unk3 = 1;
    arg0->unk0 = 1;
    arg0->unk10 = 0.0f;
    _subaddielink_entrypoint_0(arg0->unk8);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/item/subaddieitem_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/item/func_80800224_subaddieitem.s")
