#include "core2/1E68670.h"

void func_8008EEC4(PlayerState *, f32 *, f32, s32);
void func_80109C4C(f32 *, f32, s32, void *, s32, Unk80132ED0 *, s32);
void func_800A3514(PlayerState *, f32 *);

s32 func_8008ED80(void)
{
	return 0x1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E68670/func_8008ED88.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E68670/func_8008F4F0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E68670/func_8008F568.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E68670/func_8008F62C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E68670/func_8008F6B8.s")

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
