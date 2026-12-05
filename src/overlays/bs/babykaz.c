#include "bs/babykaz.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/yaw.h"
#include "core2/1E75710.h"
#include "core2/1E75920.h"
#include "core2/1E78BF0.h"
#include "core2/1E6B900.h"
#include "core2/1EBA250.h"
#include "ba/timer.h"
#include "core2/1E7D460.h"
#include "core2/1E6F080.h"
#include "core2/1E77A20.h"
#include "core2/1E79FD0.h"
#include "core2/1EC3810.h"
#include "core2/1EA0210.h"
#include "core2/1EC8070.h"
#include "core2/1E76880.h"
#include "core2/1E76CC0.h"
#include "core2/1E76500.h"
#include "core2/1EB45C0.h"
#include "core2/1ECD170.h"
#include "ba/flag.h"
#include "core2/anctrl.h"

extern u8 D_8012762C;

void _cheggclockwork_entrypoint_3(f32*, f32, s32, s32);
void bsbabykaz_entrypoint_5(PlayerState*);
void bsbabykaz_entrypoint_3(PlayerState*);
void bsbabykaz_entrypoint_4(PlayerState*);
void func_80801134_bsbabykaz(PlayerState*, s32);

void bsbabykaz_entrypoint_0(PlayerState* self) {
    f32 sp24[3];
    s32 pad20;
    f32 sp1C;

    player_getCoords(self, sp24);
    sp1C = yaw_get(self);
    _cheggclockwork_entrypoint_3(sp24, sp1C, _bababykaz_entrypoint_4(self), self->unk160.word);
}

void func_80800050_bsbabykaz(PlayerState* self) {
    self->unk170 = 0.0f;
}

void func_8080005C_bsbabykaz(PlayerState* self) {
    Unkfunc_800E0960_1* sp24;

    sp24 = func_80092AD8(self);
    func_800E0AF0(sp24, 1.0f);
    func_800E0AFC(sp24, 0x5B, 1.0f, -50.0f, 0.0f, 0.0f);
    func_800E0AFC(sp24, 0x5D, 1.0f, 0.0f, self->unk170, 0.0f);
    self->unk170 += time_getDelta() * 500.0f;
}

s32 func_808000F8_bsbabykaz(PlayerState* self) {
    if (bakey_pressed(self, 9)) {
        _bababykaz_entrypoint_7(self, 1);
    }
    return _bababykaz_entrypoint_3(self);
}

void func_80800134_bsbabykaz(PlayerState* self) {
    f32 sp1C;

    sp1C = bastick_getZonePosition(self);
    switch (bastick_getZone(self)) {
        case 0:
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            break;
        case 1:
            baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp1C, 80.0f, 400.0f));
            break;
    }
}

s32 func_808001A8_bsbabykaz(PlayerState* self, s32 next_state) {
    if (bastick_getZone(self) == 1) {
        next_state = 0x135;
    }
    if (bakey_pressed(self, 8)) {
        next_state = 0x134;
    }
    if (func_808000F8_bsbabykaz(self)) {
        next_state = 0x94;
    }
    return next_state;
}

void func_80800214_bsbabykaz(PlayerState* self) {
    f32 sp1C[3];

    player_getCoords(self, sp1C);
    func_801013A8(sp1C, 0x39, 0);
    bs_setState(self, 0x5A);
    _bababykaz_entrypoint_9(self);
    func_800F82C0(self->unk184);
    func_800F9AFC();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/bsbabykaz_entrypoint_1.s")
#else
// NONMATCHING: self kept on the stack (frame 24) instead of s0 (frame 32), jtbl label
void bsbabykaz_entrypoint_1(PlayerState* self)
{
    switch (func_8009E6EC(self)) {
    case 0x1F: case 0x20: case 0x21: case 0x23: case 0x24: case 0x2D: case 0x2E: case 0x45:
    case 0x4E: case 0x51: case 0x52: case 0x59: case 0x5A: case 0x5B: case 0x5C: case 0x91:
        bs_setState(self, 0x94);
        func_8009E830(self, 2);
        break;
    case 0x66:
        func_8009E830(self, 1);
        break;
    case 0x87:
        bs_setState(self, 0x94);
        func_8009E830(self, 2);
        _batimer_set(self, 0, 0.0f);
        break;
    case 0x86:
        func_80800214_bsbabykaz(self);
        func_8009E830(self, 2);
        break;
    case 0x8E:
        self->unk160.word = 0;
        bs_setState(self, 0x94);
        func_8009E830(self, 2);
        _batimer_set(self, 0, 0.0f);
        break;
    case 0x22: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29: case 0x2A: case 0x2B:
    case 0x2C: case 0x2F: case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35:
    case 0x36: case 0x37: case 0x38: case 0x39: case 0x3A: case 0x3B: case 0x3C: case 0x3D:
    case 0x3E: case 0x3F: case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x46:
    case 0x47: case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4F:
    case 0x50: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: case 0x58: case 0x5D:
    case 0x5E: case 0x5F: case 0x60: case 0x61: case 0x62: case 0x63: case 0x64: case 0x65:
    default:
        func_80099B94(self);
        break;
    }
}
#endif

void func_808003D0_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_3(self);
}

void func_808003F0_bsbabykaz(PlayerState* self) {
    bsbabykaz_entrypoint_4(self);
    func_8009FFD8(self, 1, 1, 1, 2);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
}

void func_80800438_bsbabykaz(PlayerState* self) {
    s32 next_state = 0;

    bsbabykaz_entrypoint_5(self);
    if (baanim_isStopped(self)) {
        next_state = 0x136;
    }
    if (func_8008DD04(self)) {
        next_state = 0x133;
    }
    bs_setState(self, func_808001A8_bsbabykaz(self, next_state));
}

extern s32 D_80801730_bsbabykaz[];

s32 bsbabykaz_entrypoint_2(s32 arg0) {
    return D_80801730_bsbabykaz[arg0];
}

void bsbabykaz_entrypoint_3(PlayerState* self) {
    if (func_8009E69C(self, 0x20) == 0) {
        bastick_popZone(self);
        func_800A4D6C(self, 1.0f, 1.0f);
        func_80095A40(self);
        func_8009590C(self, 0.0f);
        func_800A1040(self);
        func_8009E474(self);
        func_800947EC(self, 1, 0);
        func_80092864(self, 1.0f);
        func_80095A74(self, 0);
    }
}

void bsbabykaz_entrypoint_4(PlayerState* self) {
    if (func_8009E6C4(self, 0x20) == 0) {
        _bababykaz_entrypoint_7(self, 0);
        func_800A106C(self, 20.0f, 40.0f);
        bastick_pushZone(self);
        bastick_setZoneMax(self, 0, 0.12f);
        bastick_setZoneMax(self, 1, 1.0f);
        func_800A4D6C(self, 0.32998657226562f, 0.32998657226562f);
        func_800959C8(self, 35.0f, 12.0f);
        func_8009590C(self, 35.0f);
        func_8009E4AC(self);
        func_8009E55C(self, 0, 20.0f);
        func_8009E53C(self, 0, 0.0f);
        func_8009E55C(self, 1, 0.0f);
        _bababykaz_entrypoint_10(self, -1);
        _bababykaz_entrypoint_6(self);
        func_800947EC(self, 1, 1);
        func_80800050_bsbabykaz(self);
        self->unk160.word = 1;
        func_80092864(self, 0.29998779296875f);
        func_80095A74(self, 1);
    }
}

void bsbabykaz_entrypoint_5(PlayerState* self) {
    s32 v;

    if (!func_8008DD70(self)) {
        v = _bababykaz_entrypoint_5(self);
        if (v != -1) {
            if (!func_800F7180(v)) {
                _bababykaz_entrypoint_7(self, 1);
            }
        }
        if (player_isStable(self)) {
            if (func_80096694(self) == 0x14) {
                _bababykaz_entrypoint_7(self, 1);
            }
        }
    }
    func_8080005C_bsbabykaz(self);
    _bababykaz_entrypoint_11(self);
}

void func_8080072C_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_3(self);
    _bsdrone_entrypoint_2(self);
}
void func_80800754_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_4(self);
    _bsdrone_entrypoint_0(self);
}
void func_8080077C_bsbabykaz(PlayerState* self) {
    _bsdrone_entrypoint_1(self);
    bsbabykaz_entrypoint_5(self);
    if (_bababykaz_entrypoint_3(self)) {
        if (_badrone_entrypoint_3(self) != 1) {
            bs_setState(self, 0x94);
        }
    }
}

extern s32 D_80801740_bsbabykaz[];

s32 bsbabykaz_entrypoint_6(s32 arg0) {
    return D_80801740_bsbabykaz[arg0];
}

void func_808007EC_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_3(self);
}

void func_8080080C_bsbabykaz(PlayerState* self) {
    bsbabykaz_entrypoint_4(self);
    baanim_playForDuration_loopSmooth(self, 0xA9, 0.38f);
    func_8009FFD8(self, 1, 1, 3, 6);
    self->unk15C.word = 0;
}

void func_80800864_bsbabykaz(PlayerState* self) {
    s32 next_state = 0;
    AnimCtrl* anim;
    f32 sp24[3];

    anim = baanim_getAnimCtrlPtr(self);
    bsbabykaz_entrypoint_5(self);
    if (baflag_isTrue(self, 0xF)) {
        func_8009B7C0(self);
    } else {
        func_80800134_bsbabykaz(self);
    }
    func_8009BB24(self, sp24);
    switch (self->unk15C.word) {
        case 0:
            if (func_8008DF8C(self, 0x5A)) {
                anctrl_reset(anim);
                anctrl_setIndex(anim, 0xA9);
                anctrl_setStart(anim, 0.6667f);
                anctrl_setDuration(anim, 2.0f);
                anctrl_setPlaybackType(anim, 1);
                anctrl_start(anim);
                self->unk15C.word = 1;
            }
            break;
        case 1:
            break;
    }
    if (player_isStable(self)) {
        func_8009FE58(self);
        if (anctrl_getPlaybackType(anim) == 1) {
            next_state = 0x132;
        } else {
            next_state = 0x136;
        }
    }
    if (func_808000F8_bsbabykaz(self)) {
        next_state = 0x94;
    }
    bs_setState(self, next_state);
}

extern s32 D_80801750_bsbabykaz[];

s32 bsbabykaz_entrypoint_7(s32 arg0) {
    return D_80801750_bsbabykaz[arg0];
}

void func_808009C4_bsbabykaz(PlayerState* self)
{
    baphysics_reset_gravity(self);
    bsbabykaz_entrypoint_3(self);
}
void func_808009EC_bsbabykaz(PlayerState* self) {
    AnimCtrl* anim;
    s32 pad30;
    f32 sp2C;
    s32 pad28;

    anim = baanim_getAnimCtrlPtr(self);
    bsbabykaz_entrypoint_4(self);
    anctrl_reset(anim);
    anctrl_setIndex(anim, 0xA9);
    anctrl_setDuration(anim, 1.9f);
    func_8008B1C8(anim, 0.134f);
    anctrl_setStart(anim, 0.3f);
    anctrl_setSubrange(anim, 0.0f, 0.5042f);
    anctrl_setPlaybackType(anim, 1);
    anctrl_start(anim);
    func_8009FFD8(self, 1, 1, 3, 6);
    if (bastick_distance(self) != 0.0f) {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    func_80800134_bsbabykaz(self);
    sp2C = yaw_getIdeal(self);
    baphysics_set_horizontal_velocity(self, sp2C, baphysics_get_target_horizontal_velocity(self));
    baphysics_set_vertical_velocity(self, 475.0f);
    baphysics_set_gravity(self, -1200.0f);
    self->unk15C.word = 0;
    func_8009DE38(self, 0x432, 1.4f);
}

void func_80800B54_bsbabykaz(PlayerState* self) {
    s32 next_state = 0;
    AnimCtrl* anim;
    f32 sp24[3];

    anim = baanim_getAnimCtrlPtr(self);
    bsbabykaz_entrypoint_5(self);
    if (baflag_isTrue(self, 0xF)) {
        func_8009B7C0(self);
    } else {
        func_80800134_bsbabykaz(self);
    }
    func_8009BB24(self, sp24);
    if ((bakey_released(self, 8) && (0.0f < sp24[1])) || !player_canFullJump(self)) {
        baphysics_reset_gravity(self);
    }
    switch (self->unk15C.word) {
        case 0:
            if (anctrl_isStopped(anim)) {
                baanim_setEndAndDuration(self, 0.6667f, 4.0f);
                self->unk15C.word = 1;
            }
            if (func_8008DF8C(self, 0x82)) {
                baanim_setEndAndDuration(self, 1.0f, 1.4f);
                self->unk15C.word = 2;
            }
            break;
        case 1:
            if (baanim_isStopped(self)) {
                next_state = 0x133;
            }
            if (func_8008DF8C(self, 0x5A)) {
                baanim_setEndAndDuration(self, 1.0f, 2.0f);
                self->unk15C.word = 2;
            }
            break;
        case 2:
            break;
    }
    if (player_isStable(self)) {
        func_8009FE58(self);
        next_state = 0x132;
    }
    if (func_808000F8_bsbabykaz(self)) {
        next_state = 0x94;
    }
    bs_setState(self, next_state);
}

extern s32 D_80801760_bsbabykaz[];

s32 bsbabykaz_entrypoint_8(s32 arg0) {
    return D_80801760_bsbabykaz[arg0];
}

void func_80800D18_bsbabykaz(PlayerState* self)
{
    _bsrest_entrypoint_14(self);
    bsbabykaz_entrypoint_3(self);
}
void func_80800D40_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_4(self);
    _bsrest_entrypoint_16(self);
}
void func_80800D68_bsbabykaz(PlayerState* self) {
    s32 next_state = 0;

    if (_bsrest_entrypoint_20(self)) {
        next_state = 0x136;
    }
    bsbabykaz_entrypoint_5(self);
    if (_bababykaz_entrypoint_3(self)) {
        next_state = 0x94;
    }
    bs_setState(self, next_state);
}

extern s32 D_80801770_bsbabykaz[];

s32 bsbabykaz_entrypoint_9(s32 arg0) {
    return D_80801770_bsbabykaz[arg0];
}

void func_80800DD4_bsbabykaz(PlayerState* self) {
    func_8009BF5C(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    bsbabykaz_entrypoint_3(self);
}

void func_80800E0C_bsbabykaz(PlayerState* self) {
    bsbabykaz_entrypoint_4(self);
    baanim_playForDuration_loopSmooth(self, 0xA6, 0.66f);
    func_8009FFD8(self, 2, 1, 1, 2);
    baanim_setDurationRange(self, 0.3f, 1.5f);
    func_8008C9F0(self, 80.0f, 400.0f, 0.54f, 0.35f);
    func_8008CA30(self, 1.0f);
    func_8009BFE4(self, 1000.0f, 12.0f);
    baroll_setAngularVelocity(self, 1000.0f, 12.0f);
}

void func_80800EC8_bsbabykaz(PlayerState* self) {
    s32 next_state = 0;

    bsbabykaz_entrypoint_5(self);
    func_8009D2F0(self, 0, 0.5f);
    if (baanim_isAt(self, 0.47f)) {
        func_8009DBB0(self, 0x555, 1.25f, 1.35f, 10000);
    }
    if (baanim_isAt(self, 0.97f)) {
        func_8009DBB0(self, 0x556, 1.25f, 1.35f, 10000);
    }
    func_80800134_bsbabykaz(self);
    if (bastick_getZone(self) == 0) {
        if (func_8009BCD4(self, 3.0f)) {
            next_state = 0x136;
        }
    }
    if (func_8008E148(self)) {
        next_state = _badrone_entrypoint_25(self);
    }
    if (func_8008DD04(self)) {
        next_state = 0x133;
    }
    if (bakey_pressed(self, 8)) {
        next_state = 0x134;
    }
    if (func_808000F8_bsbabykaz(self)) {
        next_state = 0x94;
    }
    bs_setState(self, next_state);
}

extern s32 D_80801780_bsbabykaz[];

s32 bsbabykaz_entrypoint_10(s32 arg0) {
    return D_80801780_bsbabykaz[arg0];
}

void func_80801014_bsbabykaz(PlayerState* self)
{
    func_80090A2C(self);
    func_800951B4(self);
    bsbabykaz_entrypoint_3(self);
}

void func_80801044_bsbabykaz(PlayerState* self) {
    bsbabykaz_entrypoint_4(self);
    baanim_playForDuration_loopSmooth(self, 0xA4, 6.5f);
    func_8009FFD8(self, 1, 1, 1, 2);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    func_800909CC(self);
}

void func_808010AC_bsbabykaz(PlayerState* self) {
    s32 next_state = 0;

    bsbabykaz_entrypoint_5(self);
    if (func_8008E148(self)) {
        next_state = _badrone_entrypoint_25(self);
    }
    if (func_8008DD04(self)) {
        next_state = 0x133;
    }
    bs_setState(self, func_808001A8_bsbabykaz(self, next_state));
}

extern s32 D_80801790_bsbabykaz[];

s32 bsbabykaz_entrypoint_11(s32 arg0) {
    return D_80801790_bsbabykaz[arg0];
}

void func_80801134_bsbabykaz(PlayerState* self, s32 arg1) {
    switch (arg1) {
        case 1:
            _batimer_set(self, 0, func_800EA068(0x400) ? 0.3f : 2.0f);
            break;
        case 2:
            _batimer_set(self, 0, func_800EA068(0x400) ? 0.3f : 2.0f);
            break;
    }
    self->unk15C.word = arg1;
}

void func_808011EC_bsbabykaz(PlayerState* self) {
    switch (func_8009E6EC(self)) {
        case 0x87:
            _batimer_set(self, 0, 0.0f);
            func_8009E830(self, 2);
            break;
        case 0x17:
            if (func_80099A58(self) == 1) {
                func_800F9BA4();
                func_80801134_bsbabykaz(self, 3);
                func_8009E830(self, 2);
            }
            break;
        case 0x86:
            break;
        case 0x94:
            if (self->unk15C.word == 2) {
                func_800F9B54();
                func_80801134_bsbabykaz(self, 3);
            }
            break;
    }
}

void func_808012C4_bsbabykaz(PlayerState* self)
{
    func_80091E6C(self);
    bsbabykaz_entrypoint_3(self);
}
void func_808012EC_bsbabykaz(PlayerState* self) {
    s32 sp24;

    bsbabykaz_entrypoint_4(self);
    sp24 = _bababykaz_entrypoint_5(self);
    _bababykaz_entrypoint_10(self, sp24);
    bsbabykaz_entrypoint_0(self);
    _bababykaz_entrypoint_9(self);
    func_80091E48(self, 0x20);
    if (sp24 < 0) {
        func_80801134_bsbabykaz(self, 1);
    } else {
        func_800F80D8(sp24);
        func_800F8EBC(sp24);
        func_80801134_bsbabykaz(self, 2);
    }
}

void func_80801384_bsbabykaz(PlayerState* self) {
    s32 sp3C;
    f32 sp30[3];
    s32 pad2C;
    f32 sp20[3];
    s32 v;

    if (self->unk15C.word == 3) {
        return;
    }
    _batimer_decrement(self, 0);
    sp3C = _batimer_isZero(self, 0);
    if (func_8009CC68(self)) {
        return;
    }
    if (func_800DB9B0()) {
        return;
    }
    if (func_800F6D24(character_getActiveIndex())) {
        return;
    }
    switch (self->unk15C.word) {
        case 1:
            if (sp3C) {
                player_getCoords_Dupe(self, sp30);
                if (D_8012762C == 0x18) {
                    v = event_sendToActorsOfType(0x418, 0x39, 0);
                } else {
                    v = 0;
                }
                if (v != 1) {
                    func_800F9ADC();
                }
                func_80801134_bsbabykaz(self, 3);
            }
            break;
        case 2:
            if (sp3C) {
                player_getCoords_Dupe(self, sp20);
                func_801013A8(sp20, 0x39, 0);
                func_800F9ADC();
                func_80801134_bsbabykaz(self, 3);
            }
            break;
        case 3:
            break;
    }
}

extern s32 D_808017A0_bsbabykaz[];

s32 bsbabykaz_entrypoint_12(s32 arg0) {
    return D_808017A0_bsbabykaz[arg0];
}

void bsbabykaz_entrypoint_13(PlayerState* self)
{
    _bababykaz_entrypoint_7(self,1);
}

s32 bsbabykaz_entrypoint_14(f32* arg0) {
    s32 pad54;
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];

    ml_vec3f_copy(sp48, arg0);
    ml_vec3f_assign_value(sp30, arg0[0], arg0[1] + 35.0f, arg0[2]);
    if (func_800C6A7C(sp30, sp48, sp3C, 0x400005)) {
        return 0;
    }
    ml_vec3f_copy(sp48, arg0);
    ml_vec3f_copy(sp24, sp30);
    if (func_800C6A7C(sp48, sp30, sp3C, 0x400005)) {
        return 0;
    }
    ml_vec3f_copy(sp30, sp24);
    if (func_800C6C94(sp30, 12.0f, sp3C, 0x400005)) {
        return 0;
    }
    return 1;
}
