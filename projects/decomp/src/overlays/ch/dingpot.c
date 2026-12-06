#include "common.h"
#include "gameflags.h"

void func_80102FDC(Actor*, f32);
s32 _subaddiedialog_entrypoint_8(Actor*, f32[3], s32, s32, s32);

extern u8 D_808004B0_chdingpot;
extern u8 D_808005C8_chdingpot;
extern ActorData D_80800500_chdingpot;
ActorData* chdingpot_entrypoint_0()
{
    return &D_80800500_chdingpot;
}
void func_8080000C_chdingpot(Actor* arg0)
{
    func_80102FDC(arg0, arg0->scale * 0.5f);
}

s32 func_80101DDC(Actor*);
s32 func_80101E14(Actor*, f32);
void func_80102424(Actor*, s32);
void func_808002B4_chdingpot(Actor*, f32*);
s32 func_80800350_chdingpot(Actor*);
void func_80800388_chdingpot(Actor*);
void func_800C3F48(u32);
void ml_vec3f_copy(f32[3], f32[3]);
void ml_translateAngleDist(f32*, f32, f32);
void func_800F4CC0(s32);
void func_800F82D4(s32, s32);
void func_800F7844(s32, f32*, f32, f32);
void inventory_addValue(s32, s32);
void _subaddieDll_entrypoint_4(Actor*, u32);
extern f32 D_80800548_chdingpot;
extern f32 D_80800568_chdingpot;

void func_80800040_chdingpot(Actor* arg0)
{
    f32 sp24[3];

    switch (arg0->unk70_10)
    {
    case 1:
        func_808002B4_chdingpot(arg0, &D_80800548_chdingpot);
        if (func_80800350_chdingpot(arg0) == 0)
        {
            func_80800388_chdingpot(arg0);
        }
        break;
    case 2:
        func_808002B4_chdingpot(arg0, &D_80800548_chdingpot);
        break;
    case 3:
        func_808002B4_chdingpot(arg0, &D_80800568_chdingpot);
        if (func_80101DDC(arg0) != 0)
        {
            func_80102424(arg0, 4);
        }
        break;
    case 4:
        if (func_80101E14(arg0, 0.596f) != 0)
        {
            func_800C3F48(0x6CBF441E);
        }
        if (func_80101E14(arg0, 0.63f) != 0)
        {
            ml_vec3f_copy(sp24, arg0->position);
            ml_translateAngleDist(sp24, arg0->rotation[1], 400.0f);
            func_800F4CC0(character_getActiveIndex());
            func_800F82D4(character_getActiveIndex(), 0);
            func_800F7844(character_getActiveIndex(), sp24, 1620.0f, -4100.0f);
            inventory_addValue(0x40, 9999);
            inventory_addValue(0x41, 9999);
            inventory_addValue(0x42, 9999);
            inventory_addValue(0x43, 9999);
            inventory_addValue(0x44, 9999);
            inventory_addValue(0x46, 9999);
            inventory_addValue(0x47, 9999);
        }
        if (func_80101DDC(arg0) != 0)
        {
            func_80102424(arg0, 1);
            _subaddieDll_entrypoint_4(arg0, 0);
        }
        break;
    default:
        return;
    }
}

void func_80102424(Actor*, s32);
void _gcdialogcamera_entrypoint_3(f32*, f32);
extern f32 D_808005A4_chdingpot;

s32 func_8080021C_chdingpot(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x2E:
        func_80102424(arg0, 1);
        break;
    case 0x52:
        _gcdialogcamera_entrypoint_3(&D_808005A4_chdingpot, arg0->scale);
        break;
    case 0xB:
        func_800F7F98(character_getActiveIndex(), 0);
        return 3;
    default:
        return 0;
    }
    return 1;
}

s32 func_80101E4C(Actor*, f32*);
s32 rand_iBounded(s32, s32);
u8 _subaddieaudioquick_entrypoint_1(Actor*, f32*);
void func_800C301C(u8, s32);
void func_800C3BDC(u8);
u8 func_800C4350(u8, f32*, s16*);
extern s32 D_808005B4_chdingpot;
extern s16 D_808005B8_chdingpot;

void func_808002B4_chdingpot(Actor* arg0, f32* arg1)
{
    s32 sp2C;

    sp2C = D_808005B4_chdingpot;
    if (func_80101E4C(arg0, arg1) != 0)
    {
        if (arg0->unk5F == 0)
        {
            arg0->unk5F = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
        }
        func_800C301C(arg0->unk5F, ((s16*)&sp2C)[rand_iBounded(0, 2)]);
        func_800C4350(arg0->unk5F, arg0->position, &D_808005B8_chdingpot);
        func_800C3BDC(arg0->unk5F);
    }
}

s32 func_80800350_chdingpot(Actor* arg0)
{
    return _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_808005C8_chdingpot, (s32)&D_808004B0_chdingpot, 5);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dingpot/func_80800388_chdingpot.s")
#else
// NONMATCHING: local f32 array spills to sp+0x2C instead of sp+0x28, and 10000.0f relocates to .rodata instead of R_808004A0
s32 flag_getValue(GameFlag);
s32 _plsu_entrypoint_3(Unk80132ED0*);
s32 character_includedInTransformMask(s32, s32);
void character_getCoords(s32, f32[3]);
f32 ml_vec3f_distance_sq(f32[3], f32[3]);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
void _subaddieDll_entrypoint_4(Actor*, u32);
void func_800F82D4(s32, s32);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
void func_800F4CEC(s32, u32);
void func_800C9C04(f32, u32, u32);
extern s32 D_808005D8_chdingpot;

void func_80800388_chdingpot(Actor* arg0)
{
    f32 sp28[3];
    s32 idx;

    if (flag_getValue(0x1AC) == 0)
    {
        return;
    }
    idx = _plsu_entrypoint_3(arg0->unk0);
    if (character_getActiveIndex() != idx)
    {
        return;
    }
    if (idx == -1)
    {
        return;
    }
    if (character_includedInTransformMask(idx, 0xB) == 0)
    {
        return;
    }
    character_getCoords(idx, sp28);
    if (ml_vec3f_distance_sq(arg0->position, sp28) < 10000.0f)
    {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808005D8_chdingpot);
        _subaddieDll_entrypoint_4(arg0, 1);
        func_80102424(arg0, 3);
        func_800F82D4(idx, 2);
        func_800F7F98(idx, 1);
        _capod_entrypoint_13(arg0->unk0, 0, 2, 0x10);
        func_800F4CEC(idx, 0x60);
        func_800C9C04(0.5f, 0x15, 0x55F0);
    }
}
#endif
