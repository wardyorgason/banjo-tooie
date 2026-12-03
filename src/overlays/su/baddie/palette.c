#include "common.h"

typedef struct {
    /* 0x000 */ u16 unk0;
    /* 0x002 */ u16 unk2;
    /* 0x004 */ s16 unk4;
    /* 0x006 */ s16 unk6;
    /* 0x008 */ f32 unk8;
    /* 0x00C */ f32 unkC;
    /* 0x010 */ u32 unk10[0x200];
} SuBaddiePalette;

void subaddiepalette_entrypoint_0(Actor *, SuBaddiePalette *, u16);
void subaddiepalette_entrypoint_1(Actor *, SuBaddiePalette *);
s32 subaddiepalette_entrypoint_2(Actor *, SuBaddiePalette *, u16, f32);
void subaddiepalette_entrypoint_3(Actor *, SuBaddiePalette *, s32);
void subaddiepalette_entrypoint_4(Actor *, SuBaddiePalette *);

void *asset_load(s32);
s32 func_800D6CEC(s32);
void rare_memcpy(void *, void *, s32);
void func_801032B0(Actor *, s32, u16);

void subaddiepalette_entrypoint_0(Actor *arg0, SuBaddiePalette *arg1, u16 arg2)
{
    rare_memcpy(arg1->unk10, asset_load(arg2), 0x800);
    func_800D6CEC(arg2);
    arg1->unk0 = arg2;
    arg1->unk4 = 0;
    subaddiepalette_entrypoint_4(arg0, arg1);
    func_801032B0(arg0, arg0->unk0->unk14, arg2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/palette/subaddiepalette_entrypoint_1.s")

s32 subaddiepalette_entrypoint_2(Actor *arg0, SuBaddiePalette *arg1, u16 arg2, f32 arg3)
{
    if (arg1->unk0 == arg2) {
        return 0;
    }
    arg1->unk4 = 1;
    arg1->unkC = arg3;
    arg1->unk8 = arg3;
    arg1->unk2 = arg1->unk0;
    arg1->unk0 = arg2;
    arg0->unk0->unk16 = arg2;
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/palette/subaddiepalette_entrypoint_3.s")

void subaddiepalette_entrypoint_4(Actor *arg0, SuBaddiePalette *arg1)
{
    arg1->unk6 = 1;
    if (*(s16 *)((u8 *)arg0 + 0x60) != 0) {
        if ((u32)*(u8 *)((u8 *)arg0 + 0x7B) >> 6) {
            return;
        }
    }
    if (*(u8 *)((u8 *)arg0 + 0x70) & 1) {
        arg1->unk6++;
    }
}
