#include "bs/stonehead.h"
#include "ba/key.h"
#include "core2/1E6F080.h"
#include "core2/1E77A20.h"
#include "core2/1EB3750.h"

#include "ba/bounce.h"
#include "ba/spin.h"
#include "bs/rest.h"
#include "bs/state.h"

#include "ba/anim.h"
#include "ba/physics.h"
#include "ba/timer.h"
#include "core2/1E6A190.h"
#include "core2/1E78BF0.h"

#include "ba/yaw.h"
#include "core2/1E66990.h"
#include "core2/1EB2840.h"
#include "core2/1ECA640.h"

#include "ba/sudie.h"
#include "core2/1E76880.h"

#include "ba/drone.h"
#include "core2/1E7BFA0.h"
#include "core2/anctrl.h"

#include "core2/1E76CC0.h"

#include "ba/flag.h"

void func_80095A74(PlayerState *, s32);
void _badust_entrypoint_12(PlayerState *, s32);
s32 _baattach_entrypoint_1(PlayerState *);
void _baattach_entrypoint_6(PlayerState *, s32, s32, s32);

void func_80800000_bsstonehead(PlayerState *self)
{
    if (!func_8009E74C(self, 3)) {
        func_800947EC(self, 1, 0);
        func_80095A40(self);
        func_80092864(self, 1.0f);
        func_80095A74(self, 0);
    }
}

void func_80800060_bsstonehead(PlayerState *self)
{
    if (!func_8009E77C(self, 3)) {
        func_800959C8(self, 65.0f, 35.0f);
        func_80092864(self, 0.899993896484375f);
        func_800947EC(self, 1, 1);
        func_80095A74(self, 1);
    }
}

void func_808000CC_bsstonehead(PlayerState *self)
{
    f32 sp24;
    f32 sp20;

    sp24 = bastick_getZonePosition(self);
    if (_baattach_entrypoint_1(self)) {
        sp20 = 250.0f;
    } else if (func_8008DE24(self) && player_isStable(self)) {
        sp20 = 80.0f;
    } else {
        sp20 = 400.0f;
    }
    if (bastick_getZone(self) == 0) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
    } else {
        baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp24, 30.0f, sp20));
    }
}

void func_80800194_bsstonehead(PlayerState *self, s32 arg1)
{
    AnimCtrl *anim;

    anim = baanim_getAnimCtrlPtr(self);
    if (self->unk15C.word == 0) {
        func_80800060_bsstonehead(self);
    }
    self->unk15C.word = arg1;
    switch (arg1) {
    case 1:
        if (func_8008DE24(self) && player_isStable(self)) {
            self->unk16C = 150.0f;
        } else {
            self->unk16C = 600.0f;
        }
        func_8009DF94(self, 0x5A7, 1.4f, 0x55F0);
        baflag_set(self, 0x20);
        _batimer_set(self, 0, 0.01f);
        func_8009FFD8(self, 1, 1, 3, 3);
        _badust_entrypoint_12(self, 2);
        baphysics_set_target_yaw(self, yaw_getIdeal(self));
        baphysics_set_target_horizontal_velocity(self, self->unk16C);
        baphysics_set_horizontal_velocity(self, yaw_getIdeal(self), baphysics_get_target_horizontal_velocity(self));
        anctrl_reset(anim);
        anctrl_setIndex(anim, 0x64);
        anctrl_setDuration(anim, 1.0f);
        anctrl_setSubrange(anim, 0.0f, 0.26f);
        anctrl_setPlaybackType(anim, 1);
        anctrl_start(anim);
        break;
    case 2:
        anctrl_setDuration(anim, 5.0f);
        baanim_setEnd(self, 0.3078f);
        break;
    case 3:
        _badust_entrypoint_12(self, 1);
        baflag_clear(self, 0x20);
        anctrl_setDuration(anim, 1.0f);
        baanim_setEnd(self, 1.0f);
        break;
    case 0:
        _badust_entrypoint_12(self, 1);
        baflag_clear(self, 0x20);
        func_80800000_bsstonehead(self);
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/func_808003B8_bsstonehead.s")
#else
// NONMATCHING: register numbers (a0 vs t6/t7), branch-likely vs beqz, final move v0 placement
s32 func_808003B8_bsstonehead(PlayerState *self)
{
    return bakey_pressed(self, 8) && flag_getValue(0x65A) == 0;
}
#endif

s32 func_808003B8_bsstonehead(PlayerState *self);

s32 func_808003F4_bsstonehead(PlayerState *self, s32 arg1)
{
    if (bainput_should_enter_first_person(self)) {
        arg1 = _badrone_entrypoint_24(self);
    }
    if (bastick_getZone(self) > 0) {
        arg1 = 0xB2;
    }
    if (func_808003B8_bsstonehead(self)) {
        arg1 = 0xAE;
    }
    return arg1;
}

void bsstonehead_entrypoint_0(PlayerState* self)
{
    func_80800194_bsstonehead(self,0);
}

void bsstonehead_entrypoint_1(PlayerState* self)
{
    self->unk15C.word = 0;
    func_80800194_bsstonehead(self, 1);
}

void bsstonehead_entrypoint_2(PlayerState* self)
{
    BanjoStateId next = 0;

    switch (self->unk15C.word) {
    case 1:
        if (baanim_isStopped(self)) {
            func_80800194_bsstonehead(self, 2);
        }
        break;
    case 2:
        _batimer_decrement(self, 0);
        if (_batimer_isZero(self, 0)) {
            self->unk16C -= 80.0f;
            baphysics_set_target_horizontal_velocity(self, self->unk16C);
            if (self->unk16C < 200.0f) {
                func_80800194_bsstonehead(self, 3);
            }
        }
        break;
    case 3:
        ml_timer_update(&self->unk16C, 0.8f);
        if (baanim_isStopped(self)) {
            next = 0xB3;
        }
        if (0.8f < baanim_getTimer(self)) {
            next = func_808003F4_bsstonehead(self, next);
        }
        break;
    }
    bs_setState(self, next);
}

extern s32 D_80801630_bsstonehead[];
s32 bsstonehead_entrypoint_3(s32 arg0)
{
    return D_80801630_bsstonehead[arg0];
}

void func_808005F0_bsstonehead(PlayerState *self, s32 arg1)
{
    AnimCtrl *anim;

    switch (arg1) {
    case 1:
        anim = baanim_getAnimCtrlPtr(self);
        self->unk16C = 250.0f;
        _basudie_entrypoint_2(self, self->unk16C, 420.0f, -1200.0f);
        anctrl_reset(anim);
        anctrl_setSmoothTransition(anim, 0);
        anctrl_setIndex(anim, 0x33);
        anctrl_setSubrange(anim, 0.0f, 0.46f);
        anctrl_setDuration(anim, 2.5f);
        anctrl_setPlaybackType(anim, 1);
        anctrl_start(anim);
        func_8009D820(self, 1.8f);
        break;
    case 2:
        baanim_setEnd(self, 1.0f);
        func_8009DF94(self, 0x417, 0.8f, 0x4650);
        func_8009DF18(self, 0x428, 1.8f, 0x4650);
        break;
    case 3:
        break;
    }
    self->unk15C.word = arg1;
}

void bsstonehead_entrypoint_4(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    self->unk15C.word = 0;
    func_808005F0_bsstonehead(self, 1);
}

void bsstonehead_entrypoint_5(PlayerState* self)
{
    _basudie_entrypoint_5(self);
    baphysics_set_target_horizontal_velocity(self, self->unk16C);
    switch (self->unk15C.word) {
    case 1:
        if (player_isStable(self)) {
            func_808005F0_bsstonehead(self, 2);
        }
        break;
    case 2:
        func_808005F0_bsstonehead(self, 3);
        break;
    case 3:
        if (0.0f < self->unk16C) {
            self->unk16C = ml_max_f(0.0f, self->unk16C - 10.0f);
        }
        break;
    }
    bs_setState(self, 0);
}

void bsstonehead_entrypoint_6(PlayerState* self)
{
    _basudie_entrypoint_6(self);
}

extern s32 D_80801640_bsstonehead[];
s32 bsstonehead_entrypoint_7(s32 arg0)
{
    return D_80801640_bsstonehead[arg0];
}

void bsstonehead_entrypoint_8(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    _bsdrone_entrypoint_0(self);
}
void bsstonehead_entrypoint_9(PlayerState* self)
{
    _bsdrone_entrypoint_1(self);
}
void bsstonehead_entrypoint_10(PlayerState* self)
{
    func_80800000_bsstonehead(self);
    _bsdrone_entrypoint_2(self);
}
extern s32 D_80801650_bsstonehead[];
s32 bsstonehead_entrypoint_11(s32 arg0)
{
    return D_80801650_bsstonehead[arg0];
}

void func_808008CC_bsstonehead(PlayerState *self, s32 arg1)
{
    AnimCtrl *anim;

    switch (arg1) {
    case 0:
        break;
    case 1:
        anim = baanim_getAnimCtrlPtr(self);
        anctrl_reset(anim);
        anctrl_setIndex(anim, 0x122);
        anctrl_setStart(anim, 0.6364f);
        anctrl_setSubrange(anim, 0.6364f, 0.7576f);
        anctrl_setDuration(anim, 4.0f);
        anctrl_setPlaybackType(anim, 1);
        anctrl_start(anim);
        func_8009FFD8(self, 1, 1, 3, 6);
        break;
    case 2:
        baanim_setEndAndDuration(self, 1.0f, 0.8f);
        break;
    case 3:
        func_800A2E18(self);
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        break;
    }
    self->unk15C.word = arg1;
}

void bsstonehead_entrypoint_12(PlayerState* self)
{
    func_808008CC_bsstonehead(self,0);
    func_80800000_bsstonehead(self);
}

void bsstonehead_entrypoint_13(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    self->unk15C.word = 1;
    func_808008CC_bsstonehead(self, 1);
}

void bsstonehead_entrypoint_14(PlayerState* self)
{
    BanjoStateId next = 0;

    func_808000CC_bsstonehead(self);
    func_8009D3A8(self, 0);
    switch (self->unk15C.word) {
    case 1:
        if (func_8008DF8C(self, 0x82)) {
            func_808008CC_bsstonehead(self, 2);
        }
        break;
    case 2:
        if (player_isStable(self)) {
            func_808008CC_bsstonehead(self, 3);
        }
        break;
    case 3:
        if (baanim_isStopped(self)) {
            next = 0xB3;
        }
        break;
    }
    if (player_isStable(self)) {
        next = func_808003F4_bsstonehead(self, next);
    }
    bs_setState(self, next);
}

extern s32 D_80801660_bsstonehead[];
s32 bsstonehead_entrypoint_15(s32 arg0)
{
    return D_80801660_bsstonehead[arg0];
}

void func_80800B38_bsstonehead(PlayerState *self, s32 arg1)
{
    AnimCtrl *anim_ctrl;
    f32 sp2C[2];

    switch (arg1) {
        case 0:
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            baphysics_reset_gravity(self);
            break;
        case 1:
            anim_ctrl = baanim_getAnimCtrlPtr(self);
            _baattach_entrypoint_6(self, 3, 0, 0);
            anctrl_reset(anim_ctrl);
            anctrl_setIndex(anim_ctrl, 0x122);
            anctrl_setDuration(anim_ctrl, 0.8f);
            anctrl_setSubrange(anim_ctrl, 0.0f, 0.6364f);
            anctrl_setPlaybackType(anim_ctrl, 1);
            anctrl_start(anim_ctrl);
            func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORN);
            if (bastick_distance(self) != 0.0f) {
                yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
            }
            baphysics_set_target_yaw(self, yaw_getIdeal(self));
            func_808000CC_bsstonehead(self);
            sp2C[0] = yaw_getIdeal(self);
            baphysics_set_horizontal_velocity(self, sp2C[0], baphysics_get_target_horizontal_velocity(self));
            baphysics_set_vertical_velocity(self, 576.0f);
            baphysics_set_gravity(self, -1200.0f);
            func_8009D7A4(self, 1.35f, 1.45f);
            break;
        case 2:
            baanim_setEndAndDuration(self, 0.7576f, 4.0f);
            break;
        case 3:
            baanim_setEndAndDuration(self, 1.0f, 0.8f);
            break;
        case 4:
            func_800A2E18(self);
            break;
    }
    self->unk15C.word = arg1;
}

void bsstonehead_entrypoint_16(PlayerState* self)
{
    func_80800B38_bsstonehead(self,0);
    func_80800000_bsstonehead(self);
}

void bsstonehead_entrypoint_17(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    self->unk15C.word = 0;
    func_80800B38_bsstonehead(self, 1);
}

void bsstonehead_entrypoint_18(PlayerState* self)
{
    BanjoStateId next = 0;

    func_808000CC_bsstonehead(self);
    if (bakey_released(self, 8) && 0.0f < baphysics_get_vertical_velocity(self)) {
        baphysics_reset_gravity(self);
    }
    switch (self->unk15C.word) {
    case 1:
        if (func_8008DF8C(self, 0x82)) {
            func_80800B38_bsstonehead(self, 3);
        } else if (baanim_isStopped(self)) {
            func_80800B38_bsstonehead(self, 2);
        }
        break;
    case 2:
        if (func_8008DF8C(self, 0x82)) {
            func_80800B38_bsstonehead(self, 3);
        }
        break;
    case 3:
        func_8009D3A8(self, 0);
        if (player_isStable(self)) {
            func_80800B38_bsstonehead(self, 4);
        }
        break;
    case 4:
        func_8009D3A8(self, 0);
        if (baanim_isStopped(self)) {
            next = 0xB3;
        }
        break;
    }
    if (player_isStable(self)) {
        next = func_808003F4_bsstonehead(self, next);
    }
    bs_setState(self, next);
}

extern s32 D_80801670_bsstonehead[];
s32 bsstonehead_entrypoint_19(s32 arg0)
{
    return D_80801670_bsstonehead[arg0];
}

void bsstonehead_entrypoint_20(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    baanim_playForDuration_loopStartingAt(self, 0x62, 0.8f, 0.4f);
    func_8009FFD8(self, 2, 1, 1, 2);
    func_8008C9F0(self, 30.0f, 400.0f, 1.0f, 0.45f);
    func_800909CC(self);
}

void bsstonehead_entrypoint_21(PlayerState* self)
{
    BanjoStateId next = 0;

    func_8009D3A8(self, 0);
    func_808000CC_bsstonehead(self);
    func_800A2CE8(self, 0.1f, 4);
    func_800A2CE8(self, 0.6f, 3);
    if (bastick_getZone(self) == 0 && func_8009BCD4(self, 1.0f)) {
        next = 0xB3;
    }
    if (func_8008E148(self)) {
        next = _badrone_entrypoint_25(self);
    }
    if (func_8008DD04(self)) {
        next = 0xAD;
    }
    if (func_808003B8_bsstonehead(self)) {
        next = 0xAE;
    }
    if (bakey_pressed(self, 9)) {
        next = 0xB4;
    }
    if (bakey_newlyReleased(self, 1)) {
        _baattach_entrypoint_6(self, 1, bakey_func_80091940(self, 1, 1), 0);
    }
    bs_setState(self, next);
}

void bsstonehead_entrypoint_22(PlayerState* self)
{
    func_80800000_bsstonehead(self);
    func_80090A2C(self);
}
extern s32 D_80801680_bsstonehead[];
s32 bsstonehead_entrypoint_23(s32 arg0)
{
    return D_80801680_bsstonehead[arg0];
}

void bsstonehead_entrypoint_24(PlayerState* self)
{
    _baspin_entrypoint_1(self);
    func_80800000_bsstonehead(self);
}
void bsstonehead_entrypoint_25(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    _baattach_entrypoint_6(self, 3, 0, 0);
    _baspin_entrypoint_2(self, 0x63, 1.8f, 2, 0);
}

void bsstonehead_entrypoint_26(PlayerState* self)
{
    BanjoStateId next = 0;

    if (_baspin_entrypoint_3(self) == 2) {
        next = 0xB3;
    }
    bs_setState(self, next);
}

extern s32 D_80801690_bsstonehead[];
s32 bsstonehead_entrypoint_27(s32 arg0)
{
    return D_80801690_bsstonehead[arg0];
}

void bsstonehead_entrypoint_28(PlayerState* self)
{
    _babounce_entrypoint_3(self);
    func_80800000_bsstonehead(self);
}
void bsstonehead_entrypoint_29(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    _baattach_entrypoint_6(self, 3, 0, 0);
    _babounce_entrypoint_4(self, 2);
    _babounce_entrypoint_5(self, 0x122, 0.751800000667572f);
}

void bsstonehead_entrypoint_30(PlayerState* self)
{
    BanjoStateId next = 0;

    if (_babounce_entrypoint_2(self)) {
        func_808000CC_bsstonehead(self);
    }
    if (_babounce_entrypoint_9(self)) {
        next = 0xB3;
    }
    bs_setState(self, next);
}

extern s32 D_808016A0_bsstonehead[];
s32 bsstonehead_entrypoint_31(s32 arg0)
{
    return D_808016A0_bsstonehead[arg0];
}

void bsstonehead_entrypoint_32(PlayerState* self)
{
    _bsrest_entrypoint_14(self);
    func_80800000_bsstonehead(self);
}
void bsstonehead_entrypoint_33(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    _bsrest_entrypoint_16(self);
}
void bsstonehead_entrypoint_34(PlayerState* self)
{
    BanjoStateId next = 0;

    if (_bsrest_entrypoint_20(self)) {
        next = _bsrest_entrypoint_13(self);
    }
    bs_setState(self, next);
}

extern s32 D_808016B0_bsstonehead[];
s32 bsstonehead_entrypoint_35(s32 arg0)
{
    return D_808016B0_bsstonehead[arg0];
}

void bsstonehead_entrypoint_36(PlayerState* self)
{
    func_80800000_bsstonehead(self);
}

void bsstonehead_entrypoint_37(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    baanim_playForDuration_loopSmooth(self, 0x63, 6.1f);
    func_8009FFD8(self, 1, 1, 3, 3);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    _batimer_set(self, 1, 3.0f);
}

void bsstonehead_entrypoint_38(PlayerState* self)
{
    BanjoStateId next = 0;
    f32 sp30;
    f32 sp2C;

    sp2C = ml_map_f(_batimer_get(self, 1), 0.0f, 3.0f, 30.0f, 800.0f);
    sp30 = time_getDelta() * sp2C;
    yaw_setIdeal(self, yaw_getIdeal(self) + sp30);
    yaw_applyIdeal(self);
    if (_batimer_decrement(self, 1)) {
        next = 0xB3;
    }
    bs_setState(self, next);
}

extern s32 D_808016C0_bsstonehead[];
s32 bsstonehead_entrypoint_39(s32 arg0)
{
    return D_808016C0_bsstonehead[arg0];
}

void bsstonehead_entrypoint_40(PlayerState* self)
{
    func_80800000_bsstonehead(self);
    func_80090A2C(self);
}
void bsstonehead_entrypoint_41(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    baanim_playForDuration_loopSmooth(self, 0x63, 6.1f);
    func_8009FFD8(self, 1, 1, 1, 2);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    func_800909CC(self);
}

void bsstonehead_entrypoint_42(PlayerState* self)
{
    BanjoStateId next = 0;

    if (func_8008DD04(self)) {
        next = 0xAD;
    }
    next = func_808003F4_bsstonehead(self, next);
    if (func_8008E148(self)) {
        next = _badrone_entrypoint_25(self);
    }
    if (bakey_pressed(self, 9)) {
        next = 0xB4;
    }
    if (bakey_newlyReleased(self, 1)) {
        _baattach_entrypoint_6(self, 1, bakey_func_80091940(self, 1, 1), 0);
    }
    if (bainput_should_enter_first_person(self)) {
        next = _badrone_entrypoint_24(self);
    }
    bs_setState(self, func_800A02DC(self, next));
}

extern s32 D_808016D0_bsstonehead[];
s32 bsstonehead_entrypoint_43(s32 arg0)
{
    return D_808016D0_bsstonehead[arg0];
}
