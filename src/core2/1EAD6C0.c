#include "core2/1EAD6C0.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} CheatFlags;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_8011B620;

extern CheatFlags D_8011B5B8[];
extern CheatFlags D_8011B5C0[];
extern CheatFlags D_8011B608[];
extern Struct_8011B620 D_8011B620[];

void func_800D192C(s32, s32);
void func_800D1960(s32, s32, s32);
s32 func_800D1ACC(s32);
s32 func_800D41D8(s32);

s32 func_800D3DD0(s32 arg0)
{
    if (D_8011B5B8[arg0].unk0) {
        return flag_getValue(D_8011B5B8[arg0].unk0);
    }
    return 0;
}

s32 func_800D3E14(s32 arg0)
{
    return flag_getValue(D_8011B5B8[arg0].unk2);
}

s32 cheat_isActive(u32 arg0)
{
    return flag_getValue(D_8011B5B8[arg0].unk4);
}

s32 func_800D3E6C(s32 arg0)
{
    if (func_800D3E14(arg0)) {
        return 0;
    }
    if (D_8011B5B8[arg0].unk0) {
        return flag_getValue(D_8011B5B8[arg0].unk0);
    }
    return 1;
}

s32 func_800D3EC8(s32 arg0)
{
    if (func_800D3E14(arg0)) {
        return 0;
    }
    return 1;
}

void func_800D3EF4(s32 arg0)
{
    if (D_8011B5B8[arg0].unk0) {
        flag_setValueTrue(D_8011B5B8[arg0].unk0);
    }
}

void func_800D3F2C(s32 arg0)
{
    flag_setValueTrue(D_8011B5B8[arg0].unk2);
}

void func_800D3F58(s32 arg0, s32 arg1)
{
    flag_setValue(D_8011B5C0[arg0 - 1].unk4, arg1);
    if ((D_8011B608 == &D_8011B5C0[arg0]) && arg1) {
        character_affectCurrentHealth(character_getActiveIndex(), 999);
    }
}

u16 func_800D3FC0(s32 arg0)
{
    return D_8011B5B8[arg0].unk6;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAD6C0/func_800D3FD4.s")

s32 func_800D41D8(s32 arg0)
{
    s32 i;

    for (i = 0; i < 7; i++) {
        if (arg0 == D_8011B620[i].unk0) {
            return D_8011B620[i].unk2;
        }
    }
    return 0x3C;
}

void func_800D4298(s32 arg0, s32 arg1)
{
    s32 id;

    id = func_800D41D8(arg0);
    if ((id != 0x3C) && !ability_getValue(id)) {
        arg1 = 0;
    }
    func_800D192C(arg0, arg1);
}

void func_800D42E8(s32 arg0, s32 arg1)
{
    s32 id;

    id = func_800D41D8(arg0);
    if ((id != 0x3C) && !ability_getValue(id)) {
        arg1 = 0;
    }
    func_800D1960(arg0, -2, arg1);
}

void func_800D433C(s32 arg0, s32 arg1)
{
    s32 id;

    id = func_800D41D8(arg0);
    if ((id != 0x3C) && !ability_getValue(id)) {
        arg1 = 0;
    }
    func_800D1960(arg0, func_800D1ACC(arg0), arg1);
}

void func_800D4398(s32 arg0, s32 arg1)
{
    s32 id;

    id = func_800D41D8(arg0);
    if ((id != 0x3C) && !ability_getValue(id)) {
        arg1 = 0;
    }
    func_800D1960(arg0, func_800D1ACC(arg0) * 2, arg1);
}
