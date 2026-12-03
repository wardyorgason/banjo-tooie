#include "common.h"
#include "core2/1EB5980.h"
#include "core2/1EDFED0.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} InAntabEntry;

extern InAntabEntry *D_80806D5C_inantab[];
void func_80101CDC(Actor *, f32);

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ void *unk10;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
} InAntabSfx;

extern InAntabSfx D_80806E30_inantab[];
void func_800E13F0(s32 arg0, f32 arg1);
void func_800E1410(s32 arg0, f32 arg1, f32 arg2);
void func_800E144C(s32 arg0, f32 arg1);
s32 func_800E1540(s32);
s32 func_800E1664(s32 arg0, f32 arg1, f32 arg2, f32 *arg3, void *arg4, s16 arg5);

void inantab_entrypoint_0()
{
    func_800BF744();
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/in/antab/func_80800020_inantab.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/in/antab/func_808057BC_inantab.s")

void func_808064DC_inantab(s32 arg0, s32 arg1, s32 arg2)
{
    if (!func_80800020_inantab(arg0, arg1, arg2)) {
        func_808057BC_inantab(arg0, arg1, arg2);
    }
}

void inantab_entrypoint_1(Unk80132ED0 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Actor *actor;

    actor = func_80106790(arg0);
    if (arg1 == 0) {
        func_80101CDC(actor, rand_fBounded(arg2 * 0.00390625f, arg3 * 0.00390625f));
    }
}

void inantab_entrypoint_2(s32 arg0,s32 arg1)
{
    func_8010114C(arg0,0x5A,arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/in/antab/inantab_entrypoint_3.s")
#else
// NONMATCHING: id kept in v0 (original a0 with a copy in a2), unk10 in t0; registers and scheduling only
void inantab_entrypoint_3(s32 arg0, s32 arg1, s32 arg2)
{
    u8 id;
    s32 v;

    id = D_80806E30_inantab[arg1].unk15;
    if (D_80806E30_inantab[arg1].unk10) {
        func_800E1664(id, D_80806E30_inantab[arg1].unk0, D_80806E30_inantab[arg1].unk8, NULL, D_80806E30_inantab[arg1].unk10, D_80806E30_inantab[arg1].unk14);
        return;
    }
    v = func_800E1540(id);
    if (-1.0f != D_80806E30_inantab[arg1].unk0) {
        func_800E13F0(v, D_80806E30_inantab[arg1].unk0);
    }
    if (-1.0f != D_80806E30_inantab[arg1].unk4) {
        func_800E1410(v, D_80806E30_inantab[arg1].unk4, D_80806E30_inantab[arg1].unk8);
    }
    if (-1.0f != D_80806E30_inantab[arg1].unkC) {
        func_800E144C(v, D_80806E30_inantab[arg1].unkC);
    }
}
#endif





void inantab_entrypoint_4(s32 arg0, s32 arg1, s32 arg2, s16 arg3)
{
    InAntabEntry *p;
    s32 id;

    p = D_80806D5C_inantab[arg0];
    while ((id = p->unk2) != 0) {
        if (arg3 == p->unk0) {
            func_808064DC_inantab(id, arg2, arg1);
            return;
        }
        p++;
    }
}
