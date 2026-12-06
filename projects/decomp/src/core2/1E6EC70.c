#include "core2/1E6EC70.h"
#include "core2/1E66990.h"
#include "core2/1E75920.h"
#include "core2/1E77A20.h"
#include "core2/1EAD6C0.h"
#include "core2/1ECD170.h"

struct ba_unknown_7C_s {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ u8 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
};

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ u8 unk2;
    /* 0x3 */ u8 unk3;
} Struct_80095388_Entry;

typedef struct {
    /* 0x0 */ u8 pad0[0xC];
    /* 0xC */ Struct_80095388_Entry entries[1];
} Struct_80095388;

s32 func_800953E0(PlayerState *, s32 *, s32);

s32 func_80095380(void)
{
	return 0x18;
}

s32 func_80095388(s32 *arg0, s32 arg1, Struct_80095388 *arg2, s32 arg3)
{
    Struct_80095388_Entry *p;
    s32 lim;

    lim = arg3 + 1000;
    for (p = arg2->entries; p->unk0 >= 0; p++) {
        if (p->unk0 + lim < arg1) {
            *arg0 = p->unk2;
            return p->unk3;
        }
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E6EC70/func_800953E0.s")
#else
// NONMATCHING: jump table label (.rodata vs jtbl_) only
extern Struct_80095388 D_80117E60;

s32 func_800953E0(PlayerState *arg0, s32 *arg1, s32 arg2)
{
    *arg1 = 0;
    if (arg2 < 0)
    {
        return 0;
    }
    switch (player_getTransformation(arg0))
    {
    case 10:
        if (func_8009E71C(arg0, 0x13) != 0)
        {
            return func_80095388(arg1, arg2, &D_80117E60, 0x3E8);
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        break;
    }
    return func_80095388(arg1, arg2, &D_80117E60, 0);
}
#endif

void func_80095490(PlayerState *arg0)
{
    f32 sp1C[3];

    player_getCoords(arg0, sp1C);
    arg0->unk7C->unk14 = func_800953E0(arg0, &arg0->unk7C->unk10, (s32)(arg0->unk7C->position[1] - sp1C[1]));
}

s32 func_800954E8(PlayerState *arg0, s32 *arg1)
{
    if (cheat_isActive(3)) {
        *arg1 = 0;
    } else {
        *arg1 = arg0->unk7C->unk10;
    }
    return arg0->unk7C->unk14;
}

f32 func_80095534(PlayerState *arg0)
{
    f32 sp1C[3];
    s32 diff;

    player_getCoords(arg0, sp1C);
    diff = arg0->unk7C->position[1] - sp1C[1];
    return diff;
}

s32 func_8009557C(PlayerState *arg0)
{
    return arg0->unk7C->unkC;
}

void func_80095588(PlayerState *arg0, s32 arg1)
{
    arg0->unk7C->unkC = arg1;
    if (arg0->unk7C->unkC == 2 || arg0->unk7C->unkC == 3) {
        func_800956B8(arg0);
    }
}

void func_800955CC(PlayerState *arg0)
{
    player_getCoords(arg0, arg0->unk7C->position);
    arg0->unk7C->unkC = 0;
    func_80095588(arg0, 1);
    arg0->unk7C->unk10 = 0;
    arg0->unk7C->unk14 = arg0->unk7C->unk10;
}

void func_8009561C(PlayerState *arg0)
{
    s32 sp2C;
    s32 sp28;
    s32 state;

    sp2C = func_800F3ED0(arg0);
    sp28 = player_isStable(arg0);
    state = bs_getCurrentState(arg0);
    if (sp28 || func_800F40EC(arg0) || state == 0xBE || state == 0x15C || sp2C == 10) {
        func_800956B8(arg0);
        func_80095588(arg0, 1);
    }
    func_80095490(arg0);
}

void func_800956B8(PlayerState *arg0)
{
    player_getCoords(arg0, arg0->unk7C->position);
}
