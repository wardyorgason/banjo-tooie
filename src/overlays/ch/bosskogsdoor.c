#include "common.h"

void ml_vec3f_assign_value(f32[3], f32, f32, f32);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
f32 time_getDelta(void);
s32 func_80101DDC(Actor*);
s32 func_80101E14(Actor*, f32);
f32 func_80101F24(Actor *);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);

void func_80800000_chbosskogsdoor(Actor *arg0)
{
    if (flag_getValue(0x1B8)) {
        arg0->unk58 = arg0->unk74_7 / 10.0f;
        func_80101FDC(arg0, 9);
    } else {
        arg0->unk58 = 0.0f;
    }
    ((f32 *)arg0->actorData)[7] = arg0->position[1];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bosskogsdoor/func_80800090_chbosskogsdoor.s")

s32 func_80800458_chbosskogsdoor(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x49) {
        if (arg2 == 0x40) {
            _capod_entrypoint_13(arg0->unk0, 0, 1, 0x930);
            func_80101FDC(arg0, 2);
            ml_vec3f_assign_value((f32 *)arg0->actorData, -7472.0f, 2405.0f, -1240.0f);
            ((f32 *)arg0->actorData)[5] = 5.0f;
            return 1;
        }
        return 0;
    }
    return 0;
}

extern ActorData D_80800918_chbosskogsdoor;
ActorData* chbosskogsdoor_entrypoint_0()
{
    return &D_80800918_chbosskogsdoor;
}
void func_808004F4_chbosskogsdoor(Actor *arg0)
{
    if (flag_getValue(0x1B8)) {
        func_80102424(arg0, 4);
        arg0->unk74_30 = 1;
    } else {
        func_80102424(arg0, 1);
    }
}

extern s32 D_808008B0_chbosskogsdoor[];
extern s32 D_80800988_chbosskogsdoor[];
extern s32 D_80800994_chbosskogsdoor[];
extern s32 D_808009A0_chbosskogsdoor[];
extern s32 D_808009B0_chbosskogsdoor[];

void func_80800544_chbosskogsdoor(Actor *arg0)
{
    f32 sp34[3];

    switch (arg0->unk70_10) {
    case 1:
        if (arg0->unk64_20) {
            func_80102424(arg0, 2);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800994_chbosskogsdoor);
            ((f32 *)arg0->actorData)[4] = 0.0f;
        } else {
            func_80103110(arg0, 0);
        }
        break;
    case 2:
        if (func_80101E14(arg0, 0.35f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800988_chbosskogsdoor);
        } else if (func_80101E14(arg0, 0.4f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808009A0_chbosskogsdoor);
            func_800BBCB8(arg0->position, NULL, arg0->scale, 4, D_808009B0_chbosskogsdoor);
        }
        if (func_80101F24(arg0) > 0.4f) {
            ml_vec3f_assign_value(sp34, -247.0f, ((f32 *)arg0->actorData)[4] + 150.0f, 1720.0f);
            ((f32 *)arg0->actorData)[4] += 1200.0f * time_getDelta();
            func_800BBCB8(sp34, sp34, 1.0f, 2, D_808008B0_chbosskogsdoor);
        }
        if (func_80101DDC(arg0)) {
            arg0->unk58 = 2.0f;
            func_80102424(arg0, 3);
        }
        break;
    case 3:
        break;
    case 4:
        break;
    }
}

s32 func_80800714_chbosskogsdoor(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x91:
        if (character_includedInTransformMask(character_getActiveIndex(), 0x40)) {
            if (flag_getValue(0xA06) && arg0->unk70_10 == 1) {
                arg0->unk64_20 = 1;
                func_80103110(arg0, 1);
                _capod_entrypoint_13(arg0->unk0, 0, 0x18, 0x810);
                return 1;
            }
        } else if (!arg0->unk74_30) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1354, 6, arg0->position, 0);
            arg0->unk74_30 = 1;
        }
        return 1;
    case 0x95:
        func_80102424(arg0, arg0->unk70_10);
        func_80102204(arg0);
        return 1;
    case 0xB:
        if (arg2 == 0x18) {
            _capod_entrypoint_14();
            func_80102424(arg0, 4);
            _glcutDll_entrypoint_6(0x10F, 0x40);
            return 4;
        }
        return 3;
    }
    return 0;
}

extern ActorData D_808009EC_chbosskogsdoor;
ActorData* chbosskogsdoor_entrypoint_1()
{
    return &D_808009EC_chbosskogsdoor;
}
