#include "bs/taxi.h"
#include "ba/anim.h"
#include "ba/backpack.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/move/hover.h"
#include "ba/packctrl.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "core2/1E72EA0.h"
#include "core2/1E75710.h"
#include "core2/1E75920.h"
#include "core2/1E76CC0.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1E79FD0.h"
#include "core2/1ECA640.h"
#include "core2/1EC8070.h"

void _bapackctrl_entrypoint_4(PlayerState* self, s32 arg1);
void func_800CB698(s32, s32);
void _subaddietaxi_entrypoint_7(s32);
void _subaddietaxi_entrypoint_8(s32, f32*, f32, f32, s32);
void func_8009DC98(PlayerState*, s32, f32, f32);
void func_800CB598(s32 arg0, f32* arg1, f32 arg2);
void func_800909CC(PlayerState* self);

s32 func_80800064_bstaxi(PlayerState* self, s32 arg1);
void func_80800420_bstaxi(PlayerState* self);
void func_80800524_bstaxi(PlayerState* self);
void func_808005F0_bstaxi(PlayerState* self);
void func_808006F4_bstaxi(PlayerState* self);
void func_80800A18_bstaxi(PlayerState* self, s32 arg1);
void func_80801600_bstaxi(PlayerState* self, s32 arg1);
void bstaxi_entrypoint_0(PlayerState* self);
void bstaxi_entrypoint_1(PlayerState* self);
void bstaxi_entrypoint_3(PlayerState* self);
void bstaxi_entrypoint_4(PlayerState* self);
void bstaxi_entrypoint_8(PlayerState* self);
void bstaxi_entrypoint_9(PlayerState* self);
void bstaxi_entrypoint_13(PlayerState* self);
void bstaxi_entrypoint_15(PlayerState* self);
void bstaxi_entrypoint_16(PlayerState* self);
void bstaxi_entrypoint_20(PlayerState* self);
void bstaxi_entrypoint_21(PlayerState* self);
void bstaxi_entrypoint_25(PlayerState* self);
void bstaxi_entrypoint_28(PlayerState* self);
void bstaxi_entrypoint_33(PlayerState* self);
void bstaxi_entrypoint_34(PlayerState* self);
void func_800CB5D4(s32 arg0, f32* arg1, f32 arg2);

extern s32 D_808020D0_bstaxi;
extern s32 D_808020F0_bstaxi;
extern s32 D_80802110_bstaxi;
extern s32 D_80802140_bstaxi;

void func_80800000_bstaxi(PlayerState* self)
{
    f32 sp1C = bastick_getZonePosition(self);

    if (!bastick_getZone(self)) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
    } else {
        baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp1C, 30.0f, 200.0f));
    }
}

s32 func_80800064_bstaxi(PlayerState* self, s32 anim_id)
{
    if (bakey_released(self, 1)) {
        anim_id = 0x127;
    }
    if (bakey_pressed(self, 9)) {
        anim_id = 0x124;
    }
    if (bakey_pressed(self, 8)) {
        anim_id = 0x126;
    }
    return anim_id;
}

void bstaxi_entrypoint_0(PlayerState* self)
{
    if (func_8009E74C(self, 0xE) == 0) {
        func_800A0CD0(self, 1);
        _babackpack_set_state(self, 1);
        func_8009BF5C(self, 0.0f);
        baroll_setIdeal(self, 0.0f);
        bastick_popZone(self);
        func_8009E474(self);
    }
}

void bstaxi_entrypoint_1(PlayerState* self)
{
    if (func_8009E77C(self, 0xE) == 0) {
        bastick_pushZone(self);
        bastick_setZoneMax(self, 0, 0.12f);
        bastick_setZoneMax(self, 1, 1.0f);
        func_8009E4AC(self);
    }
}

void bstaxi_entrypoint_2(PlayerState* self)
{
    self->unk160.word = 0;
    bstaxi_entrypoint_0(self);
}

void bstaxi_entrypoint_3(PlayerState* self)
{
    bstaxi_entrypoint_1(self);
    baanim_playForDuration_onceSmooth(self, 0x129, 5.0f);
    func_8009FFD8(self, 1, 1, 3, 2);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bainput_enable(self, 0, 0);
}

void bstaxi_entrypoint_4(PlayerState* self)
{
    s32 ret;
    f32 sp28[3];
    s32 sp24;

    ret = 0;
    bainput_enable(self, 0, 1);
    func_8009D3A8(self, 0);
    if (baanim_isAt(self, 0.0161f)) {
        _babackpack_set_state(self, 3);
        func_800A0CD0(self, 0);
    }
    if (baanim_isAt(self, 0.33f)) {
        func_8009D454(self, 0, &D_808020D0_bstaxi);
    }
    if (baanim_isAt(self, 0.435f)) {
        func_8009D454(self, 0, &D_808020F0_bstaxi);
    }
    if (baanim_isAt(self, 0.545f)) {
        func_8009D454(self, 0, &D_80802110_bstaxi);
    }
    if (baanim_isAt(self, 0.5662f)) {
        _babackpack_entrypoint_6(self, sp28, 0);
        sp24 = _bapackctrl_entrypoint_1(self);
        _bapackctrl_entrypoint_4(self, 0);
        func_8009DB04(self, 0x5C2, 1.8f, 0x7FFF);
        func_800CB598(sp24, sp28, yaw_get(self));
    }
    if (baanim_isAt(self, 0.8153f)) {
        _babackpack_set_state(self, 1);
        func_800A0CD0(self, 1);
    }
    if (baanim_isStopped(self)) {
        ret = 1;
    }
    if (baanim_getTimer(self) > 0.8153f) {
        if (bastick_getZone(self) > 0) {
            ret = 2;
        }
    }
    bs_setState(self, ret);
}

extern s32 D_80802130_bstaxi[];

s32 bstaxi_entrypoint_5(s32 arg0)
{
    return D_80802130_bstaxi[arg0];
}

void func_80800420_bstaxi(PlayerState* self)
{
    f32 coords[3];
    s32 pc;

    player_getCoords(self, coords);
    coords[1] += 50.0f;
    pc = _bapackctrl_entrypoint_1(self);
    _bapackctrl_entrypoint_4(self, 0);
    func_8009DB04(self, 0x5C2, 1.8f, 0x7FFF);
    func_800CB598(pc, coords, yaw_get(self));
}

void func_808004A8_bstaxi(PlayerState* self)
{
    switch (func_8009E6EC(self)) {
    case 31:
    case 32:
    case 33:
    case 36:
    case 45:
    case 46:
    case 69:
    case 78:
    case 81:
    case 82:
    case 89:
    case 90:
    case 91:
    case 92:
        func_80800420_bstaxi(self);
        func_80099B94(self);
        break;
    case 21:
    case 28:
    case 29:
    case 30:
    case 37:
    case 67:
        func_80800420_bstaxi(self);
        func_80099B94(self);
        break;
    default:
        func_80099B94(self);
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/func_80800524_bstaxi.s")
#else
// NONMATCHING: vector/angle/dist stack slots placed differently (same instructions otherwise)
void func_80800524_bstaxi(PlayerState* self)
{
    f32 sp20[3];
    f32 dist;
    f32 angle;

    dist = bastick_distance(self);
    if (dist == 0.0f) {
        _bamovehover_entrypoint_4(self, 0);
    } else {
        angle = bastick_getAngleRelativeToBanjo(self);
        ml_vec3f_getVecFromYaw(sp20, angle, ml_map_f(dist, 0.0f, 1.0f, 0.0f, 400.0f));
        _bamovehover_entrypoint_4(self, sp20);
    }
}
#endif

void func_808005B8_bstaxi(PlayerState* self)
{
    baroll_setIdeal(self, 0.0f);
    func_8009BF5C(self, 0.0f);
    bstaxi_entrypoint_0(self);
}

void func_808005F0_bstaxi(PlayerState* self)
{
    AnimCtrl* anim;
    f32 coords[3];
    f32 y;

    bstaxi_entrypoint_1(self);
    _batimer_set(self, 0, self->unk16C);
    anim = baanim_getAnimCtrlPtr(self);
    anctrl_reset(anim);
    anctrl_setIndex(anim, 0x24A);
    anctrl_setDuration(anim, 3.0f);
    func_8008B1C8(anim, 0.6f);
    anctrl_setPlaybackType(anim, 2);
    anctrl_start(anim);
    func_8009FFD8(self, 1, 3, 1, 0x13);
    yaw_setVelocityBounded(self, 300.0f, 3.5f);
    player_getCoords(self, coords);
    y = player_getGroundHeight(self) + 200.0f;
    if (y < coords[1]) {
        y = coords[1] + 200.0f;
    }
    coords[1] = y;
    _bamovehover_entrypoint_3(self, coords);
}

void func_808006F4_bstaxi(PlayerState* self)
{
    s32 ret;
    s32 flag;
    s32 handle;
    f32 coords[3];

    ret = 0;
    flag = 0;
    _batimer_decrement(self, 0);
    func_800D2498(0x100, (s32)_batimer_get(self, 0), 0);
    func_80800524_bstaxi(self);
    if (func_8001210C(1)) {
        handle = func_800B5BE4(0x1C);
        player_getCoords_Dupe(self, coords);
        func_800BABB8(handle, coords, coords, 1.0f, &D_80802140_bstaxi);
        func_800BA22C(handle, 1);
    }
    if (_batimer_isZero(self, 0)) {
        flag = 1;
        ret = 0x2F;
    } else if (bakey_pressed(self, 9)) {
        flag = 1;
        ret = 0x2F;
    }
    if (flag) {
        func_80800420_bstaxi(self);
    }
    bs_setState(self, ret);
}

extern s32 D_80802188_bstaxi[];

s32 bstaxi_entrypoint_6(s32 arg0)
{
    return D_80802188_bstaxi[arg0];
}

void bstaxi_entrypoint_7(PlayerState* self)
{
    bstaxi_entrypoint_0(self);
}

void bstaxi_entrypoint_8(PlayerState* self)
{
    bstaxi_entrypoint_1(self);
    baanim_playForDuration_onceSmooth(self, 0xF3, 1.1f);
    func_8009FFD8(self, 1, 1, 3, 2);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bainput_enable(self, 0, 0);
}

void bstaxi_entrypoint_9(PlayerState* self)
{
    s32 ret;
    f32 timer;

    ret = 0;
    bainput_enable(self, 0, 1);
    if (baanim_isAt(self, 0.3f)) {
        func_8009DEC0(self, 0x588, 0.95f, 1.05f, 0x4E20, 0x55F0);
    }
    func_8009D3A8(self, 0);
    if (baanim_isAt(self, 0.084f)) {
        _babackpack_set_state(self, 3);
        func_800A0CD0(self, 0);
    }
    if (baanim_isStopped(self)) {
        ret = 0x125;
    }
    timer = baanim_getTimer(self);
    if (timer > 0.6723f) {
        if (bastick_getZone(self) > 0) {
            ret = 0x123;
        }
        if (bakey_released(self, 1)) {
            ret = 0x127;
        }
    }
    if (timer > 0.2f) {
        if (bakey_pressed(self, 9)) {
            ret = 0x124;
        }
    }
    bs_setState(self, ret);
}

extern s32 D_80802198_bstaxi[];

s32 bstaxi_entrypoint_10(s32 arg0)
{
    return D_80802198_bstaxi[arg0];
}

void func_80800A18_bstaxi(PlayerState* self, s32 arg1)
{
    switch (arg1) {
    case 0:
        if (self->unk15C.bytes[0] == 3) {
            _bapackctrl_entrypoint_5(self, 2);
        }
        break;
    case 1:
        self->unk15C.bytes[1] = 0;
        baanim_playForDuration_onceSmooth(self, 0x121, 1.1f);
        bainput_enable(self, 0, 0);
        break;
    case 2:
        baanim_playForDuration_loopSmooth(self, 0x12B, 4.5f);
        break;
    case 3:
        baanim_playForDuration_onceSmooth(self, 0x12D, 2.8f);
        break;
    case 4:
        baanim_playForDuration_onceSmooth(self, 0x12C, 1.4f);
        break;
    }
    self->unk15C.bytes[0] = arg1;
}

void bstaxi_entrypoint_11(PlayerState* self)
{
    func_80800A18_bstaxi(self,0);
    bstaxi_entrypoint_0(self);
}

void bstaxi_entrypoint_12(PlayerState* self)
{
    bstaxi_entrypoint_1(self);
    func_8009FFD8(self, 1, 1, 3, 2);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    func_80800A18_bstaxi(self, 1);
}

void bstaxi_entrypoint_13(PlayerState* self)
{
    s32 ret;
    f32 timer;
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    s32 handle;

    ret = 0;
    timer = baanim_getTimer(self);
    func_8009D3A8(self, 0);
    switch (self->unk15C.bytes[0]) {
    case 1:
        bainput_enable(self, 0, 1);
        if (baanim_isAt(self, 0.084f)) {
            _babackpack_set_state(self, 3);
            func_800A0CD0(self, 0);
        }
        if (bakey_pressed(self, 9)) {
            self->unk15C.bytes[1] = 1;
        }
        if ((timer > 0.3883f && self->unk15C.bytes[1]) || baanim_isStopped(self)) {
            func_80800A18_bstaxi(self, 2);
        }
        break;
    case 2:
        if (bakey_pressed(self, 9) || self->unk15C.bytes[1]) {
            self->unk15C.bytes[1] = 0;
            player_getCoords(self, sp4C);
            ml_translateAngleDist(sp4C, yaw_get(self), 45.0f);
            sp4C[1] += 80.0f;
            if (func_800C6C94(sp4C, 40.0f, sp40, 0x420020)) {
                func_800FC6B0(0xF);
            } else {
                func_80800A18_bstaxi(self, 3);
            }
        }
        if (bakey_released(self, 1)) {
            func_80800A18_bstaxi(self, 4);
        }
        break;
    case 3:
        if (baanim_isAt(self, 0.16f)) {
            _babackpack_entrypoint_6(self, sp34, 0);
            handle = _bapackctrl_entrypoint_1(self);
            _bapackctrl_entrypoint_4(self, 0);
            func_8009DEC0(self, 0x53C, 0.95f, 1.05f, 0x6978, 0x6D60);
            func_800CB5D4(handle, sp34, yaw_get(self));
        }
        if (baanim_isAt(self, 0.6511f)) {
            _babackpack_set_state(self, 1);
            func_800A0CD0(self, 1);
        }
        if (timer > 0.6511f) {
            ret = 0x20;
        }
        break;
    case 4:
        if (baanim_isAt(self, 0.48f)) {
            func_8009DEC0(self, 0x584, 0.95f, 1.05f, 0x55F0, 0x55F0);
        }
        if (baanim_isAt(self, 0.5053f)) {
            _babackpack_set_state(self, 1);
            func_800A0CD0(self, 1);
        }
        if (timer > 0.5053f) {
            ret = 0x20;
        }
        break;
    }
    bs_setState(self, ret);
}

extern s32 D_808021A8_bstaxi[];

s32 bstaxi_entrypoint_14(s32 arg0)
{
    return D_808021A8_bstaxi[arg0];
}

void bstaxi_entrypoint_15(PlayerState* self)
{
    AnimCtrl* anim;

    bstaxi_entrypoint_1(self);
    anim = baanim_getAnimCtrlPtr(self);
    anctrl_reset(anim);
    anctrl_setSmoothTransition(anim, 0);
    anctrl_setIndex(anim, 0x125);
    anctrl_setStart(anim, 0.1522f);
    anctrl_setSubrange(anim, 0.0f, 0.3824f);
    anctrl_setDuration(anim, 1.0f);
    anctrl_setPlaybackType(anim, 1);
    anctrl_start(anim);
    func_8009FFD8(self, 1, 1, 3, 6);
    if (bastick_distance(self) != 0.0f) {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    func_80800000_bstaxi(self);
    baphysics_set_horizontal_velocity(self, yaw_getIdeal(self), baphysics_get_target_horizontal_velocity(self));
    baphysics_set_vertical_velocity(self, 500.0f);
    baphysics_set_gravity(self, -1900.0f);
    func_8009D7A4(self, 0.91f, 1.09f);
    self->unk15C.bytes[0] = 0;
}

void bstaxi_entrypoint_16(PlayerState* self)
{
    s32 ret;
    AnimCtrl* anim;
    f32 sp2C[3];

    ret = 0;
    anim = baanim_getAnimCtrlPtr(self);
    func_80800000_bstaxi(self);
    func_8009BB24(self, sp2C);
    if (bakey_released(self, 8) && 0.0f < sp2C[1]) {
        baphysics_reset_gravity(self);
    }
    switch (self->unk15C.bytes[0]) {
    case 0:
        if (func_8008DF8C(self, 0x82)) {
            baanim_setEndAndDuration(self, 1.0f, 0.7f);
            self->unk15C.bytes[0] = 2;
        } else if (anctrl_isStopped(anim)) {
            baanim_setEndAndDuration(self, 0.472f, 3.0f);
            self->unk15C.bytes[0] = 1;
        }
        break;
    case 1:
        if (func_8008DF8C(self, 0x82)) {
            baanim_setEndAndDuration(self, 1.0f, 0.5f + 0.5f);
            self->unk15C.bytes[0] = 2;
        }
        break;
    case 2:
        func_8009D3A8(self, 0);
        if (player_isStable(self)) {
            func_8009FE58(self);
            baanim_setEndAndDuration(self, 0.5f + 0.5f, 1.0f);
            self->unk15C.bytes[0] = 3;
        }
        break;
    case 3:
        baphysics_set_target_horizontal_velocity(self, baphysics_get_horizontal_velocity(self) * 0.25f);
        func_8009D2D8(self, 3);
        func_8009D3A8(self, 0);
        if (baphysics_get_horizontal_velocity(self) > 0.0f) {
            ret = 0x123;
        } else if (anctrl_isStopped(anim)) {
            ret = 0x125;
        }
        if (bakey_pressed(self, 9)) {
            ret = 0x124;
        }
        break;
    }
    if (baphysics_get_vertical_velocity(self) < 0.0f && player_inWater(self)) {
        ret = 0x4C;
    }
    if (player_isStable(self) && bakey_pressed(self, 8)) {
        ret = 0x126;
    }
    if (func_8008E148(self)) {
        ret = 1;
    }
    if (func_8008E260(self)) {
        ret = 0x3D;
    }
    bs_setState(self, ret);
}

void bstaxi_entrypoint_17(PlayerState* self)
{
    baphysics_reset_gravity(self);
    func_8009BF5C(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    bstaxi_entrypoint_0(self);
}

extern s32 D_808021B8_bstaxi[];

s32 bstaxi_entrypoint_18(s32 arg0)
{
    return D_808021B8_bstaxi[arg0];
}

void bstaxi_entrypoint_19(PlayerState* self)
{
    bstaxi_entrypoint_0(self);
}

void bstaxi_entrypoint_20(PlayerState* self)
{
    bstaxi_entrypoint_1(self);
    baanim_playForDuration_loopSmooth(self, 0xF4, 1.0f);
    func_8009FFD8(self, 2, 1, 1, 2);
    baanim_setDurationRange(self, 0.3f, 1.5f);
    func_8008C9F0(self, 30.0f, 200.0f, 1.1f, 0.5299999714f);
    func_8008CA30(self, 1.0f);
}

void bstaxi_entrypoint_21(PlayerState* self)
{
    s32 state;

    state = 0;
    func_8009D3A8(self, 0);
    func_800A2CE8(self, 0.1f, 4);
    func_800A2CE8(self, 0.6f, 3);
    func_80800000_bstaxi(self);
    if (bastick_getZone(self) == 0) {
        state = 0x125;
    }
    state = func_80800064_bstaxi(self, state);
    if (func_8008E148(self)) {
        state = 1;
    }
    if (func_8008E260(self)) {
        state = 0x3D;
    }
    if (player_inWater(self)) {
        state = 0x4C;
    }
    bs_setState(self, func_800A02DC(self, state));
}

extern s32 D_808021C8_bstaxi[];

s32 bstaxi_entrypoint_22(s32 arg0)
{
    return D_808021C8_bstaxi[arg0];
}

void bstaxi_entrypoint_23(PlayerState* self)
{
    bstaxi_entrypoint_0(self);
}

void bstaxi_entrypoint_24(PlayerState* self)
{
    bstaxi_entrypoint_1(self);
    baanim_playForDuration_onceSmooth(self, 0x128, 1.4f);
    func_8009FFD8(self, 1, 1, 3, 2);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
}

void bstaxi_entrypoint_25(PlayerState* self)
{
    s32 ret;

    ret = 0;
    func_8009D3A8(self, 0);
    if (baanim_isAt(self, 0.5053f)) {
        _babackpack_set_state(self, 1);
        func_800A0CD0(self, 1);
    }
    if (baanim_isAt(self, 0.48f)) {
        func_8009DEC0(self, 0x584, 0.95f, 1.05f, 0x55F0, 0x55F0);
    }
    if (baanim_getTimer(self) > 0.5053f) {
        ret = 0x20;
    }
    bs_setState(self, ret);
}

extern s32 D_808021D8_bstaxi[];

s32 bstaxi_entrypoint_26(s32 arg0)
{
    return D_808021D8_bstaxi[arg0];
}

void func_80801600_bstaxi(PlayerState* self, s32 arg1)
{
    f32 sp2C[3];

    switch (arg1) {
    case 0:
        if (func_8008E0C8(self)) {
            _bapackctrl_entrypoint_5(self, 1);
        }
        baflag_clear(self, 0x33);
        func_8009E55C(self, 2, 0.0f);
        if (self->unk160.object != NULL) {
            func_800FFA88(self->unk160.object);
            self->unk160.word = 0;
        }
        break;
    case 1:
        self->unk160.word = 0;
        self->unk16C = 0.0f;
        func_8009E55C(self, 2, 50.0f);
        func_8009E4E0(self, 2, (void (*)(PlayerState*, s32, s32))_babackpack_entrypoint_6);
        break;
    case 2:
        _bapackctrl_entrypoint_4(self, self->unk164.bytes[0]);
        baflag_clear(self, 0x33);
        _batimer_set(self, 0, 0.5f);
        player_getCoords(self, sp2C);
        _subaddietaxi_entrypoint_7(self->unk160.word);
        break;
    case 3:
        func_8009DBB0(self, 0x5AD, 0.9f, 1.1f, 0x3E80);
        break;
    case 4:
        func_800CB698(self->unk164.bytes[0], 2);
        func_800FFA88(self->unk160.object);
        self->unk160.word = 0;
        break;
    case 5:
        baanim_playForDuration_onceSmooth(self, 0x126, 2.5f);
        break;
    }
    self->unk15C.bytes[0] = arg1;
}

void bstaxi_entrypoint_27(PlayerState* self)
{
    func_80801600_bstaxi(self,0);
    bstaxi_entrypoint_0(self);
}

void bstaxi_entrypoint_28(PlayerState* self)
{
    bstaxi_entrypoint_1(self);
    baanim_playForDuration_onceSmooth(self, 0xF5, 0.7f);
    func_8009FFD8(self, 1, 1, 3, 2);
    self->unk15C.bytes[0] = 0;
    func_80801600_bstaxi(self, 1);
}

void bstaxi_entrypoint_29(PlayerState* self)
{
    switch (func_8009E6EC(self)) {
    case 31:
    case 32:
    case 33:
    case 36:
    case 45:
    case 46:
    case 69:
    case 78:
    case 81:
    case 82:
    case 89:
    case 90:
    case 91:
    case 92:
        if (0.0f < self->unk16C) {
            func_808004A8_bstaxi(self);
        } else if (self->unk160.word == 0) {
            func_80099B94(self);
        }
        break;
    case 21:
    case 28:
    case 29:
    case 30:
    case 37:
    case 67:
        if (0.0f < self->unk16C) {
            func_808004A8_bstaxi(self);
        }
        break;
    case 72:
        if (self->unk160.word != 0) {
            func_8009E830(self, 1);
        } else {
            self->unk160.object = func_80099A4C(self);
            self->unk164.bytes[0] = func_80099A58(self);
            func_80801600_bstaxi(self, 2);
            func_8009E830(self, 2);
        }
        break;
    case 110:
        self->unk16C = func_80099A34(self);
        func_8009E830(self, 2);
        break;
    default:
        func_80099B94(self);
        break;
    }
}

void bstaxi_entrypoint_30(PlayerState* self)
{
    s32 ret;
    f32 sp38[3];
    f32 sp34;
    f32 sp30;

    ret = 0;
    func_8009D3A8(self, 0);
    switch (self->unk15C.bytes[0]) {
    case 1:
        func_80800000_bstaxi(self);
        if (baflag_isTrue(self, 0x33)) {
            baflag_clear(self, 0x33);
        }
        if (baanim_isAt(self, 0.2f)) {
            baflag_set(self, 0x33);
        }
        if (baanim_isAt(self, 0.35f)) {
            func_80801600_bstaxi(self, 3);
        }
        break;
    case 2:
        if (baanim_isAt(self, 0.44f)) {
            func_8009DC98(self, 0x5AC, 0.95f, 1.05f);
        }
        if (baanim_isAt(self, 0.64f)) {
            baphysics_set_target_horizontal_velocity(self, 0.0f);
        }
        _babackpack_entrypoint_6(self, sp38, 0);
        sp30 = ml_map_f(_batimer_get(self, 0), 0.0f, 0.5f, 0.0f, 1.0f);
        sp34 = ml_map_f(_batimer_get(self, 0), 0.1999999881f, 0.5f, 0.0f, 1.0f);
        _subaddietaxi_entrypoint_8(self->unk160.word, sp38, sp34, sp30, _bapackctrl_entrypoint_1(self));
        if (_batimer_decrement(self, 0)) {
            func_80801600_bstaxi(self, 4);
        }
        break;
    case 3:
        if (baanim_isAt(self, 0.64f)) {
            baphysics_set_target_horizontal_velocity(self, 0.0f);
        }
        if (baanim_isStopped(self)) {
            ret = 0x125;
        }
        break;
    case 4:
        if (baanim_isStopped(self)) {
            func_80801600_bstaxi(self, 5);
        }
        break;
    case 5:
        if (baanim_isAt(self, 0.1f)) {
            func_8009DF18(self, 0x5AF, 1.0f, 0x6D60);
        }
        if (baanim_isAt(self, 0.3f)) {
            func_8009DF18(self, 0x5AF, 0.9f, 0x6D60);
        }
        if (baanim_isAt(self, 0.5f)) {
            func_8009DFD4(self, 0x5AE, 0.95f, 1.05f, 0x4E20, 0x55F0);
        }
        if (baanim_isAt(self, 0.707f)) {
            _babackpack_set_state(self, 1);
            func_800A0CD0(self, 1);
            _bapackctrl_entrypoint_5(self, 5);
            func_8009E55C(self, 2, 0.0f);
        }
        if (baanim_isStopped(self)) {
            if (self->unk16C != 0.0f) {
                ret = 0x6F;
            } else {
                ret = 1;
            }
        }
        break;
    }
    bs_setState(self, ret);
}

extern s32 D_808021E8_bstaxi[];

s32 bstaxi_entrypoint_31(s32 arg0)
{
    return D_808021E8_bstaxi[arg0];
}

void bstaxi_entrypoint_32(PlayerState* self)
{
    func_80090A2C(self);
    bstaxi_entrypoint_0(self);
}

void bstaxi_entrypoint_33(PlayerState* self)
{
    bstaxi_entrypoint_1(self);
    baanim_playForDuration_loopSmooth(self, 0x124, 6.0f);
    func_8009FFD8(self, 1, 1, 1, 2);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    func_800909CC(self);
}

void bstaxi_entrypoint_34(PlayerState* self)
{
    s32 state;

    state = 0;
    func_8009D3A8(self, 0);
    if (bastick_getZone(self) > 0) {
        state = 0x123;
    }
    state = func_80800064_bstaxi(self, state);
    if (func_8008E148(self)) {
        state = 1;
    }
    if (func_8008E260(self)) {
        state = 0x3D;
    }
    if (player_inWater(self)) {
        state = 0x4C;
    }
    bs_setState(self, func_800A02DC(self, state));
}

extern s32 D_808021F8_bstaxi[];

s32 bstaxi_entrypoint_35(s32 arg0)
{
    return D_808021F8_bstaxi[arg0];
}
