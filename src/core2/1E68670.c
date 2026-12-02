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

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E68670/func_8008EF3C.s")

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
