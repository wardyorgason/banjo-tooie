#include "bs/tntswim.h"

void baphysics_set_target_horizontal_velocity(s32, f32 vel);
void baphysics_set_gravity(s32, f32);
void baphysics_set_terminal_velocity(s32, f32);
f32 bastick_getZonePosition(s32);
f32 ml_mapNormal_f(f32 value, f32 min, f32 max);
void baanim_playForDuration_loopSmooth(s32, s32 anim_id, f32 duration);
void yaw_setVelocityBounded(s32, f32 limit_degPerSec, f32 step_percent);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/tntswim/func_80800000_bstntswim.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/tntswim/func_80800200_bstntswim.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/tntswim/func_808002D0_bstntswim.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/tntswim/func_8080049C_bstntswim.s")

void func_808005FC_bstntswim()
{
    func_80800174_bstntswim();
}

extern s32 D_808009C0_bstntswim[];

s32 bstntswim_entrypoint_1(s32 arg0) {
    return D_808009C0_bstntswim[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/tntswim/func_80800630_bstntswim.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/tntswim/func_808006E4_bstntswim.s")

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
