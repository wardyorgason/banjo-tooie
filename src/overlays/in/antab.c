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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/in/antab/func_808057BC_inantab.s")
#else
// NONMATCHING: arg2 and loop pointer kept in saved registers (s3/s0) instead of arg2 reloaded from its stack home and the pointer spilled around calls (frame 0x38 vs 0x70); jtbl label vs .rodata; dead trailing return dropped
extern f32 D_80807684_inantab[];
extern f32 D_808076D8_inantab[];
extern f32 D_8080771C_inantab[];
extern f32 D_80807740_inantab[];
extern f32 D_80807764_inantab[];
extern f32 D_80807768_inantab[];
extern f32 D_8080776C_inantab[];
extern f32 D_80807770_inantab[];
extern f32 D_8080777C_inantab[];
extern void _indrv_fx_entrypoint_0(void);
extern void _indrv_lights_entrypoint_0(void);
extern void _indrv_audio_entrypoint_0(void);
extern void _inantab_entrypoint_1(void);
void _anseq_entrypoint_3(s32 arg0, f32 duration, void *func_ptr, s32 arg3, s32 arg4, s32 arg5);
void _anseq_entrypoint_4(s32 arg0, f32 duration, void *func_ptr, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void _chanim_entrypoint_4(s32 arg0, f32 scale, s32 arg2, s32 arg3, s32 arg4);
void _chanim_entrypoint_5(s32 arg0, f32 scale, s32 arg2, s32 arg3, s32 arg4);

s32 func_808057BC_inantab(s32 arg0, s32 arg1, s32 arg2)
{
    f32 *p;

    switch (arg0) {
    case 0x26:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        p = D_80807684_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xE, 4);
            p++;
        } while (p != D_808076D8_inantab);
        p = D_80807684_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xE, 5);
            p++;
        } while (p != D_808076D8_inantab);
        p = D_808076D8_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xE, 4);
            p++;
        } while (p != D_8080771C_inantab);
        p = D_808076D8_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xE, 5);
            p++;
        } while (p != D_8080771C_inantab);
        return 1;
    case 0x37:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 0);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.03f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.426f, arg2, 4, 1);
        _chanim_entrypoint_4(arg1, 0.934f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.934f, arg2, 4, 0);
        return 1;
    case 0x25:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.0348f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.418f, arg2, 3, 0);
        return 1;
    case 0x67:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.0312f, arg2, 3, 1);
        return 1;
    case 0x27:
        p = D_8080771C_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0xF, 4);
            p++;
        } while (p != D_80807740_inantab);
        _anseq_entrypoint_3(arg1, 0.1f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.15f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.2f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.25f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.3f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.35f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.4f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.45f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.5f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.55f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.6f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.65f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.7f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.75f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.8f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.85f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.9f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.95f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        _anseq_entrypoint_3(arg1, 0.99f, _indrv_lights_entrypoint_0, 0x70006, arg2, 4);
        return 1;
    case 0x3F:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 2, 3);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 1);
        return 1;
    case 0x40:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 2, 1);
        return 1;
    case 0x41:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 4, 2);
        return 1;
    case 0x42:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 2);
        return 1;
    case 0x43:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 2, 2);
        return 1;
    case 0x47:
        _anseq_entrypoint_4(arg1, 0.0f, _inantab_entrypoint_1, arg2, 0, 0x100, 0x200);
        _anseq_entrypoint_4(arg1, 0.5f, _inantab_entrypoint_1, arg2, 0, 0x100, 0x200);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 1, 0);
        _chanim_entrypoint_4(arg1, 0.5f, arg2, 1, 1);
        _chanim_entrypoint_5(arg1, -1.0f, arg2, 2, 4);
        return 1;
    case 0x48:
        p = D_80807740_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0x13, -1);
            p++;
        } while (p != D_80807764_inantab);
        return 1;
    case 0x49:
        p = D_80807764_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0x14, -1);
            p++;
        } while (p != D_80807768_inantab);
        p = D_80807768_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x30000, -0x100, 0);
            p++;
        } while (p != D_8080776C_inantab);
        p = D_8080776C_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_lights_entrypoint_0, 0x30000, 0, 0x4C);
            p++;
        } while (p != D_80807770_inantab);
        return 1;
    case 0x4C:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 0);
        return 1;
    case 0x4D:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 0);
        return 1;
    case 0x4E:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 0);
        return 1;
    case 0x4F:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 0);
        return 1;
    case 0x50:
        _chanim_entrypoint_4(arg1, 0.01f, arg2, 3, 1);
        p = D_80807770_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_fx_entrypoint_0, arg2, 0x18, 4);
            p++;
        } while (p != D_8080777C_inantab);
        return 1;
    case 0x54:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 0);
        return 1;
    case 0x55:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 1);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 0);
        return 1;
    case 0x61:
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 3, 0);
        _chanim_entrypoint_4(arg1, 0.0f, arg2, 5, 1);
        return 1;
    case 0x68:
        _anseq_entrypoint_3(arg1, 0.1f, _indrv_fx_entrypoint_0, arg2, 0x1A, 4);
        _anseq_entrypoint_3(arg1, 0.2f, _indrv_fx_entrypoint_0, arg2, 0x1B, 5);
        _anseq_entrypoint_3(arg1, 0.3f, _indrv_fx_entrypoint_0, arg2, 0x1C, 6);
        _anseq_entrypoint_3(arg1, 0.4f, _indrv_fx_entrypoint_0, arg2, 0x1D, 7);
        _anseq_entrypoint_3(arg1, 0.5f, _indrv_fx_entrypoint_0, arg2, 0x1E, 8);
        _anseq_entrypoint_3(arg1, 0.15f, _indrv_fx_entrypoint_0, arg2, 0x1A, 6);
        _anseq_entrypoint_3(arg1, 0.25f, _indrv_fx_entrypoint_0, arg2, 0x1B, 9);
        _anseq_entrypoint_3(arg1, 0.35f, _indrv_fx_entrypoint_0, arg2, 0x1C, 0xA);
        _anseq_entrypoint_3(arg1, 0.6f, _indrv_fx_entrypoint_0, arg2, 0x1D, 0xB);
        _anseq_entrypoint_3(arg1, 0.7f, _indrv_fx_entrypoint_0, arg2, 0x1E, 0xC);
        p = D_8080777C_inantab;
        do {
            _anseq_entrypoint_3(arg1, *p, _indrv_audio_entrypoint_0, arg2, 0xB5, -2);
            p++;
        } while (p != D_8080777C_inantab + 1);
        return 1;
    default:
        return 0;
    }
    return 1;
}
#endif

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
