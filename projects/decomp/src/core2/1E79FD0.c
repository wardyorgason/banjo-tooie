#include "core2/1E79FD0.h"

extern f32 D_80125490;
extern u8 D_80119250[];
extern u8 D_80119254[];

s32 func_800A06E0() 
{
    return sizeof(BaUnknown138);
}

void func_800A06E8(PlayerState* self) {
	func_800A0714(self, func_80092B80(self));
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E79FD0/func_800A0714.s")
#else
// NONMATCHING: self stays in its stack home (original keeps it in s0, frame 0x28 vs 0x20), 0x665/0x83A branch-likely delay slots, .rodata vs jtbl_801253B0/jtbl_80125404 labels
void func_800A0714(PlayerState* self, s32 arg1) {
    s32 t;

    func_800DF3E0();
    switch (arg1) {
    case 0x607:
    case 0x608:
    case 0x61F:
    case 0x992:
        if (self->unk138->unk17 == 0) {
            func_800DF744(9, self->unk138->unk10);
            func_800DF744(0xF, self->unk138->unk10);
            func_800DF744(0xA, self->unk138->unkE);
            func_800DF744(0x10, self->unk138->unkE);
            func_800DF744(0xB, self->unk138->unkD);
            func_800DF744(0x11, self->unk138->unkD);
            t = self->unk138->unkF;
            func_800DF744(0x22, t);
            func_800DF744(0x26, t);
            func_800DF744(0x23, t);
            func_800DF744(0x27, t);
            t = self->unk138->unk11 + 1;
            func_800DF744(0x2A, t);
            func_800DF744(0x2E, t);
            func_800DF744(0x2B, t);
            func_800DF744(0x2F, t);
        }
        func_800DF744(3, self->unk138->unk12);
        func_800DF744(4, self->unk138->unk12);
        func_800DF744(7, self->unk138->unk12);
        func_800DF744(0x12, self->unk138->unk12);
        t = ml_mapNormal_f(self->unk138->unk0, 1.0f, 8.0f);
        func_800DF744(0x35, t);
        func_800DF744(0x39, t);
        t = ml_mapNormal_f(self->unk138->unk4, 1.0f, 8.0f);
        func_800DF744(0x34, t);
        func_800DF744(0x38, t);
        break;
    case 0x61C:
    case 0x993:
    case 0x83A:
        if (self->unk138->unk15 != 0) {
            func_800DF744(3, 2);
        } else {
            func_800DF744(3, 1);
        }
        t = self->unk138->unkF;
        func_800DF744(6, t);
        func_800DF744(7, t);
        t = self->unk138->unk11 + 1;
        func_800DF744(4, t);
        func_800DF744(5, t);
        t = ml_mapNormal_f(self->unk138->unk0, 1.0f, 5.0f);
        func_800DF744(0x33, t);
        t = ml_mapNormal_f(self->unk138->unk4, 1.0f, 5.0f);
        func_800DF744(0x32, t);
        break;
    case 0x665:
        func_800DF744(4, self->unk138->unk13);
        func_800DF744(5, self->unk138->unk14);
        t = ml_mapNormal_f(self->unk138->unk4, 1.0f, 4.0f);
        func_800DF744(1, t);
        break;
    case 0x60D:
        t = ml_mapNormal_f(self->unk138->unk0, 1.0f, 4.0f);
        func_800DF744(1, t);
        t = ml_mapNormal_f(self->unk138->unk4, 1.0f, 4.0f);
        func_800DF744(2, t);
        break;
    case 0x609:
        t = ml_mapNormal_f(self->unk138->unk0, 1.0f, 4.0f);
        func_800DF744(0x33, t);
        t = ml_mapNormal_f(self->unk138->unk4, 1.0f, 4.0f);
        func_800DF744(0x32, t);
        break;
    case 0x60B:
    case 0x60C:
    case 0x623:
    case 0x624:
    case 0x626:
    case 0x998:
        t = ml_mapNormal_f(self->unk138->unk0, 1.0f, 5.0f);
        func_800DF744(0x33, t);
        t = ml_mapNormal_f(self->unk138->unk4, 1.0f, 5.0f);
        func_800DF744(0x32, t);
        break;
    case 0x988:
        t = D_80119250[func_800A940C(self->unk184)];
        func_800DF744(5, t);
        func_800DF744(4, t);
        func_800DF744(3, self->unk138->unk16);
        break;
    case 0x98D:
        func_800DF744(4, D_80119254[func_800A940C(self->unk184)]);
        break;
    case 0x984:
    case 0x986:
        func_800DF744(1, self->unk138->unk16);
        break;
    case 0x60A:
    case 0x60E:
    case 0x60F:
    case 0x610:
    case 0x611:
    case 0x612:
    case 0x613:
    case 0x614:
    case 0x615:
    case 0x616:
    case 0x617:
    case 0x618:
    case 0x619:
    case 0x61A:
    case 0x61B:
    case 0x61D:
    case 0x61E:
    case 0x620:
    case 0x621:
    case 0x622:
    case 0x625:
    case 0x985:
    case 0x987:
    case 0x989:
    case 0x98A:
    case 0x98B:
    case 0x98C:
    case 0x98E:
    case 0x98F:
    case 0x990:
    case 0x991:
    case 0x994:
    case 0x995:
    case 0x996:
    case 0x997:
    default:
        break;
    }
}
#endif

s32 func_800A0C20(PlayerState* self) {
    return self->unk138->unk10;
}

f32 func_800A0C2C(PlayerState* self) {
    return self->unk138->unk0;
}

f32 func_800A0C38(PlayerState* self) {
    return self->unk138->unk4;
}

void func_800A0C44(PlayerState *self)
{
    func_800A0CF4(self, 0);
    func_800A0CE8(self, 0);
    func_800A0CDC(self, 0);
    func_800A0D74(self, 0.0f);
    func_800A0D84(self, 0.0f);
    func_800A0DB8(self, 1);
    func_800A0DD0(self, 0);
    func_800A0CD0(self, 1);
    func_800A0DC4(self, 0);
}

void func_800A0CD0(PlayerState* self, s32 arg1) {
    self->unk138->unk12 = arg1;
}

void func_800A0CDC(PlayerState* self, s32 arg1) {
    self->unk138->unkD = arg1;
}

void func_800A0CE8(PlayerState* self, s32 arg1) {
    self->unk138->unkE = arg1;
}

void func_800A0CF4(PlayerState* self, s32 arg1) 
{
    func_800A0D14(self, arg1, 0.0f);
}

void func_800A0D14(PlayerState* self, s32 arg1, f32 arg2) {
    self->unk138->unk8 = arg2;
    self->unk138->unkC = arg1;
    if (arg2 == 0.0f) {
        self->unk138->unk10 = arg1;
    }
}

void func_800A0D44(PlayerState* self, s32 arg1) {
    func_800A0D14(self, arg1, 0.2f);
}

void func_800A0D68(PlayerState* self, s32 arg1) {
    self->unk138->unk17 = arg1;
}

void func_800A0D74(PlayerState* self, f32 arg1) {
    self->unk138->unk0 = arg1;
}

void func_800A0D84(PlayerState* self, f32 arg1) {
    self->unk138->unk4 = arg1;
}

void func_800A0D94(PlayerState* self, s32 arg1) {
    self->unk138->unk16 = arg1;
}

void func_800A0DA0(PlayerState* self, s32 arg1) {
    self->unk138->unk14 = arg1;
}

void func_800A0DAC(PlayerState* self, s32 arg1) {
    self->unk138->unk13 = arg1;
}

void func_800A0DB8(PlayerState* self, s32 arg1) {
    self->unk138->unkF = arg1;
}

void func_800A0DC4(PlayerState* self, s32 arg1) {
    self->unk138->unk15 = arg1;
}

void func_800A0DD0(PlayerState* self, s32 arg1) {
    self->unk138->unk11 = arg1;
}

void func_800A0DDC(PlayerState* self)
{
	if (self->unk138->unk8 != 0.0f)
	{
		self->unk138->unk8 -= time_getDelta();
		if (self->unk138->unk8 <= 0.0f)
		{
			self->unk138->unk10 = self->unk138->unkC;
		}
	}
}

s32 func_800A0E50(void) 
{
    return sizeof(BaUnknown150);
}

f32 func_800A0E58(PlayerState* self)
{
    return self->unk150->unk8;
}

void func_800A0E64(PlayerState* self)
{
	unkStruct800BA198* temp_v0;
	f32 sp3C[2]; //Should be f32[3] but I guess temp_v0 is just going to use the memory afterwards
	s32 temp_s0;
	f32 sp34;

	if (func_80096544(self) != 0)
	{
		func_8009DBF0(self, 0x409, rand_fBounded(D_80125490, 0.75f));
		player_getCoords(self, sp3C);
		sp34 = player_getWaterHeight(self);
		sp3C[1] = sp34;
		temp_s0 = _fxsplash_entrypoint_2(sp3C, 35.0f);
		_fxripple_entrypoint_0(3, sp3C);
		func_800BA930((unkStruct800BA198*)temp_s0, -0x15E, 0x12C, -0x15E, 0x15E, 0x1F4, 0x15E);
		func_800BA22C(temp_s0, 0xA);
		func_800BA930((unkStruct800BA198*)temp_s0, -0x96, 0x1F4, -0x96, 0x96, 0x320, 0x96);
		func_800BA22C(temp_s0, 0xA);
		_fxsplash25d_entrypoint_0(sp3C);
		sp3C[1] -= 30.0f;
		temp_v0 = _fxairbub_entrypoint_1(sp3C, 20.0f, sp34, 1.0f);
		func_800BA930(temp_v0, -0x3C, -0xFA, -0x3C, 0x3C, -0x96, 0x3C);
		func_800BA22C(temp_v0, 8);
	}
}

//Player_Is_Grounded
s32 player_isGrounded(PlayerState* self)
{
    return self->unk150->grounded;
}

s32 func_800A0FD8(PlayerState* self)
{
    return self->unk150->unk0;
}

s32 func_800A0FE4(PlayerState* self)
{
    return self->unk150->unk1;
}

void func_800A0FF0(PlayerState* self)
{
	self->unk150->grounded = 1;
	self->unk150->unk0 = 0;
	self->unk150->unk1 = 0;
	self->unk150->unk4 = 50.0f;
	self->unk150->unk8 = 70.0f;
	self->unk150->unkC = -1.0f;
}

void func_800A1040(PlayerState* self)
{
    self->unk150->unk4 = self->unk150->unkC;
    self->unk150->unk8 = self->unk150->unk10;
    self->unk150->unkC = -1.0f;
}

void func_800A106C(PlayerState* self, f32 arg1, f32 arg2)
{
    self->unk150->unkC = self->unk150->unk4;
    self->unk150->unk10 = self->unk150->unk8;
    self->unk150->unk4 = arg1;
    self->unk150->unk8 = arg2;
}

void func_800A10A0(PlayerState* self)
{
	f32 sp2C;
	s32 sp28;
	s32 sp24;

	sp28 = (s32)self->unk150->unk0;
	sp2C = player_getWaterHeight(self) - self->unk150->unk4;
	if (sp28 != 0)
	{
		self->unk150->unk0 = player_touchingWater(self) && player_getCoordVertical(self) < (sp2C + 2.0f);
	}
	else
	{
		self->unk150->unk0 = player_touchingWater(self) && player_getCoordVertical(self) < (sp2C - 2.0f);
	}
	if ((sp28 == 0) && (self->unk150->unk0 != 0) && (baphysics_get_vertical_velocity(self) < -40.0f))
	{
		func_800A0E64(self);
	}
	sp24 = func_800F3ED0(self);
	if (func_800A0FD8(self) != 0)
	{
		self->unk150->unk1 = 1;
	}
	else if ((player_isStable(self) != 0) || (sp24 == 0xA) || (sp24 == 5))
	{
		self->unk150->unk1 = 0;
	}
	self->unk150->grounded = func_80096518(self);
}