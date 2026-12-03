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

s32 timer_reachedZero(f32 *);
f32 func_800F12D4(f32, f32, f32, f32, f32);
void func_800F3214(f32 *, f32 *, f32 *, f32);
void _dbpalette_entrypoint_0(void *, s32, s32 *);
void _dbpalette_entrypoint_1(u32 *, s32, s32 *);

void subaddiepalette_entrypoint_1(Actor *arg0, SuBaddiePalette *arg1)
{
    s32 sp90[4];
    s32 sp80[4];
    s32 sp70[4];
    s32 i;
    s32 ret;
    f32 val;
    void *p1;
    void *p2;
    s32 pad;

    if (arg1->unk4 == 0) {
        return;
    }
    if (arg1->unk4 != 1) {
        return;
    }
    ret = timer_reachedZero(&arg1->unk8);
    val = func_800F12D4(arg1->unk8, 0.0f, arg1->unkC, 1.0f, 0.0f);
    p1 = asset_load(arg1->unk2);
    p2 = asset_load(arg1->unk0);
    for (i = 0; i != 0x200; i++) {
        _dbpalette_entrypoint_0(p1, i, sp90);
        _dbpalette_entrypoint_0(p2, i, sp80);
        func_800F3214((f32 *)sp70, (f32 *)sp90, (f32 *)sp80, val);
        _dbpalette_entrypoint_1(arg1->unk10, i, sp70);
    }
    subaddiepalette_entrypoint_4(arg0, arg1);
    if (ret != 0) {
        arg1->unk4 = 0;
    }
}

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

void func_80100F0C(s32, void *, s32);
s32 func_80100AC4(s32);
void func_800DF720(s32);
s32 func_80103C94(Actor *);
s32 func_800B2840(s32);
void func_800B25D8(s32, s32, void *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/palette/subaddiepalette_entrypoint_3.s")
#else
// NONMATCHING: frame 8 bytes smaller; arg2 spilled late instead of in the prologue, branch-likely instead of plain branches
void subaddiepalette_entrypoint_3(Actor *arg0, SuBaddiePalette *arg1, s32 arg2)
{
    if (arg1->unk6 != 0) {
        if (*(s16 *)((u8 *)arg0 + 0x60) != 0 && ((u32)*(u8 *)((u8 *)arg0 + 0x7B) >> 6) != 0) {
            func_80100F0C(*(s16 *)((u8 *)arg0 + 0x60), arg1->unk10, arg2);
            func_800DF720(func_80100AC4(*(s16 *)((u8 *)arg0 + 0x60)));
        } else {
            func_800B25D8(func_80103C94(arg0), func_800B2840(arg2), arg1->unk10);
        }
    }
    if (arg1->unk6 != 0) {
        arg1->unk6--;
    }
}
#endif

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
