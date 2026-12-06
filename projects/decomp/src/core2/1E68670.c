#include "core2/1E68670.h"

void func_8008EEC4(PlayerState *, f32 *, f32, s32);
void func_80109C4C(f32 *, f32, s32, void *, s32, Unk80132ED0 *, s32);
void func_800A3514(PlayerState *, f32 *);
void func_800F49A8(s32, s32);
void func_8008F62C(s32, s32);

s32 func_8008ED80(void)
{
	return 0x1;
}

void func_8008ED88(PlayerState *self, s32 arg1, Unk80132ED0 *arg2) {
    Actor *actor;

    actor = func_80106790(arg2);
    func_800F497C(self->unk184);
    func_800F49A8(self->unk184, 1);
    func_800F49D4(self->unk184, func_8010D5DC, (s32)actor->unk0);
    func_800F4A58(self->unk184, (s32)actor->position, 500.0f);
}

s32 func_8008EE04(s32 arg0, s32 arg1) {
	if (arg0 != 0)
	{
		return arg1;
	}
	return 0;
}

s32 func_8008EE1C(Actor *arg0, s32 arg1) {
    switch (bs_getCurrentState(character_getPlayerState(arg1))) {
        case 0xF:
            return arg0->unk74_19 == 0;
        case 0x13:
            return arg0->unk74_16 == 0;
        default:
            return 1;
    }
}

void func_8008EE88(PlayerState *self, f32 arg1) {
    f32 sp1C[3];

    player_getCoords(self, sp1C);
    func_8008EEC4(self, sp1C, arg1, 0x270);
}

void func_8008EEC4(PlayerState *self, f32 *arg1, f32 arg2, s32 arg3) {
    func_800CB840(1, self->unk184);
    func_80109C4C(arg1, arg2, 2, func_8008EE1C, self->unk184, func_8008E938(self), arg3);
    func_800CB870();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E68670/func_8008EF3C.s")
#else
// NONMATCHING: stack frame (two fewer spill slots), register allocation, case 11 branch layout, jump table labels
s32 _bstrexsmall_entrypoint_7(PlayerState *, f32 *);
s32 _bstrexlarge_entrypoint_7(PlayerState *, f32 *);

s32 func_8008EF3C(PlayerState *self, s32 arg1) {
    s32 state;
    s32 t;
    s32 u;

    state = bs_getCurrentState(self);
    switch (player_getTransformation(self)) {
    case 2:
        return func_8008EE04(baflag_isTrue(self, 0x3C), 9);
    case 13:
        if (state == 0xF7) {
            return func_8008EE04(baflag_isTrue(self, 0x2C), 0xF);
        }
        return 0;
    case 14:
        if (state == 0xFC) {
            return func_8008EE04(baflag_isTrue(self, 0x2B), 0xE);
        }
        if (state == 0xFB) {
            return func_8008EE04(baflag_isTrue(self, 0x2D), 0x10);
        }
        return 0;
    case 15:
        if (state == 0x10E) {
            return func_8008EE04(baflag_isTrue(self, 0x32), 0x11);
        }
        return 0;
    case 16:
        return 0x12;
    case 11:
        if (state == 0xC2 || state == 0xC4) {
            return func_8008EE04(baflag_isTrue(self, 0x36), 0x15);
        }
        if (state == 0x18A || state == 0x18B) {
            return 0x19;
        }
        if (baflag_isTrue(self, 0x35) != 0) {
            if (arg1 != 0) {
                if (func_8008DC90(self, func_80106790((Unk80132ED0 *)arg1)->position, 90.0f) != 0) {
                    return 0x14;
                }
                return 0;
            }
            return 0x14;
        }
        return 0;
    case 9:
        t = baflag_isTrue(self, 0x3B);
        u = func_8008E92C(self) == 0;
        if (t != 0 && u != 0) {
            return 0x16;
        }
        return 0;
    case 18:
        if (arg1 != 0) {
            if (_bstrexsmall_entrypoint_7(self, func_80106790((Unk80132ED0 *)arg1)->position) != 0) {
                return 0x18;
            }
        }
        return 0;
    case 19:
        if (arg1 != 0) {
            if (_bstrexlarge_entrypoint_7(self, func_80106790((Unk80132ED0 *)arg1)->position) != 0) {
                return 0x17;
            }
        }
        return 0;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
    case 12:
    case 17:
    default:
        if (**(u8 **)self->pad18 != 0) {
            return 3;
        }
        switch (state) {
        case 0x189:
            return func_8008EE04(baflag_isTrue(self, 0x3E), 0xD);
        case 0xE4:
            return func_8008EE04(baflag_isTrue(self, 0x28), 0xC);
        case 0xA9:
            return 5;
        case 0xB6:
            return func_8008EE04(baflag_isTrue(self, 0x22), 0xB);
        case 15:
            return func_8008EE04(baflag_isTrue(self, 0x21), 1);
        case 19:
            return func_8008EE04(baflag_isTrue(self, 0x20), 2);
        case 0xB4:
            return func_8008EE04(baflag_isTrue(self, 0x20), 2);
        case 42:
            return func_8008EE04(baflag_isTrue(self, 0x1C), 3);
        case 6:
            if (arg1 != 0) {
                if (func_8008DAE8(self, func_80106790((Unk80132ED0 *)arg1)->position, 90.0f) == 0) {
                    return 0;
                }
            }
            t = func_8008EE04(baflag_isTrue(self, 0x1F), 4);
            if (t != 0) {
                return t;
            }
            return 8;
        case 17:
            if (arg1 != 0) {
                if (func_8008DAE8(self, func_80106790((Unk80132ED0 *)arg1)->position, 60.0f) == 0) {
                    return 0;
                }
            }
            return func_8008EE04(baflag_isTrue(self, 0x2A), 5);
        case 0xA4:
        case 0xA5:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
            return 6;
        case 49:
            return func_8008EE04(baflag_isTrue(self, 0x29), 7);
        case 5:
        case 61:
            if (baphysics_get_vertical_velocity(self) < 0.0f) {
                if (player_isStable(self) == 0) {
                    return 0xA;
                }
            }
        case 47:
            if (baphysics_get_vertical_velocity(self) < -1400.0f) {
                if (player_isStable(self) == 0) {
                    return 0xA;
                }
            }
        case 0x124:
            return func_8008EE04(baflag_isTrue(self, 0x33), 0x13);
        case 0x18A:
            return 0x19;
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xAA:
        case 0xAB:
        case 0xAC:
        case 0xAD:
        case 0xAE:
        case 0xAF:
        case 0xB0:
        case 0xB1:
        case 0xB2:
        case 0xB3:
        case 0xB5:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 16:
        case 18:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 40:
        case 41:
        case 43:
        case 44:
        case 45:
        case 46:
        case 48:
        case 50:
        case 51:
        case 52:
        case 53:
        case 54:
        case 55:
        case 56:
        case 57:
        case 58:
        case 59:
        case 60:
        default:
            return 0;
        }
    }
}
#endif

s32 func_8008F4F0(PlayerState *self, s32 arg1) {
    s32 t;

    t = func_8008EF3C(self, arg1);
    if (t == 0xB && baflag_isTrue(self, 0x26)) {
        return t;
    }
    if (t == 1 && baflag_isTrue(self, 0x27)) {
        return t;
    }
    return 0;
}

s32 func_8008F568(PlayerState *self, s32 arg1, s32 arg2) {
    Unk80132ED0 *sp24;
    s32 held;
    Actor *actor;

    sp24 = (*(Actor **)arg2)->unk0;
    held = _bahold_entrypoint_5(self);
    if (held) {
        actor = func_80106790((Unk80132ED0 *)held);
    }
    if (held && arg1 != actor->unk6C_9) {
        return 0;
    }
    func_8008E9A0(self, arg1);
    if (!inventory_hasZeroItems(func_800D1B34(arg1))) {
        func_800904C8(0x12);
    } else {
        return 0;
    }
    *(Actor **)arg2 = func_80106790(sp24);
    return 1;
}

void func_8008F62C(s32 arg0, s32 arg1) {
    PlayerState *ps;
    Actor *actor;
    f32 sp24[3];

    ps = character_getPlayerState(arg0);
    func_80092D44(ps, sp24);
    actor = func_80108474(arg1, sp24, yaw_get(ps));
    actor->unk64_23 = 1;
    _bahold_entrypoint_6(ps, (s32)actor->unk0);
    if (!func_8009E674(ps, 0x400)) {
        bs_setState(ps, 0x3A);
    }
}

void func_8008F6B8(PlayerState *self, s32 arg1) {
    s32 held;
    Actor *actor;

    held = _bahold_entrypoint_5(self);
    if (held) {
        actor = func_80106790((Unk80132ED0 *)held);
    }
    if (held && arg1 == actor->unk6C_9) {
        _bahold_entrypoint_6(self, held);
        return;
    }
    _chbaddiesetup_entrypoint_2((s32 *)func_8008F62C, (Unk80132ED0 *)self->unk184, func_8008E9AC(self));
}

void func_8008F748(PlayerState *self, s32 arg1, s32 arg2) {
    f32 sp1C[3];

    _gspropctrl_entrypoint_11(_gccubesearch_entrypoint_0(arg1, (Actor *)arg2), sp1C);
    func_800A3514(self, sp1C);
}

void func_8008F788(s32 arg0, s32 arg1) {
	inventory_incrementValue(func_800D1B34(arg1));
}

void func_8008F7B4(PlayerState *self, s32 arg1) {
    s32 held;
    Actor *actor;

    held = _bahold_entrypoint_5(self);
    if (held) {
        actor = func_80106790((Unk80132ED0 *)held);
    }
    if (held && arg1 == actor->unk6C_9) {
        _bahold_entrypoint_4(self);
    }
    inventory_decrementValue(func_800D1B34(arg1));
}

void func_8008F828(s32 arg0, s32 arg1) {
	inventory_getValue(func_800D1B34(arg1));
}

void func_8008F854(s32 arg0, s32 arg1)
{
	inventory_showValue(func_800D1B34(arg1));
}

void func_8008F880(Unk80132ED0* arg0, f32* arg1)
{
	ml_vec3f_copy(arg1, func_80106790(arg0)->position);
}
