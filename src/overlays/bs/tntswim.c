#include "bs/tntswim.h"

void baphysics_set_target_horizontal_velocity(s32, f32 vel);
void baphysics_set_gravity(s32, f32);
void baphysics_set_terminal_velocity(s32, f32);
f32 bastick_getZonePosition(s32);
f32 ml_mapNormal_f(f32 value, f32 min, f32 max);
void baanim_playForDuration_loopSmooth(s32, s32 anim_id, f32 duration);
void yaw_setVelocityBounded(s32, f32 limit_degPerSec, f32 step_percent);
f32 rand_f(void);
s32 func_8009FBB0(s32, f32[3], f32);
void baanim_setDurationRange(s32, f32 min, f32 max);
void func_8008C9F0(s32, f32, f32, f32, f32);
void baphysics_set_vertical_velocity(s32, f32);
void func_8009BC5C(s32, f32);
f32 func_800A3298(s32);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);

typedef struct {
    u8 pad0[0x16C];
    f32 unk16C;
} TntSwimPlayer;

void func_80800000_bstntswim(s32 arg0) {
    f32 sp2C[3];
    s32 sp28;

    if (func_80096544(arg0)) {
        if (rand_f() > 0.5f) {
            func_80092C00(arg0, sp2C);
        } else {
            func_80092C24(arg0, sp2C);
        }
        sp28 = func_8009FBB0(arg0, sp2C, 0.0f);
        func_800BA930(sp28, -0x3C, -0x64, -0x3C, 0x3C, 0, 0x3C);
        func_800BA22C(sp28, 1);
    }
}

void func_808000B0_bstntswim(s32 arg0) {
    f32 sp1C;

    sp1C = bastick_getZonePosition(arg0);
    if (bastick_getZone(arg0) == 0) {
        baphysics_set_target_horizontal_velocity(arg0, 0.0f);
    } else {
        baphysics_set_target_horizontal_velocity(arg0, ml_mapNormal_f(sp1C, 30.0f, 200.0f));
    }
}

void func_80800114_bstntswim(arg0)
    s32 arg0;
{
    _bstnt_entrypoint_3(arg0);
    if (func_8009E6C4(arg0, 1) == 0) {
        baphysics_set_gravity(arg0, 100.0f);
        baphysics_set_terminal_velocity(arg0, 133.33f);
        func_800961AC(arg0, 3);
    }
}

void func_80800174_bstntswim(arg0)
    s32 arg0;
{
    if (func_8009E69C(arg0, 1) == 0) {
        baphysics_reset_terminal_velocity(arg0);
        baphysics_reset_gravity(arg0);
        func_800961AC(arg0, 1);
    }
    _bstnt_entrypoint_2(arg0);
}

void func_808001CC_bstntswim(s32 arg0) {
    func_8009BC34(arg0);
    func_800961AC(arg0, 1);
    _bstnt_entrypoint_2(arg0);
}

void func_80800200_bstntswim(s32 arg0) {
    f32 sp2C;

    _bstnt_entrypoint_3(arg0);
    baphysics_set_gravity(arg0, 0.0f);
    baphysics_set_terminal_velocity(arg0, -399.99f);
    func_800961AC(arg0, 3);
    func_8009BC5C(arg0, 2.0f);
    func_800A046C(arg0);
    sp2C = func_800A3298(arg0);
    baanim_playForDuration_loopSmooth(arg0, 0xE7, 6.5f);
    ((TntSwimPlayer *)arg0)->unk16C = ml_map_f(sp2C, 40.0f, 1000.0f, -300.0f, -1200.0f);
    baphysics_set_vertical_velocity(arg0, ((TntSwimPlayer *)arg0)->unk16C);
    func_8009FFD8(arg0, 1, 3, 3, 6);
}

f32 mlAbsF(f32);
f32 ml_max_f(f32, f32);
f32 baphysics_get_vertical_velocity(s32);

void func_808002D0_bstntswim(s32 arg0) {
    s32 sp4C;
    f32 sp40[3];
    s32 sp3C;

    sp4C = 0;
    player_getCoords(arg0, sp40);
    sp40[1] += 60.0f;
    sp3C = func_8009FBB0(arg0, sp40, 20.0f);
    func_800BA930(sp3C, -0x1E, -0x1E, -0x1E, 0x1E, 0x1E, 0x1E);
    func_800BA22C(sp3C, 1);
    if (((TntSwimPlayer *)arg0)->unk16C < 0.0f) {
        ((TntSwimPlayer *)arg0)->unk16C += ml_max_f(mlAbsF(((TntSwimPlayer *)arg0)->unk16C) * 0.1f, 50.0f);
        baphysics_set_vertical_velocity(arg0, ((TntSwimPlayer *)arg0)->unk16C);
    }
    if (player_isStable(arg0)) {
        sp4C = 0x10F;
    }
    if (!player_inWater(arg0)) {
        sp4C = 0x10C;
    }
    if (baphysics_get_vertical_velocity(arg0) >= 0.0f) {
        sp4C = 0x10F;
    }
    _bstnt_entrypoint_4(arg0);
    bs_setState(arg0, sp4C);
}

extern s32 D_808009B0_bstntswim[];

s32 bstntswim_entrypoint_0(s32 arg0) {
    return D_808009B0_bstntswim[arg0];
}

void func_8080042C_bstntswim(s32 arg0) {
    func_80800114_bstntswim(arg0);
    baanim_playForDuration_loopSmooth(arg0, 0xE7, 6.5f);
    func_8009FFD8(arg0, 1, 3, 3, 2);
    yaw_setVelocityBounded(arg0, 500.0f, 5.0f);
    baphysics_set_target_horizontal_velocity(arg0, 0.0f);
}

s32 anctrl_isAt(s32, f32);
void func_8009DE74(s32, s32, f32, f32);
void func_8009DEC0(s32, s32, f32, f32, s32, s32);

void func_8080049C_bstntswim(s32 arg0) {
    s32 sp2C;
    s32 sp28;

    sp2C = 0;
    sp28 = baanim_getAnimCtrlPtr(arg0);
    if (!func_8001210C(7) && (rand_f() < 0.5f)) {
        func_8009FC34(arg0, 1);
    }
    if (!func_8001210C(7) && (rand_f() < 0.5f)) {
        func_80800000_bstntswim(arg0);
    }
    if (anctrl_isAt(sp28, 0.01f)) {
        func_8009DEC0(arg0, 0x46F, 0.85f, 1.15f, 16000, 16000);
    }
    if (bastick_getZone(arg0) == 1) {
        sp2C = 0x110;
    }
    if (!player_inWater(arg0)) {
        sp2C = 0x10C;
    }
    if (_bstnt_entrypoint_8(arg0)) {
        sp2C = 0x10E;
    }
    if (player_atWaterSurface(arg0) && bakey_pressed(arg0, 8)) {
        sp2C = 0x107;
    }
    _bstnt_entrypoint_4(arg0);
    bs_setState(arg0, sp2C);
}

void func_808005FC_bstntswim()
{
    func_80800174_bstntswim();
}

extern s32 D_808009C0_bstntswim[];

s32 bstntswim_entrypoint_1(s32 arg0) {
    return D_808009C0_bstntswim[arg0];
}

void func_80800630_bstntswim(s32 arg0) {
    func_80800114_bstntswim(arg0);
    baanim_playForDuration_loopSmooth(arg0, 0xE8, 0.8f);
    func_8008CA4C(arg0, 2);
    baanim_setDurationRange(arg0, 0.3f, 1.5f);
    func_8008C9F0(arg0, 30.0f, 200.0f, 0.8f, 0.45f);
    yaw_setUpdateType(arg0, 3);
    yaw_setVelocityBounded(arg0, 500.0f, 5.0f);
    func_8009D2D8(arg0, 1);
    baphysics_set_type(arg0, 2);
}

void func_808006E4_bstntswim(s32 arg0) {
    s32 sp24;
    s32 sp20;

    sp24 = 0;
    sp20 = baanim_getAnimCtrlPtr(arg0);
    if (anctrl_isAt(sp20, 0.38f)) {
        func_8009FD24(arg0, 1);
    }
    if (anctrl_isAt(sp20, 0.88f)) {
        func_8009FD24(arg0, 0);
    }
    if (anctrl_isAt(sp20, 0.2f)) {
        func_8009DE74(arg0, 0x40C, 0.9f, 1.1f);
    }
    if (anctrl_isAt(sp20, 0.7f)) {
        func_8009DE74(arg0, 0x40C, 0.9f, 1.1f);
    }
    func_808000B0_bstntswim(arg0);
    if (bastick_getZone(arg0) == 0) {
        sp24 = 0x10F;
    }
    if (!player_inWater(arg0)) {
        sp24 = 0x10C;
    }
    if (_bstnt_entrypoint_8(arg0)) {
        sp24 = 0x10E;
    }
    if (player_atWaterSurface(arg0) && bakey_pressed(arg0, 8)) {
        sp24 = 0x107;
    }
    _bstnt_entrypoint_4(arg0);
    bs_setState(arg0, sp24);
}

void func_80800830_bstntswim()
{
    func_80800174_bstntswim();
}

extern s32 D_808009D0_bstntswim[];

s32 bstntswim_entrypoint_2(s32 arg0) {
    return D_808009D0_bstntswim[arg0];
}

void func_80800864_bstntswim(s32 arg0)
{
    _bsrest_entrypoint_14();
    func_80800174_bstntswim(arg0);
}

void func_8080088C_bstntswim(s32 arg0)
{
    func_80800114_bstntswim();
    _bsrest_entrypoint_16(arg0);
}

void func_808008B4_bstntswim(s32 arg0) {
    s32 sp1C;

    sp1C = 0;
    if (_bsrest_entrypoint_20(arg0)) {
        sp1C = 0x10F;
    }
    _bstnt_entrypoint_4(arg0);
    bs_setState(arg0, sp1C);
}

extern s32 D_808009E0_bstntswim[];

s32 bstntswim_entrypoint_3(s32 arg0) {
    return D_808009E0_bstntswim[arg0];
}

void func_8080090C_bstntswim(s32 arg0)
{
    func_80800114_bstntswim();
    _bsdrone_entrypoint_0(arg0);
}

void func_80800934_bstntswim(s32 arg0)
{
    _bsdrone_entrypoint_1();
    _bstnt_entrypoint_4(arg0);
}

void func_8080095C_bstntswim(s32 arg0)
{
    _bsdrone_entrypoint_2();
    func_80800174_bstntswim(arg0);
}

extern s32 D_808009F0_bstntswim[];

s32 bstntswim_entrypoint_4(s32 arg0) {
    return D_808009F0_bstntswim[arg0];
}
