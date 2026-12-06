#include "common.h"
#include "ba/playerstate.h"

typedef struct {
    s32 unk0;
    f32 unk4[3];
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 pad17;
    f32 unk18;
} BaFpCtrl;

typedef struct {
    u8 pad0[0x90];
    BaFpCtrl *fpctrl; /* 0x90 */
} FpCtrlPlayerState;

#define FPCTRL(self) (((FpCtrlPlayerState *)(self))->fpctrl)

s32 func_800A4C68(PlayerState *);
PlayerState *func_800A4CA8(PlayerState *);
void func_800C51A4(s32, f32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void _baeggcursor_entrypoint_6(PlayerState *, s32);
void _ncba1p_entrypoint_6(PlayerState *self, f32[3]);
void func_808005FC_bafpctrl(PlayerState *self, f32 arg1[3]);
void bafpctrl_entrypoint_14(PlayerState *self, s32 arg1);
void _ncba1p_entrypoint_7(PlayerState *self, f32[3]);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
void func_800F3BD0(PlayerState *, s32, f32[3]);
f32 yaw_get(PlayerState *self);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void func_800A3544(PlayerState *, s32);
void func_8009337C(PlayerState *, s32);
void func_800A4EC8(PlayerState *);
void _plcamera_entrypoint_0(s32);
void _ncba1p_entrypoint_8(PlayerState *, f32 *);
s32 _ncba1p_entrypoint_10(PlayerState *self);
void yaw_setIdeal(PlayerState *self, f32 arg1);
int bakey_pressed(PlayerState *self, s32 id);
s32 ability_getValue(s32);
s32 bafpctrl_entrypoint_4(PlayerState *self);
s32 bafpctrl_entrypoint_6(PlayerState *self);
int func_800F6774(u32);
void func_800F3E84(PlayerState *, f32 *);
f32 func_8009BFCC(PlayerState *);
f32 yaw_getIdeal(PlayerState *self);
f32 baroll_get(PlayerState *self);
void ml_vec3f_clear(f32 vec[3]);
void bafpctrl_entrypoint_9(PlayerState *self, s32 arg1);
void bafpctrl_entrypoint_10(PlayerState *self, s32 arg1);
void bafpctrl_entrypoint_13(PlayerState *self, s32 arg1);
s32 func_80800970_bafpctrl(PlayerState *self);
s32 func_80800E30_bafpctrl(PlayerState *self);
void func_800947EC(PlayerState *, s32, s32);
s32 func_8009CC68(PlayerState *self);
s32 func_8009E674(PlayerState *, s32);
void func_8010D930(s32, s32, f32 *, s32 *);
void func_80110C2C(PlayerState *self);
void baflag_clear(PlayerState *self, s32 id);
int player_inWater(PlayerState *);
s32 activePlayer_getTransformation(void);
s32 func_8008FF94(void);
int func_8008DF8C(PlayerState *, s32);
void func_80800424_bafpctrl(PlayerState *self, s32 arg1);

extern s32 D_808010B0_bafpctrl[];
extern s32 D_808010A0_bafpctrl[];
extern s32 D_808010C0_bafpctrl[];
extern s32 D_808010D0_bafpctrl[];

void func_8009ADF0(PlayerState *, s32, s32);
int baflag_isTrue(PlayerState *self, s32 id);
int bakey_held(PlayerState *self, s32 id);
f32 func_800139F8(f32);
f32 time_getDelta(void);
f32 bastick_getX(PlayerState *self);
f32 bastick_getY(PlayerState *self);
f32 _bsdronelook_entrypoint_2(f32);
f32 bafpctrl_entrypoint_3(PlayerState *self);
void func_80110BF0(PlayerState *self);
void func_80099A7C(PlayerState *, f32[3]);
void _badrone_entrypoint_33(PlayerState *self, f32 *arg1);
void func_800A516C(f32[3], f32[3], f32[3]);
void yaw_applyIdeal(PlayerState *self);
void _ncba1p_entrypoint_12(PlayerState *, f32);
void baflag_set(PlayerState *self, s32 id);
s32 func_8009E71C(PlayerState *, s32);
void _baeggaim_entrypoint_1(PlayerState *);
void _baeggaim_entrypoint_2(PlayerState *);
void _baeggaim_entrypoint_3(PlayerState *);
s32 _baeggcursor_entrypoint_2(PlayerState *);
f32 _ncba1p_entrypoint_11(PlayerState *);
void func_80094AB4(PlayerState *);
s32 func_80800904_bafpctrl(PlayerState *self);
void func_80800704_bafpctrl(PlayerState *self);
void func_8080064C_bafpctrl(PlayerState *self);

s32 bafpctrl_entrypoint_0() 
{
    return 0x1C;
}

s32 func_80800008_bafpctrl(PlayerState *self) {
    if (bakey_pressed(self, 0xC) && bafpctrl_entrypoint_6(self) && !(FPCTRL(self)->unk0 & 2)) {
        return 1;
    }
    if (player_inWater(self)) {
        if (activePlayer_getTransformation() == 1 && !func_8008FF94()) {
            return 1;
        }
    } else {
        if (!func_8008DF8C(self, 0x19)) {
            if (bafpctrl_entrypoint_4(self) != 1) {
                return 0;
            } else {
                return 1;
            }
        }
    }
    return 0;
}

void func_808000DC_bafpctrl(PlayerState *self, f32 arg1, f32 arg2) {
    FPCTRL(self)->unk18 = arg2;
    func_800C51A4(func_800A4C68(self), arg1);
}

void func_80800114_bafpctrl(PlayerState *self) {
    f32 sp24;

    if (baflag_isTrue(self, 0x3A)) {
        return;
    }
    if (baflag_isTrue(self, 0x2E)) {
        return;
    }
    if (!ability_getValue(0x2B)) {
        return;
    }
    sp24 = FPCTRL(self)->unk18;
    if (bakey_held(self, 0xA) && sp24 < 40.0f) {
        sp24 += 1.5f;
    }
    if (bakey_held(self, 0xD) && 5.21f < sp24) {
        sp24 -= 1.5f;
    }
    func_808000DC_bafpctrl(self, 0.36397022f / func_800139F8(sp24 * 0.5f), sp24);
}

void func_8080022C_bafpctrl(PlayerState *self) {
    f32 sp24[3];

    func_800F3E84(self, sp24);
    sp24[0] = -func_8009BFCC(self);
    sp24[1] = yaw_getIdeal(self) + 180.0f;
    sp24[2] = -baroll_get(self);
    _ncba1p_entrypoint_7(func_800A4CA8(self), sp24);
}

void func_808002A4_bafpctrl(PlayerState *self) {
    f32 sp34[3];
    f32 sp30;
    f32 sp2C;

    if (_ncba1p_entrypoint_10(func_800A4CA8(self)) == 2) {
        _ncba1p_entrypoint_8(func_800A4CA8(self), sp34);
        if (!baflag_isTrue(self, 0x25)) {
            sp30 = time_getDelta();
            sp2C = bafpctrl_entrypoint_3(self) * 90.0f;
            sp34[0] -= bastick_getY(self) * sp2C * sp30;
            sp34[1] -= bastick_getX(self) * sp2C * sp30;
            sp34[2] = 0.0f;
            sp34[0] = _bsdronelook_entrypoint_2(sp34[0]);
        }
        _ncba1p_entrypoint_7(func_800A4CA8(self), sp34);
        yaw_setIdeal(self, sp34[1] + 180.0f);
    }
}

void func_808003BC_bafpctrl(PlayerState *self) {
    f32 sp1C[3];

    if (_ncba1p_entrypoint_10(func_800A4CA8(self)) == 2) {
        _ncba1p_entrypoint_8(func_800A4CA8(self), sp1C);
        yaw_setIdeal(self, sp1C[1] + 180.0f);
    }
}

void func_80800424_bafpctrl(PlayerState *self, s32 arg1) {
    s32 prev;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 cond;

    prev = FPCTRL(self)->unk14;
    switch (prev) {
        case 0:
            FPCTRL(self)->unk16 = 0;
            break;
        case 2:
            if (arg1 == 1) {
                func_8010D930(0xC, func_8009E674(self, 2), NULL, D_808010D0_bafpctrl);
            }
            _baeggaim_entrypoint_1(self);
            break;
    }
    FPCTRL(self)->unk14 = arg1;
    switch (arg1) {
        case 2:
            if (FPCTRL(self)->unk16) {
                func_8010D930(0xC, func_8009E674(self, 2), NULL, D_808010C0_bafpctrl);
            } else {
                FPCTRL(self)->unk16++;
            }
            _baeggaim_entrypoint_2(self);
            break;
        case 1:
            sp30 = func_8009E71C(self, 9);
            sp2C = func_8009E71C(self, 0xB);
            sp28 = !sp30 && !sp2C;
            sp24 = ability_getValue(0x1B);
            sp20 = ability_getValue(0x1F);
            sp1C = ability_getValue(0x16);
            cond = (sp30 && sp24) || (sp2C && sp20) || (sp28 && sp1C);
            if (!prev && cond && !(FPCTRL(self)->unk0 & 4)) {
                FPCTRL(self)->unk15 = 1;
            } else {
                FPCTRL(self)->unk15 = 0;
            }
            break;
    }
}

void func_808005FC_bafpctrl(PlayerState *self, f32 arg1[3]) {
    f32 sp1C[3];

    func_800F3BD0(self, 5, arg1);
    ml_vec3f_getVecFromYaw(sp1C, yaw_get(self), 5.0f);
    ml_vec3f_add(arg1, sp1C);
}

void func_8080064C_bafpctrl(PlayerState *self) {
    if (!func_8009CC68(self)) {
        func_8010D930(0xC, func_8009E674(self, 2), NULL, D_808010B0_bafpctrl);
    }
    func_80110C2C(func_800A4CA8(self));
    baflag_clear(self, 0x24);
    baflag_clear(self, 0x25);
    baflag_clear(self, 0x2E);
    baflag_clear(self, 0x17);
    baflag_clear(self, 0x3A);
    func_80800424_bafpctrl(self, 0);
    func_808000DC_bafpctrl(self, 1.0f, 40.0f);
}

void func_80800704_bafpctrl(PlayerState *self) {
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];

    if (!(FPCTRL(self)->unk0 & 8)) {
        func_8010D930(0xC, func_8009E674(self, 2), NULL, D_808010A0_bafpctrl);
    }
    func_80110BF0(func_800A4CA8(self));
    func_808005FC_bafpctrl(self, sp3C);
    _ncba1p_entrypoint_6(func_800A4CA8(self), sp3C);
    if (baflag_isTrue(self, 0x25)) {
        func_80099A7C(self, sp24);
        _badrone_entrypoint_33(self, sp24);
        func_800A516C(sp30, sp24, sp3C);
    } else {
        func_800F3E84(self, sp30);
        sp30[0] = 0.0f;
        sp30[1] += 180.0f;
        sp30[2] = 0.0f;
    }
    _ncba1p_entrypoint_7(func_800A4CA8(self), sp30);
    yaw_setIdeal(self, sp30[1] + 180.0f);
    if (FPCTRL(self)->unk0 & 8) {
        yaw_applyIdeal(self);
        _ncba1p_entrypoint_12(func_800A4CA8(self), 0.01f);
    }
    baflag_set(self, 0x17);
    FPCTRL(self)->unk14 = 0;
    func_80800424_bafpctrl(self, 1);
}

void func_80800880_bafpctrl(PlayerState *self) {
    if (FPCTRL(self)->unk0 & 1) {
        _ncba1p_entrypoint_7(func_800A4CA8(self), FPCTRL(self)->unk4);
    }
}

void func_808008CC_bafpctrl(PlayerState *self) {
    f32 sp1C[3];

    func_808005FC_bafpctrl(self, sp1C);
    _ncba1p_entrypoint_6(func_800A4CA8(self), sp1C);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/func_80800904_bafpctrl.s")
#else
// NONMATCHING: regs a0/t6-t8 vs t6-t9/t1; beqzl branch-likely w/ filled delay slots vs plain beqz + or in delay slot
s32 func_80800904_bafpctrl(PlayerState *self) {
    return bakey_pressed(self, 0xB) && ability_getValue(0x16) && bafpctrl_entrypoint_6(self) && !(FPCTRL(self)->unk0 & 4);
}
#endif

s32 func_80800970_bafpctrl(PlayerState *self) {
    s32 sp24;

    sp24 = 0;
    switch (FPCTRL(self)->unk14) {
        case 1:
            if (func_80800904_bafpctrl(self) || baflag_isTrue(self, 0x24)) {
                FPCTRL(self)->unk15 = 1;
            }
            if (FPCTRL(self)->unk15 && _baeggcursor_entrypoint_2(self) == 1 && _ncba1p_entrypoint_11(func_800A4CA8(self)) < 0.25f) {
                func_80800424_bafpctrl(self, 2);
            } else if (func_80800008_bafpctrl(self) && _ncba1p_entrypoint_10(func_800A4CA8(self)) == 2) {
                sp24 = 1;
            } else if (bafpctrl_entrypoint_6(self)) {
                if (FPCTRL(self)->unk11) {
                    func_8080022C_bafpctrl(self);
                } else {
                    func_808002A4_bafpctrl(self);
                }
                func_80800880_bafpctrl(self);
                func_808008CC_bafpctrl(self);
            }
            break;
        case 2:
            func_80094AB4(self);
            if (func_80800904_bafpctrl(self) && _baeggcursor_entrypoint_2(self) == 2) {
                if (baflag_isTrue(self, 0x24)) {
                    sp24 = 1;
                } else {
                    func_80800424_bafpctrl(self, 1);
                }
            } else if (func_80800008_bafpctrl(self)) {
                sp24 = 1;
            } else if (bafpctrl_entrypoint_6(self)) {
                if (FPCTRL(self)->unk11) {
                    func_8080022C_bafpctrl(self);
                } else {
                    func_808003BC_bafpctrl(self);
                }
                func_808008CC_bafpctrl(self);
                func_80800880_bafpctrl(self);
                _baeggaim_entrypoint_3(self);
            }
            break;
    }
    func_80800114_bafpctrl(self);
    return sp24;
}

s32 bafpctrl_entrypoint_1(PlayerState *self) {
    return FPCTRL(self)->unk11;
}

s32 bafpctrl_entrypoint_2(PlayerState *self) {
    return FPCTRL(self)->unk12;
}

f32 bafpctrl_entrypoint_3(PlayerState *self) {
    return ml_map_f(FPCTRL(self)->unk18, 10.0f, 40.0f, 0.2f, 1.0f);
}

s32 bafpctrl_entrypoint_4(PlayerState *self) {
    return FPCTRL(self)->unk10;
}

s32 bafpctrl_entrypoint_5(PlayerState *self) {
    return FPCTRL(self)->unk14 == 2;
}

s32 bafpctrl_entrypoint_6(PlayerState *self) {
    return FPCTRL(self)->unk13;
}

void bafpctrl_entrypoint_7(s32 arg0) 
{
}
void bafpctrl_entrypoint_8(PlayerState *self) {
    FPCTRL(self)->unk10 = 0;
    bafpctrl_entrypoint_14(self, 1);
    ml_vec3f_clear(FPCTRL(self)->unk4);
    FPCTRL(self)->unk0 = 0;
    bafpctrl_entrypoint_9(self, 0);
    bafpctrl_entrypoint_10(self, 0);
    bafpctrl_entrypoint_13(self, 1);
    FPCTRL(self)->unk18 = 40.0f;
}

void bafpctrl_entrypoint_9(PlayerState *self, s32 arg1) {
    FPCTRL(self)->unk11 = arg1;
}

void bafpctrl_entrypoint_10(PlayerState *self, s32 arg1) {
    FPCTRL(self)->unk12 = arg1;
}

void bafpctrl_entrypoint_11(PlayerState *self, s32 arg1, s32 arg2) {
    if (arg2) {
        FPCTRL(self)->unk0 |= arg1;
    } else {
        FPCTRL(self)->unk0 &= ~arg1;
    }
}

void bafpctrl_entrypoint_12(PlayerState *self, f32 arg1[3]) {
    ml_vec3f_copy(FPCTRL(self)->unk4, arg1);
}

void bafpctrl_entrypoint_13(PlayerState *self, s32 arg1) {
    FPCTRL(self)->unk13 = arg1;
    _baeggcursor_entrypoint_6(self, arg1);
}

void bafpctrl_entrypoint_14(PlayerState *self, s32 arg1) {
    switch (FPCTRL(self)->unk10) {
        case 1:
            if (arg1 == 1) {
                return;
            }
            break;
        case 3:
            func_8080064C_bafpctrl(self);
            break;
    }
    FPCTRL(self)->unk10 = arg1;
    switch (arg1) {
        case 1:
            bafpctrl_entrypoint_9(self, 0);
            bafpctrl_entrypoint_10(self, 0);
            FPCTRL(self)->unk0 = 0;
            func_8009ADF0(self, 7, 0);
            break;
        case 2:
            func_8009ADF0(self, 7, 1);
            break;
        case 3:
            func_8009ADF0(self, 7, 1);
            func_80800704_bafpctrl(self);
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/func_80800E30_bafpctrl.s")
#else
// NONMATCHING: regs a0/t6 vs t6-t9; beqzl branch-likely w/ filled delay slots vs plain beqz + move in delay slot
s32 func_80800E30_bafpctrl(PlayerState *self) {
    return bakey_pressed(self, 0xC) && bafpctrl_entrypoint_6(self) && func_800F6774(self->unk184) && _ncba1p_entrypoint_10(func_800A4CA8(self)) != 3;
}
#endif

void bafpctrl_entrypoint_15(PlayerState *self) {
    switch (FPCTRL(self)->unk10) {
        case 1:
            break;
        case 2:
            if (func_80800E30_bafpctrl(self)) {
                bafpctrl_entrypoint_14(self, 3);
            }
            break;
        case 3:
            if (func_80800970_bafpctrl(self)) {
                bafpctrl_entrypoint_14(self, 2);
            }
            break;
    }
}

void bafpctrl_entrypoint_16(PlayerState *self, s32 arg1) {
    if (FPCTRL(self)->unk13 && FPCTRL(self)->unk10 != 3) {
        bafpctrl_entrypoint_14(self, arg1);
    }
}

void bafpctrl_entrypoint_17(PlayerState *self) {
    if (FPCTRL(self)->unk13) {
        bafpctrl_entrypoint_14(self, 1);
    }
}

void bafpctrl_entrypoint_18(PlayerState *self, s32 arg1) {
    if (arg1) {
        bafpctrl_entrypoint_14(self, 2);
        bafpctrl_entrypoint_9(self, 1);
        bafpctrl_entrypoint_10(self, 1);
        func_800947EC(self, 1, 1);
        func_800947EC(self, 2, 1);
    } else {
        bafpctrl_entrypoint_14(self, 1);
        func_800947EC(self, 1, 0);
        func_800947EC(self, 2, 0);
    }
}

void bafpctrl_entrypoint_19(PlayerState *self) {
    if (bafpctrl_entrypoint_4(self) == 3) {
        bafpctrl_entrypoint_14(self, 1);
        func_800A3544(self, 0);
        func_8009337C(self, 1);
        func_800A4EC8(self);
        _plcamera_entrypoint_0(self->unk184);
    }
}
