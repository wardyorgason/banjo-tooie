#include "bs/drone/xform.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    u8 unk1C;
    u8 pad1D[3];
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    u8 unk30;
    u8 unk31;
    u8 unk32;
} BsDroneXformData;

typedef struct {
    u8 pad0[0x18C];
    BsDroneXformData *unk18C;
} BsDroneXformState;

extern s32 D_808011F0_bsdronexform[];
void _bsdronexform_entrypoint_0();
s32 func_800BABB8(s32, s32, f32 *, f32, s32 *);
extern s32 D_8080121C_bsdronexform[];
extern s32 D_80801248_bsdronexform[];
extern s32 D_80801274_bsdronexform[];
extern s32 D_808012B8_bsdronexform[];
extern s32 D_808012D0_bsdronexform[];
extern s32 D_808012F0_bsdronexform[];
extern s32 D_80801334_bsdronexform[];
extern s32 D_8080134C_bsdronexform[];
void func_800BA3FC(s32, s32);
void func_800B5450(s32);
f32 time_getDelta(void);
void func_800961AC(BsDroneXformState *, s32);
void func_800C59F0(s32, s32, s32);
void func_8009CEE8(BsDroneXformState *);
void baflag_clear(BsDroneXformState *, s32);
void _badronemem_entrypoint_1(BsDroneXformState *);
void func_800BA930(s32, s16, s16, s16, s16, s16, s16);
void func_800BA7C4(s32, f32, f32);
s32 func_800B53A4(s32);
void func_808000E4_bsdronexform(BsDroneXformState *self);
void activePlayer_getCoords(f32 *);
f32 func_800F0F9C(f32, f32);
f32 ml_sin2f(f32);
f32 ml_cos2f();
f32 ml_mapNormal_f(f32 value, f32 min, f32 max);
f32 ml_remainder_f(f32, f32);
f32 func_80013970(f32);
f32 func_800138D0(f32);
void func_800BA75C(s32, f32 *);
void func_800BA22C(s32, s32);
void func_80800050_bsdronexform(BsDroneXformState *self, s32 arg1, f32 arg2, f32 arg3);
BsDroneXformState *character_getPlayerState(s32);
f32 func_800F1074(f32, f32);
void func_800DFF64(s32, s32, f32 *);
void _badronemem_entrypoint_0(BsDroneXformState *, s32);
void _badata_entrypoint_2(BsDroneXformState *, s32 *, s32 *);
void baanim_playForDuration_loopSmooth(BsDroneXformState *, s32, s32);
void func_8009FFD8(BsDroneXformState *, s32, s32, s32, s32);
void func_8009BA9C(BsDroneXformState *, s32);
void func_8009B94C(BsDroneXformState *, s32);
void func_8009BF5C(BsDroneXformState *, f32);
void baroll_setIdeal(BsDroneXformState *, f32);
s32 player_getTransformation(BsDroneXformState *);
s32 func_800A33F8(BsDroneXformState *);
void baflag_set(BsDroneXformState *, s32);
void func_80800758_bsdronexform(BsDroneXformState *, s32);
f32 _batimer_get(BsDroneXformState *self, s32 id);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
f32 player_getCoordVertical(BsDroneXformState *);
void baphysics_set_type(BsDroneXformState *, s32);
void _batimer_set(BsDroneXformState *, s32, f32);
void func_8009DF18(BsDroneXformState *, s32, f32, s32);
void player_getCoords(BsDroneXformState *, f32 *);
f32 *func_800A4C48(BsDroneXformState *);
void func_800CA3F4(f32 *, f32 *, f32);
s32 func_800E1610(s32, f32, f32, f32 *);
void func_8009DE38(BsDroneXformState *, s32, f32);
void func_800D5034(s32, s32);
void player_setTransformation(BsDroneXformState *, s32);
void func_80092778(BsDroneXformState *);
void _badata_entrypoint_5(BsDroneXformState *, s32 *, s32 *);

void func_80800000_bsdronexform(BsDroneXformState *self, s32 arg1, s32 arg2) {
    func_800BABB8(arg1, 0, NULL, 1.0f, D_808011F0_bsdronexform);
    func_800BA3FC(arg1, arg2);
}

void func_80800050_bsdronexform(BsDroneXformState *self, s32 arg1, f32 arg2, f32 arg3) {
    s16 a;
    s16 b;

    a = arg2 * 30.0f;
    b = arg3 * 30.0f;
    func_800BA930(arg1, a, 10, b, a, 10, b);
    func_800BA7C4(arg1, self->unk18C->unk14, self->unk18C->unk14);
}

void func_808000E4_bsdronexform(BsDroneXformState *self) {
    f32 a;
    f32 f1;
    f32 c;
    f32 sn;
    f32 t;
    f32 pos[3];

    activePlayer_getCoords(pos);
    t = self->unk18C->unk8;
    f1 = func_800F0F9C(t, 0.38f);
    sn = ml_sin2f(360.0f * f1);
    c = ml_cos2f();
    pos[0] += sn * self->unk18C->unk18;
    pos[1] += ml_mapNormal_f(func_800F0F9C(t, 1.14f), 0.0f, 130.0f);
    pos[2] += c * self->unk18C->unk18;
    func_80800050_bsdronexform(self, self->unk18C->unk4, sn, c);
    func_800BA75C(self->unk18C->unk4, pos);
    func_800BA22C(self->unk18C->unk4, 1);
    activePlayer_getCoords(pos);
    a = (1.0f - ml_remainder_f(f1 + 0.5f, 1.0f)) * 360.0f;
    pos[0] -= func_80013970(a) * self->unk18C->unk18;
    pos[1] += ml_mapNormal_f(func_800F0F9C(t, 1.14f), 130.0f, 0.0f);
    pos[2] -= func_800138D0(a) * self->unk18C->unk18;
    func_80800050_bsdronexform(self, self->unk18C->unk0, sn, c);
    func_800BA75C(self->unk18C->unk0, pos);
    func_800BA22C(self->unk18C->unk0, 1);
}

void func_808002CC_bsdronexform(BsDroneXformState *self) {
    func_800B5450(self->unk18C->unk4);
    func_800B5450(self->unk18C->unk0);
}

void func_80800304_bsdronexform(BsDroneXformState *self) {
    self->unk18C->unk0 = func_800B53A4(0x32);
    func_80800000_bsdronexform(self, self->unk18C->unk0, 0x6F7);
    self->unk18C->unk4 = func_800B53A4(0x32);
    func_80800000_bsdronexform(self, self->unk18C->unk4, 0x6F8);
    self->unk18C->unk10 = 0.0f;
    self->unk18C->unk8 = 0.0f;
    self->unk18C->unkC = 1.0f;
    self->unk18C->unk18 = 55.0f;
    self->unk18C->unk14 = 0.35f;
    self->unk18C->unk1C = 0;
}

void func_808003BC_bsdronexform(BsDroneXformState *self, f32 arg1) {
    self->unk18C->unkC = arg1;
}

void func_808003CC_bsdronexform(BsDroneXformState *self, f32 arg1) {
    self->unk18C->unk18 = arg1;
}

void func_808003DC_bsdronexform(BsDroneXformState *self, f32 arg1) {
    self->unk18C->unk14 = arg1;
}

void func_808003EC_bsdronexform(BsDroneXformState *self, s32 arg1) {
    s32 r;

    func_800BABB8(0, arg1, NULL, 1.0f, D_8080121C_bsdronexform);
    func_800BABB8(0, arg1, NULL, 1.0f, D_80801248_bsdronexform);
    r = func_800BABB8(0, arg1, NULL, 1.0f, D_80801274_bsdronexform);
    r = func_800BABB8(r, arg1, NULL, 1.0f, D_808012B8_bsdronexform);
    func_800BABB8(r, arg1, NULL, 1.0f, D_808012D0_bsdronexform);
    r = func_800BABB8(0, arg1, NULL, 1.0f, D_808012F0_bsdronexform);
    r = func_800BABB8(r, arg1, NULL, 1.0f, D_80801334_bsdronexform);
    func_800BABB8(r, arg1, NULL, 1.0f, D_8080134C_bsdronexform);
}

void func_8080051C_bsdronexform(BsDroneXformState *self) {
    self->unk18C->unk10 -= time_getDelta();
    while (self->unk18C->unk10 < 0.0f) {
        func_808000E4_bsdronexform(self);
        self->unk18C->unk8 += 0.017f * self->unk18C->unkC;
        self->unk18C->unk10 += 0.017f;
    }
}

void bsdronexform_entrypoint_0(s32 arg0, s32 arg1) {
    f32 sp4C[3];
    BsDroneXformState *ps;
    s32 i;

    ps = character_getPlayerState(arg1);
    for (i = 0; i < 3; i++) {
        sp4C[i] = func_800F1074(ps->unk18C->unk20 + ((f32)i / 3.0f) * 0.5f, 0.5f) * (ps->unk18C->unk24 * ps->unk18C->unk28) + ps->unk18C->unk24;
    }
    func_800DFF64(arg0, 3, sp4C);
}

void func_8080069C_bsdronexform(s32 arg0)
{
    func_8008C9D8(arg0,0);
}

void func_808006BC_bsdronexform(BsDroneXformState *self) {
    self->unk18C->unk20 = 0.0f;
    self->unk18C->unk24 = 1.0f;
    self->unk18C->unk28 = 0.0f;
    func_8008C9D8(self, _bsdronexform_entrypoint_0);
}

void func_80800704_bsdronexform(BsDroneXformState *self, f32 arg1) {
    self->unk18C->unk28 = arg1;
}

void func_80800714_bsdronexform(BsDroneXformState *self, f32 arg1) {
    self->unk18C->unk24 = arg1;
}

void func_80800724_bsdronexform(BsDroneXformState *self) {
    self->unk18C->unk20 += time_getDelta();
}

void func_80800758_bsdronexform(BsDroneXformState *self, s32 arg1) {
    s32 sp3C;
    s32 sp38;
    f32 sp2C[3];

    self->unk18C->unk32 = arg1;
    switch (arg1) {
    case 1:
        self->unk18C->unk1C = 1;
        self->unk18C->unk2C = player_getCoordVertical(self);
        func_808003BC_bsdronexform(self, 0.28f);
        func_808003CC_bsdronexform(self, 180.0f);
        func_808003DC_bsdronexform(self, 0.04f);
        func_80800704_bsdronexform(self, 0.05f);
        baphysics_set_type(self, 7);
        _batimer_set(self, 0, 2.8f);
        func_8009DF18(self, 0x5D2, 1.0f, 0x4E20);
        break;
    case 2:
        _batimer_set(self, 0, 0.5f);
        baphysics_set_type(self, 0xB);
        break;
    case 3:
        _batimer_set(self, 0, 0.05f);
        break;
    case 4:
        _batimer_set(self, 0, 0.8f);
        break;
    case 5:
        player_getCoords(self, sp2C);
        sp2C[1] += 30.0f;
        func_800CA3F4(func_800A4C48(self), sp2C, 80.0f);
        func_808003EC_bsdronexform(self, (s32)sp2C);
        _batimer_set(self, 0, 0.1f);
        break;
    case 6:
        player_getCoords(self, sp2C);
        func_800E1610(2, 80.0f, 0.85f, sp2C);
        func_8009DE38(self, 0x490, 1.0f);
        func_800D5034(player_getTransformation(self), func_800A33F8(self));
        player_setTransformation(self, func_800A33F8(self));
        func_80092778(self);
        _badata_entrypoint_5(self, &sp3C, &sp38);
        baanim_playForDuration_loopSmooth(self, sp3C, sp38);
        _batimer_set(self, 0, 0.1f);
        break;
    case 7:
        _batimer_set(self, 0, 0.8f);
        break;
    case 8:
        _batimer_set(self, 0, 1.0f);
        break;
    case 9:
        self->unk18C->unk1C = 0;
        _batimer_set(self, 0, 0.7f);
        baphysics_set_type(self, 7);
        break;
    }
}

void bsdronexform_entrypoint_1(BsDroneXformState *self) {
    func_800961AC(self, 1);
    func_800C59F0(0xFF, 0xFF, 0xFF);
    func_808002CC_bsdronexform(self);
    func_8080069C_bsdronexform((s32)self);
    func_8009CEE8(self);
    baflag_clear(self, 0x1B);
    _badronemem_entrypoint_1(self);
}

void bsdronexform_entrypoint_2(BsDroneXformState *self) {
    s32 sp2C;
    s32 sp28;

    _badronemem_entrypoint_0(self, 0x34);
    _badata_entrypoint_2(self, &sp28, &sp2C);
    baanim_playForDuration_loopSmooth(self, sp28, sp2C);
    func_8009FFD8(self, 1, 1, 3, 7);
    func_8009BA9C(self, 0);
    func_8009B94C(self, 0);
    func_8009BF5C(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    func_800961AC(self, 6);
    func_80800304_bsdronexform(self);
    func_808006BC_bsdronexform(self);
    self->unk18C->unk31 = player_getTransformation(self);
    self->unk18C->unk30 = func_800A33F8(self);
    baflag_set(self, 0x1B);
    self->unk18C->unk32 = 0;
    func_80800758_bsdronexform(self, 1);
}

f32 func_80800B5C_bsdronexform(BsDroneXformState *self, s32 id, f32 arg2, f32 arg3, f32 arg4) {
    return ml_map_f(_batimer_get(self, id), arg2, 0.0f, arg3, arg4);
}

s32 _batimer_decrement(BsDroneXformState *, s32);
void player_setCoordVertical(BsDroneXformState *, f32);
s32 _badata_entrypoint_34(BsDroneXformState *);
void bs_setState(BsDroneXformState *, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/drone/xform/bsdronexform_entrypoint_3.s")
#else
// NONMATCHING: sp28/sp2C spill slots 4 bytes high, ori/swc1 order, jtbl and float .rodata labels
void bsdronexform_entrypoint_3(BsDroneXformState *self) {
    s32 done;
    f32 sp2C;
    f32 sp28;

    if (self->unk18C->unk1C) {
        func_8080051C_bsdronexform(self);
    }
    func_80800724_bsdronexform(self);
    switch (self->unk18C->unk32) {
    case 1:
        done = _batimer_decrement(self, 0);
        player_setCoordVertical(self, func_80800B5C_bsdronexform(self, 0, 2.8f, 0.0f, 90.0f) + self->unk18C->unk2C);
        func_808003BC_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 2.8f, 0.28f, 1.0f));
        func_808003CC_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 2.8f, 180.0f, 55.0f));
        func_808003DC_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 2.8f, 0.04f, 0.35f));
        func_80800714_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 2.8f, 1.0f, 0.8f));
        func_80800704_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 2.8f, 0.05f, 0.4f));
        sp28 = func_80800B5C_bsdronexform(self, 0, 2.8f, 255.0f, 200.0f);
        sp2C = func_80800B5C_bsdronexform(self, 0, 2.8f, 255.0f, 80.0f);
        func_800C59F0((s32)sp28, (s32)sp2C, (s32)func_80800B5C_bsdronexform(self, 0, 2.8f, 255.0f, 80.0f));
        if (done) {
            func_80800758_bsdronexform(self, 2);
        }
        break;
    case 2:
        done = _batimer_decrement(self, 0);
        func_80800704_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 0.5f, 0.4f, 0.6f));
        if (done) {
            func_80800758_bsdronexform(self, 3);
        }
        break;
    case 3:
        done = _batimer_decrement(self, 0);
        func_80800714_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 0.05f, 0.8f, 1.2f));
        if (done) {
            func_80800758_bsdronexform(self, 4);
        }
        break;
    case 4:
        done = _batimer_decrement(self, 0);
        func_80800714_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 0.8f, 1.2f, 0.09f));
        if (done) {
            func_80800758_bsdronexform(self, 5);
        }
        break;
    case 5:
        if (_batimer_decrement(self, 0)) {
            func_80800758_bsdronexform(self, 6);
        }
        break;
    case 6:
        if (_batimer_decrement(self, 0)) {
            func_80800758_bsdronexform(self, 7);
        }
        break;
    case 7:
        done = _batimer_decrement(self, 0);
        func_80800714_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 0.8f, 0.09f, 1.0f));
        if (done) {
            func_80800758_bsdronexform(self, 8);
        }
        break;
    case 8:
        func_808003DC_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 1.0f, 0.35f, 0.03f));
        func_80800704_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 1.0f, 0.6f, 0.05f));
        sp28 = func_80800B5C_bsdronexform(self, 0, 1.0f, 200.0f, 255.0f);
        sp2C = func_80800B5C_bsdronexform(self, 0, 1.0f, 80.0f, 255.0f);
        func_800C59F0((s32)sp28, (s32)sp2C, (s32)func_80800B5C_bsdronexform(self, 0, 1.0f, 80.0f, 255.0f));
        if (_batimer_decrement(self, 0)) {
            func_80800758_bsdronexform(self, 9);
        }
        break;
    case 9:
        done = _batimer_decrement(self, 0);
        player_setCoordVertical(self, func_80800B5C_bsdronexform(self, 0, 0.7f, 90.0f, 0.0f) + self->unk18C->unk2C);
        if (done) {
            bs_setState(self, _badata_entrypoint_34(self));
        }
        break;
    }
}
#endif
