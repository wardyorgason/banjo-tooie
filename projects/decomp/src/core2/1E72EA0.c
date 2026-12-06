#include "core2/1E72EA0.h"

void ml_vec3f_copy(f32 dst[3], f32 src[3]);
s32 player_getCurrentHealth(PlayerState *);
void player_affectCurrentHealth(PlayerState *, s32);
Actor *func_80106790(Unk80132ED0 *);
void func_8009EAE8(s32);
extern s32 _badata_entrypoint_33(PlayerState *self);
extern s32 _badata_entrypoint_20(PlayerState *self);
extern s32 _badata_entrypoint_26(PlayerState *self);
f32 yaw_get(PlayerState *self);
void player_getCoords(PlayerState *, f32[3]);
void func_800A34AC(PlayerState *, f32[3]);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_clear(f32[3]);
s32 func_8009E7C8(PlayerState *, s32);
s32 player_getTransformation(PlayerState *);
s16 func_8009E6EC(PlayerState *);
int baflag_isFalse(PlayerState *self, s32 id);
int bastatetimer_isDone(PlayerState *self, s32 arg1);
s32 func_8008E9AC(PlayerState *);
void func_8008F6B8(PlayerState *, s32);
void _bahold_entrypoint_4(PlayerState *);
void bs_setState(PlayerState *, s32);
void func_8009E830(PlayerState *, s32);
void func_800A34CC(PlayerState *self, s32 arg1);
void func_800EC398(Unk80132ED0 *arg0, f32 *arg1);
void activePlayer_getCoords(f32 *);
f32 func_80090010(void);
void func_800EFCD8(f32[3], f32, f32);

s32 func_800995B0(void) {
    return sizeof(BaUnknownC0);
}

void func_800995B8(PlayerState *self, s32 arg1)
{
    f32 sp34[3];
    f32 sp28[3];

    func_800A34CC(self, 1);
    switch (arg1) {
    case 0:
        func_800EC398(self->unkC0->unk14, sp34);
        func_800A34AC(self, sp34);
        break;
    case 1:
        func_800A34AC(self, self->unkC0->unk8);
        break;
    case 2:
        activePlayer_getCoords(sp34);
        func_800EFCD8(sp28, func_80090010(), 100.0f);
        sp28[1] = 0.0f;
        sp34[0] += sp28[0];
        sp34[1] += sp28[1];
        sp34[2] += sp28[2];
        func_800A34AC(self, sp34);
        func_800A34CC(self, self->unkC0->unk1C);
        break;
    case 3:
        func_800A34AC(self, self->unkC0->unk8);
        break;
    }
}

s32 func_800996E0(PlayerState *self)
{
    s32 hp = player_getCurrentHealth(self);

    if (hp < 2) {
        player_affectCurrentHealth(self, -hp);
        return 0;
    }
    player_affectCurrentHealth(self, 1 - hp);
    return 1;
}

s32 func_80099730(PlayerState *self, s32 arg1)
{
    func_8009AD20(self, 0xD);
    func_800995B8(self, 2);
    if (arg1) {
        func_800996E0(self);
    } else {
        player_affectCurrentHealth(self, -1);
    }
    if (player_getCurrentHealth(self)) {
        return _badata_entrypoint_26(self);
    } else {
        return _badata_entrypoint_20(self);
    }
}

void func_800997BC(PlayerState *self)
{
    f32 sp2C[3];
    f32 sp20[3];

    player_getCoords(self, sp20);
    ml_vec3f_getVecFromYaw(sp2C, yaw_get(self), 100.0f);
    sp20[0] += sp2C[0];
    sp20[1] += sp2C[1];
    sp20[2] += sp2C[2];
    func_800A34AC(self, sp20);
    player_affectCurrentHealth(self, -1);
}

s32 func_80099840(PlayerState *self, s32 arg1)
{
    s32 hp = player_getCurrentHealth(self);
    s32 cond = (arg1 == 0) && (hp != 0);

    if (cond) {
        return _badata_entrypoint_26(self);
    } else {
        return _badata_entrypoint_20(self);
    }
}

void func_8009989C(PlayerState *self, s32 arg1)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (arg1 == self->unkC0->unk28[i].unk24) {
            return;
        }
    }
    for (i = 0; i < 5; i++) {
        if (self->unkC0->unk28[i].unk24 == 0) {
            self->unkC0->unk28[i].unk24 = arg1;
            self->unkC0->unk28[i].unk18 = self->unkC0->unk18;
            self->unkC0->unk28[i].unk0 = self->unkC0->unk0;
            self->unkC0->unk28[i].unk4 = self->unkC0->unk4;
            self->unkC0->unk28[i].unk14 = self->unkC0->unk14;
            ml_vec3f_copy(self->unkC0->unk28[i].unk8, self->unkC0->unk8);
            return;
        }
    }
}

void func_80099970(PlayerState *self)
{
    s32 i;
    s32 tmp;

    for (i = 0; i < 5; i++) {
        if (self->unkC0->unk28[i].unk24) {
            func_8009ACF4(self, self->unkC0->unk28[i].unk0);
            func_8009AD04(self, self->unkC0->unk28[i].unk4);
            func_8009AD14(self, self->unkC0->unk28[i].unk14);
            func_8009AD20(self, self->unkC0->unk28[i].unk18);
            func_8009AD44(self, self->unkC0->unk28[i].unk8);
            tmp = self->unkC0->unk28[i].unk24;
            self->unkC0->unk28[i].unk24 = 0;
            func_8009E7C8(self, tmp);
            return;
        }
    }
}

f32 func_80099A34(PlayerState *self) {
    return self->unkC0->unk0;
}

f32 func_80099A40(PlayerState *self) {
    return self->unkC0->unk4;
}

Unk80132ED0* func_80099A4C(PlayerState *self) {
    return self->unkC0->unk14;
}

s32 func_80099A58(PlayerState *self) {
    return self->unkC0->unk18;
}

s32 func_80099A64(PlayerState *self) {
    return self->unkC0->unk1C;
}

s32 func_80099A70(PlayerState *self) {
    return self->unkC0->unk20;
}


#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E72EA0/func_80099A7C.s")
#else
// NONMATCHING: sw ra scheduled earlier than the original (scheduling only)
void func_80099A7C(PlayerState *self, f32 arg1[3]) {
    ml_vec3f_copy(arg1, self->unkC0->unk8);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E72EA0/func_80099AA8.s")
#else
// NONMATCHING: jump table labels (.rodata vs jtbl_) and branch relocs to .L labels only
void func_80099AA8(PlayerState *self) {
    s32 v;

    v = func_8009E6EC(self);
    switch (v) {
    case 0xF:
    case 0x13:
    case 0x26:
    case 0x2A:
    case 0x30:
        func_8009989C(self, v);
        goto common;
    case 0x27:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x4D:
    case 0x62:
    case 0x63:
    case 0x6B:
    case 0x6C:
    case 0x7C:
    case 0x7D:
    case 0x81:
    case 0x89:
    case 0x91:
    case 0x98:
    case 0x9A:
        func_80099B94(self);
        return;
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x28:
    case 0x29:
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
    case 0x5A:
    case 0x5B:
    case 0x5C:
    case 0x5D:
    case 0x5E:
    case 0x5F:
    case 0x60:
    case 0x61:
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
    case 0x6D:
    case 0x6E:
    case 0x6F:
    case 0x70:
    case 0x71:
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
    case 0x76:
    case 0x77:
    case 0x78:
    case 0x79:
    case 0x7A:
    case 0x7B:
    case 0x7E:
    case 0x7F:
    case 0x80:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x87:
    case 0x88:
    case 0x8A:
    case 0x8B:
    case 0x8C:
    case 0x8D:
    case 0x8E:
    case 0x8F:
    case 0x90:
    case 0x92:
    case 0x93:
    case 0x94:
    case 0x95:
    case 0x96:
    case 0x97:
    case 0x99:
    default:
    common:
        func_8009E830(self, 1);
        bs_setState(self, 0);
        break;
    }
}
#endif

s32 func_80099B54(PlayerState *self)
{
    func_8009EAE8(func_80106790(func_80099A4C(self))->unk6C_9);
    return _badata_entrypoint_33(self);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E72EA0/func_80099B94.s")
#else
// NONMATCHING: stack frame/spill slots, register allocation and scheduling, case 12 and case 149 instruction selection, case 21 branch layout, jump table label
s32 bs_getCurrentState(PlayerState *);
int baflag_isTrue(PlayerState *, s32);
void baflag_set(PlayerState *, s32);
void baflag_clear(PlayerState *, s32);
s32 _badrone_entrypoint_24(PlayerState *);
s32 _badrone_entrypoint_28(PlayerState *);
s32 _badrone_entrypoint_17(PlayerState *);
s32 _badrone_entrypoint_19(PlayerState *);
s32 _badrone_entrypoint_21(PlayerState *);
s32 _badrone_entrypoint_26(PlayerState *);
s32 _badrone_entrypoint_27(PlayerState *);
s32 _badrone_entrypoint_20(PlayerState *, f32 *, s32);
s32 _badrone_entrypoint_22(PlayerState *, f32 *);
s32 _badrone_entrypoint_18(PlayerState *, Unk80132ED0 *);
void _bafpctrl_entrypoint_11(PlayerState *, s32, s32);
void _bafpctrl_entrypoint_13(PlayerState *, s32);
s32 _bafpctrl_entrypoint_4(PlayerState *);
void _bafpctrl_entrypoint_19(PlayerState *);
s32 func_8009E71C(PlayerState *, s32);
s32 func_8008DD90(PlayerState *);
s32 func_800A3404(PlayerState *);
void func_8009337C(PlayerState *, s32);
s32 func_8008DAA8(PlayerState *);
s32 func_8008DD70(PlayerState *);
s32 func_800A9420(s32);
s32 _character_findCharOfTransform(s32);
void func_800F7B9C(s32, s32);
s32 func_8008E124(PlayerState *);
s32 func_8009E674(PlayerState *, s32);
extern s32 _badata_entrypoint_24(PlayerState *);
extern s32 _badata_entrypoint_27(PlayerState *);
extern s32 _badata_entrypoint_29(PlayerState *);
extern s32 _badata_entrypoint_31(PlayerState *);
extern s32 _badata_entrypoint_32(PlayerState *);
extern s32 _badata_entrypoint_34(PlayerState *);
s32 player_inWater(PlayerState *);
void _babounce_entrypoint_7(PlayerState *, Unk80132ED0 *);
s32 character_includedInTransformMask(s32, s32);
void _bacough_entrypoint_4(PlayerState *, s32);
void _basudie_entrypoint_1(PlayerState *);
void _basudie_entrypoint_0(PlayerState *);
s32 func_8009F354(PlayerState *);
void _bababykaz_entrypoint_14(PlayerState *);
void _baduo_entrypoint_7(PlayerState *, s32);
void _baduo_entrypoint_8(PlayerState *, f32 *);
void _baduo_entrypoint_9(PlayerState *, f32);
void _baduo_entrypoint_10(PlayerState *, s32);
void _baduo_entrypoint_11(PlayerState *, s32);
void _baduo_entrypoint_15(PlayerState *, f32 *);
void _baduo_entrypoint_17(PlayerState *, f32 *);
void _baduo_entrypoint_18(PlayerState *, f32 *);
void _baduo_entrypoint_19(PlayerState *);
void _baduo_entrypoint_20(PlayerState *, f32 *, f32);
void func_80094430(PlayerState *, f32);
void _bashoes_entrypoint_12(PlayerState *, f32);
s32 func_8009CA70(PlayerState *, s32, s32);
void func_800A391C(PlayerState *, f32);
void _suegg_entrypoint_6(Unk80132ED0 *, f32 *, s32 *);
s32 _gcegg_entrypoint_7(s32);
s32 func_8009BD44(PlayerState *);
s32 func_8010114C(Unk80132ED0 *, s32, s32);
s32 func_8008E974(PlayerState *);
s32 event_sendToActorsOfType(s32, s32, s32);
s32 func_800A3970(PlayerState *, s32);
void func_800F911C(s32);
void func_800A0CF4(PlayerState *, s32);
void player_setTransformation(PlayerState *, s32);
void func_800A3904(PlayerState *, s32);
s32 player_isSplitUp(PlayerState *);
void func_8009EC08(s16 *, s16 *);
void func_8009EB24(s16, s16);
void func_8009EBD0(void);
void func_800A05DC(PlayerState *);
s32 activePlayer_getTransformation(void);
s32 func_8009CC68(PlayerState *, s32);
int player_isStable(PlayerState *);
s32 func_8008D630(PlayerState *);
s32 func_8009CBDC(PlayerState *, s32);
s32 func_800F40EC(PlayerState *);
void baphysics_set_target_horizontal_velocity(PlayerState *, f32);
void func_8009BA9C(PlayerState *, f32 *);
void func_80094574(PlayerState *, s32);
void _basquash_entrypoint_3(PlayerState *, s32);
void _bsfirstp_entrypoint_26(PlayerState *);
void func_800A3544(PlayerState *, s32);
void func_8008ED88(PlayerState *, f32 *, Unk80132ED0 *);
void _bainvisible_entrypoint_5(PlayerState *, f32);
s32 _badeathmatch_entrypoint_4(s32);
void _badeathmatch_entrypoint_5(PlayerState *, s32, s32);
void func_800956B8(PlayerState *);

void func_80099B94(PlayerState *self) {
    s32 a;
    s32 b;
    s32 st;
    s32 x;
    s32 t;
    Unk80132ED0 *obj;
    f32 s48[3];
    s32 s44;
    s16 s38;
    s16 s3A;
    s16 s3C;
    s16 s3E;

    a = 1;
    b = 0;
    st = bs_getCurrentState(self);
    switch (func_8009E6EC(self)) {
    case 57:
        baflag_set(self, 0x25);
        baflag_set(self, 0x2E);
        baflag_set(self, 0x24);
        b = _badrone_entrypoint_24(self);
        a = 2;
        break;
    case 94:
        baflag_set(self, 0x25);
        baflag_set(self, 0x3A);
        baflag_set(self, 0x24);
        _bafpctrl_entrypoint_11(self, 6, 1);
        b = _badrone_entrypoint_24(self);
        a = 2;
        break;
    case 105:
        baflag_set(self, 0x24);
        if (func_8009E71C(self, 9) != 0) {
            baflag_set(self, 0x2F);
            baflag_set(self, 0x30);
            _bafpctrl_entrypoint_11(self, 0xE, 1);
            a = 2;
        } else {
            b = _badrone_entrypoint_24(self);
            a = 2;
        }
        break;
    case 10:
        a = 2;
        b = _badrone_entrypoint_28(self);
        break;
    case 81:
        if (func_8008DD90(self) != 0) {
            break;
        }
        func_8009AD20(self, 1);
    case 106:
        x = func_80099A58(self);
        if (x != 0) {
            player_affectCurrentHealth(self, -x);
        }
        if (player_getCurrentHealth(self) == 0) {
            b = func_80099840(self, 1);
            a = 2;
        } else {
            b = _badrone_entrypoint_17(self);
            a = 2;
        }
        break;
    case 82:
        x = func_80099A58(self);
        if (x != 0) {
            player_affectCurrentHealth(self, -x);
        }
        if (player_getCurrentHealth(self) == 0) {
            b = func_80099840(self, 1);
            a = 2;
        } else {
            b = _badrone_entrypoint_20(self, self->unkC0->unk8, 2);
            a = 2;
        }
        break;
    case 111:
        b = _badrone_entrypoint_18(self, self->unkC0->unk14);
        a = 2;
        break;
    case 107:
        _bafpctrl_entrypoint_13(self, 0);
        if (func_800A3404(self) != 0) {
            func_8009337C(self, 1);
        }
        if (func_8008DAA8(self) != 0) {
            if (player_getTransformation(self) != 0x11) {
                if (func_8008DD70(self) == 0) {
                    if (func_800A9420(self->unk184) == 0) {
                        x = _character_findCharOfTransform(0x11);
                        if (x != -1) {
                            func_800F7B9C(x, 0x94);
                        }
                    }
                }
            }
        }
        a = 2;
        break;
    case 108:
        _bafpctrl_entrypoint_13(self, 1);
        if (func_800A3404(self) != 0) {
            func_8009337C(self, 0);
        }
        if (func_8008E124(self) == 0) {
            if (func_8009E674(self, 0x10) == 0) {
                if (func_8009E674(self, 8) == 0) {
                    if (_bafpctrl_entrypoint_4(self) == 3) {
                        _bafpctrl_entrypoint_19(self);
                    }
                }
            }
        }
        a = 2;
        break;
    case 93:
        if (self->unkC0->unk18 != 0) {
            baflag_set(self, 0x39);
        } else {
            baflag_clear(self, 0x39);
        }
        a = 2;
        break;
    case 47:
        b = _badrone_entrypoint_20(self, self->unkC0->unk8, 1);
        a = 2;
        break;
    case 146:
        player_affectCurrentHealth(self, -1);
        b = _badrone_entrypoint_20(self, self->unkC0->unk8, 1);
        a = 2;
        break;
    case 36:
        if (func_8008DD90(self) != 0) {
            break;
        }
        func_800995B8(self, 0);
        b = _badata_entrypoint_27(self);
        a = 2;
        break;
    case 35:
        if (func_8008DD90(self) != 0) {
            break;
        }
        func_800995B8(self, 1);
        b = _badata_entrypoint_27(self);
        a = 2;
        break;
    case 45:
    case 152:
        func_800995B8(self, 3);
        if (player_inWater(self) != 0) {
            if (func_8009E71C(self, 0xB) != 0) {
                b = 0xA2;
                a = 2;
                break;
            }
        }
        b = _badata_entrypoint_27(self);
        a = 2;
        break;
    case 137:
        _babounce_entrypoint_7(self, self->unkC0->unk14);
        a = 2;
        break;
    case 104:
        func_800995B8(self, 3);
        b = _badrone_entrypoint_22(self, self->unkC0->unk8);
        a = 2;
        break;
    case 69:
        if (character_includedInTransformMask(self->unk184, 0x201) != 0) {
            b = 0x120;
            a = 2;
            break;
        }
        b = func_80099840(self, 1);
        a = 2;
        break;
    case 87:
        _bacough_entrypoint_4(self, 1);
        a = 2;
        break;
    case 86:
        _bacough_entrypoint_4(self, 2);
        a = 2;
        break;
    case 68:
        b = 0x11F;
        a = 2;
        break;
    case 19:
        player_affectCurrentHealth(self, -999);
    case 11:
        func_800997BC(self);
        b = func_80099840(self, 0);
        a = 2;
        break;
    case 38:
        player_affectCurrentHealth(self, -999);
        _basudie_entrypoint_1(self);
        _basudie_entrypoint_0(self);
        a = 2;
        break;
    case 25:
        b = func_8009F354(self);
        a = 2;
        break;
    case 17:
        b = 0x54;
        a = 2;
        break;
    case 77:
        _bababykaz_entrypoint_14(self);
        a = 2;
        break;
    case 124:
        b = _badrone_entrypoint_19(self);
        a = 2;
        break;
    case 76:
        _baduo_entrypoint_15(self, self->unkC0->unk8);
        a = 2;
        break;
    case 62:
        _baduo_entrypoint_17(self, self->unkC0->unk8);
        a = 2;
        break;
    case 60:
        _baduo_entrypoint_18(self, self->unkC0->unk8);
        a = 2;
        break;
    case 63:
        _baduo_entrypoint_20(self, self->unkC0->unk8, self->unkC0->unk0);
        a = 2;
        break;
    case 95:
        func_80094430(self, self->unkC0->unk0);
        a = 2;
        break;
    case 43:
        baflag_set(self, 0x38);
        _bashoes_entrypoint_12(self, self->unkC0->unk0);
        if (func_8009CA70(self, st, 0x40) == 0) {
            b = func_8009F354(self);
        }
        a = 2;
        break;
    case 41:
        baflag_set(self, 0x37);
        _bashoes_entrypoint_12(self, self->unkC0->unk0);
        if (func_8009CA70(self, st, 0x40) == 0) {
            b = func_8009F354(self);
        }
        a = 2;
        break;
    case 26:
        baflag_set(self, 0x10);
        _bashoes_entrypoint_12(self, self->unkC0->unk0);
        if (func_8009CA70(self, st, 0x40) == 0) {
            b = func_8009F354(self);
        }
        a = 2;
        break;
    case 27:
        baflag_set(self, 0xE);
        func_800A391C(self, self->unkC0->unk0);
        b = func_8009F354(self);
        a = 2;
        break;
    case 71:
        obj = func_80099A4C(self);
        _suegg_entrypoint_6(obj, s48, &s44);
        x = _gcegg_entrypoint_7(s44);
        func_8009AD20(self, x + 2);
        if (func_8009BD44(self) == 3) {
            break;
        }
        if (func_8008DD90(self) != 0) {
            break;
        }
        func_800995B8(self, 0);
        if (func_8010114C(obj, 0x1C, self->unk184) != 1) {
            player_affectCurrentHealth(self, -1);
        }
        b = func_80099840(self, 0);
        a = 2;
        break;
    case 31:
        if (func_8009BD44(self) == 3) {
            break;
        }
        if (func_8008DD90(self) != 0) {
            break;
        }
        if (func_8008E974(self) == 0) {
            break;
        }
    case 49:
        func_800995B8(self, 2);
        player_affectCurrentHealth(self, -1);
        b = func_80099840(self, 0);
        a = 2;
        break;
    case 33:
        if (func_8009BD44(self) == 3) {
            break;
        }
        if (func_8008DD90(self) != 0) {
            break;
        }
    case 51:
        func_800995B8(self, 0);
        if (func_8010114C(self->unkC0->unk14, 0x1C, self->unk184) != 1) {
            player_affectCurrentHealth(self, -1);
        }
        b = func_80099840(self, 0);
        a = 2;
        break;
    case 78:
        if (func_8009BD44(self) == 3) {
            break;
        }
        func_800995B8(self, 1);
        x = func_80099A58(self);
        player_affectCurrentHealth(self, -x);
        if (self->deathmatch != 0) {
            if (player_getCurrentHealth(self) == 0) {
                event_sendToActorsOfType(0x2C4, 0x70, func_80099A70(self) | (self->unk184 << 4));
            }
            if (player_getTransformation(self) == 6) {
                b = _badata_entrypoint_26(self);
                a = 2;
                break;
            }
            b = func_80099840(self, 0);
            a = 2;
            break;
        } else {
            b = func_80099840(self, 0);
            a = 2;
            break;
        }
    case 32:
        if (func_8009BD44(self) == 3) {
            break;
        }
        func_800995B8(self, 1);
        player_affectCurrentHealth(self, -1);
        b = func_80099840(self, 0);
        a = 2;
        break;
    case 46:
        func_800995B8(self, 3);
        player_affectCurrentHealth(self, -1);
        b = func_80099840(self, 0);
        a = 2;
        break;
    case 145:
        b = _badrone_entrypoint_21(self);
        a = 2;
        break;
    case 64:
        _baduo_entrypoint_11(self, 1);
        a = 2;
        break;
    case 132:
        if (func_800A3970(self, self->unkC0->unk18) != 0) {
            a = 2;
        }
        break;
    case 20:
        b = 5;
        a = 2;
        break;
    case 96:
        func_800F911C(1);
        _baduo_entrypoint_7(self, 1);
        func_800A0CF4(self, 1);
        player_setTransformation(self, 1);
        func_800A3904(self, 1);
        break;
    case 53:
        baflag_set(self, 0x1A);
        b = func_8009F354(self);
        a = 2;
        break;
    case 4:
    case 5:
        _baduo_entrypoint_10(self, 0);
        _baduo_entrypoint_11(self, 0);
        a = 2;
        break;
    case 58:
        if (player_isSplitUp(self) != 0) {
            _baduo_entrypoint_11(self, 1);
            a = 2;
            break;
        }
        _baduo_entrypoint_8(self, self->unkC0->unk8);
        _baduo_entrypoint_9(self, self->unkC0->unk0 + 180.0f);
        _baduo_entrypoint_10(self, 1);
        a = 2;
        break;
    case 59:
        if (player_isSplitUp(self) == 0) {
            break;
        }
        _baduo_entrypoint_11(self, 1);
        _baduo_entrypoint_8(self, self->unkC0->unk8);
        a = 2;
        break;
    case 65:
        _baduo_entrypoint_11(self, 0);
        a = 2;
        break;
    case 149:
        func_8009EC08(&s3C, &s38);
        s3E = func_80099A58(self);
        s3A = func_80099A64(self);
        if (s3C != s3E || s38 != s3A) {
            func_8009EB24(s3E, s3A);
        }
        a = 2;
        break;
    case 150:
        func_8009EBD0();
        a = 2;
        break;
    case 151:
        func_800A05DC(self);
        a = 2;
        break;
    case 39:
        b = func_80099B54(self);
        a = 2;
        break;
    case 52:
        b = _badrone_entrypoint_26(self);
        a = 2;
        break;
    case 12:
        t = activePlayer_getTransformation();
        x = (t != 1 && t != 10);
        if (func_8009CC68(self, x) != 0) {
            break;
        }
        if (x != 0) {
            break;
        }
        if (baflag_isTrue(self, 0xF) != 0) {
            break;
        }
        if (player_isStable(self) != 0) {
            break;
        }
        b = 0x4F;
        a = 2;
        break;
    case 61:
        _baduo_entrypoint_19(self);
        a = 2;
        break;
    case 30:
        if (func_8008D630(self) != 0) {
            a = 2;
            b = _badata_entrypoint_29(self);
        }
        break;
    case 29:
        if (func_8008D630(self) != 0) {
            a = 2;
            b = _badata_entrypoint_31(self);
        }
        break;
    case 28:
        if (func_8008D630(self) != 0) {
            a = 2;
            b = _badata_entrypoint_32(self);
        }
        break;
    case 21:
        a = 2;
        if (func_8009CBDC(self, st) == 9) {
            b = 0x24;
        } else {
            switch (func_800F40EC(self)) {
            case 0:
                if (player_isStable(self) != 0) {
                    b = _badata_entrypoint_34(self);
                } else {
                    b = _badata_entrypoint_24(self);
                }
                break;
            case 1:
                b = 0x2D;
                break;
            case 2:
                b = 0x2B;
                break;
            default:
                break;
            }
        }
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        func_8009BA9C(self, 0);
        break;
    case 37:
        a = 2;
        b = _badata_entrypoint_32(self);
        break;
    case 147:
        _bafpctrl_entrypoint_19(self);
        a = 2;
        break;
    case 138:
        func_80094574(self, self->unkC0->unk18);
        a = 2;
        break;
    case 56:
        a = 2;
        b = 0xB5;
        break;
    case 89:
        _basquash_entrypoint_3(self, 1);
        b = func_80099730(self, 0);
        break;
    case 90:
        _basquash_entrypoint_3(self, 1);
        b = func_80099730(self, 1);
        break;
    case 154:
        _basquash_entrypoint_3(self, 1);
        break;
    case 91:
        _basquash_entrypoint_3(self, 2);
        b = func_80099730(self, 0);
        break;
    case 92:
        _basquash_entrypoint_3(self, 2);
        b = func_80099730(self, 1);
        break;
    case 15:
        baflag_set(self, 6);
        b = func_8009F354(self);
        a = 2;
        break;
    case 48:
        player_affectCurrentHealth(self, -999);
        baflag_set(self, 6);
        b = func_8009F354(self);
        a = 2;
        break;
    case 55:
        b = _badrone_entrypoint_27(self);
        a = 2;
        break;
    case 42:
        a = 2;
        b = func_8009F354(self);
        baflag_set(self, 0x14);
        break;
    case 73:
        baflag_set(self, 2);
        a = 2;
        break;
    case 74:
        baflag_set(self, 1);
        a = 2;
        break;
    case 97:
        _bsfirstp_entrypoint_26(self);
        return;
    case 139:
        b = 0x42;
        a = 2;
        break;
    case 98:
        func_800A3544(self, 1);
        func_8009337C(self, 0);
        a = 2;
        break;
    case 99:
        func_800A3544(self, 0);
        func_8009337C(self, 1);
        a = 2;
        break;
    case 102:
        func_8008ED88(self, self->unkC0->unk8, self->unkC0->unk14);
        a = 2;
        break;
    case 103:
        _bainvisible_entrypoint_5(self, self->unkC0->unk0);
        a = 2;
        break;
    case 125:
        if (self->deathmatch != 0) {
            x = _badeathmatch_entrypoint_4(self->unkC0->unk18);
            _badeathmatch_entrypoint_5(self, x, self->unkC0->unk1C);
        } else {
            inventory_addValue(self->unkC0->unk18, self->unkC0->unk1C);
        }
        a = 2;
        break;
    case 140:
        func_800956B8(self);
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 13:
    case 14:
    case 16:
    case 18:
    case 22:
    case 23:
    case 24:
    case 34:
    case 40:
    case 44:
    case 50:
    case 54:
    case 66:
    case 67:
    case 70:
    case 72:
    case 75:
    case 79:
    case 80:
    case 83:
    case 84:
    case 85:
    case 88:
    case 100:
    case 101:
    case 109:
    case 110:
    case 112:
    case 113:
    case 114:
    case 115:
    case 116:
    case 117:
    case 118:
    case 119:
    case 120:
    case 121:
    case 122:
    case 123:
    case 126:
    case 127:
    case 128:
    case 129:
    case 130:
    case 131:
    case 133:
    case 134:
    case 135:
    case 136:
    case 141:
    case 142:
    case 143:
    case 144:
    case 148:
    case 153:
    default:
        break;
    }
    func_8009E830(self, a);
    bs_setState(self, b);
}
#endif

void func_8009AB78(PlayerState *self)
{
    s32 transform;
    s32 sp28;
    s32 sp24;

    transform = player_getTransformation(self);
    sp28 = 1;
    sp24 = 0;
    switch (func_8009E6EC(self)) {
    case 0x12:
        if (baflag_isFalse(self, 0xF) && bastatetimer_isDone(self, 0)) {
            if (transform == 1 || transform == 10) {
                sp28 = 2;
                func_8008F6B8(self, func_8008E9AC(self));
            }
        }
        break;
    case 8:
        sp24 = 0x3C;
        sp28 = 2;
        break;
    default:
        _bahold_entrypoint_4(self);
        func_80099B94(self);
        return;
    }
    bs_setState(self, sp24);
    func_8009E830(self, sp28);
}

void func_8009AC6C(PlayerState *self)
{
    s32 i;

    self->unkC0->unk18 = 0;
    self->unkC0->unk14 = NULL;
    ml_vec3f_clear(self->unkC0->unk8);
    for (i = 0; i < 5; i++) {
        self->unkC0->unk28[i].unk24 = 0;
    }
}

void func_8009ACF4(PlayerState* arg0, f32 arg1) {
    arg0->unkC0->unk0 = arg1;
}
void func_8009AD04(PlayerState* arg0, f32 arg1) {
    arg0->unkC0->unk4 = arg1;
}

void func_8009AD14(PlayerState* arg0, Unk80132ED0* arg1) {
    arg0->unkC0->unk14 = arg1;
}

void func_8009AD20(PlayerState* arg0, s32 arg1) {
    arg0->unkC0->unk18 = arg1;
}

void func_8009AD2C(PlayerState* arg0, s32 arg1) {
    arg0->unkC0->unk1C = arg1;
}

void func_8009AD38(PlayerState* arg0, s32 arg1) {
    arg0->unkC0->unk20 = arg1;
}

s32 func_8009AD44(PlayerState *self, f32 src[3])
{
    ml_vec3f_copy(self->unkC0->unk8, src);
}
