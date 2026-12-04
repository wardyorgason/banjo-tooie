#include "ch/gold/fish.h"

void func_808005F0_chgoldfish(Actor*, s32);
extern f32 D_80800D3C_chgoldfish[];

s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);
extern s32 D_80800D4C_chgoldfish;
s32 func_80800BA8_chgoldfish(Actor*, f32*);
s32 func_800BEF00(f32[3], f32[3], f32[3], s32);
s32 func_800C84B0(s32);
f32 func_80103EF4(Actor*);
f32 func_8010CD28(Actor*);
void func_800F82D4(s32, s32);
void func_800F8300(s32, s32, f32*);
void func_800FC6B0(u32);
void func_80102424(Actor*, s32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
void _subaddiefade_entrypoint_3(Actor*);
extern s32 D_80800D20_chgoldfish;
void func_800CD08C(s32, f32*);
void func_8010C964(Actor*);
s32 func_8010CE70(Actor*, s32, s32);
f32 ml_mapNormal_f(f32, f32, f32);
f32 func_80800AB4_chgoldfish(Actor*, f32*, f32*, f32*, f32, f32);
void func_80800924_chgoldfish(Actor*);
void func_80800964_chgoldfish(f32*);

void func_80800000_chgoldfish(Actor* arg0)
{
	if (flag_getValue(FLAG_1BF_PROGRESS_ROYSTEN_RESCUED) != 0)
	{
		func_800FFA88(arg0->unk0);
		return;
	}

	if (flag_getValue(FLAG_1DA_PHYSICAL_IoH_RoystenBoulderBroken) != 0)
	{
		func_808005F0_chgoldfish(arg0, 6);
	}
	else if (flag_getValue(FLAG_51E_FTT_ROYSTEN_APPROACHED) != 0)
	{
		func_808005F0_chgoldfish(arg0, 3);
	}

	*(f32*)&arg0->actorData[3] = arg0->scale;
	arg0->rotation[2] = 90.0f;
	func_80800BA8_chgoldfish(arg0, arg0->position);
}


#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gold/fish/func_8080009C_chgoldfish.s")
#else
// NONMATCHING: stack frame 8 bytes larger, jump table labels, float register numbers
void func_8080009C_chgoldfish(Actor* arg0)
{
	f32 sp3C;
	f32 sp38;
	f32 sp34;
	f32* p;

	switch (arg0->unk70_10)
	{
		case 2:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
			func_8010C964(arg0);
			break;
		case 3:
		case 4:
		case 5:
			break;
	}

	switch (arg0->unk70_10)
	{
		case 1:
			if (flag_getValue(FLAG_51E_FTT_ROYSTEN_APPROACHED) != 0)
			{
				func_808005F0_chgoldfish(arg0, 2);
			}
			else
			{
				_subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, &D_80800D20_chgoldfish);
			}
			break;
		case 2:
			if (flag_getValue(FLAG_1DA_PHYSICAL_IoH_RoystenBoulderBroken) == 0)
			{
				flag_setValueTrue(FLAG_1DA_PHYSICAL_IoH_RoystenBoulderBroken);
				_subaddiedialog_entrypoint_11(arg0->unk0, 0x15BF, 0xE, arg0->position, 0x67);
			}
			break;
		case 3:
			if (timer_reachedZero_dupe(&arg0->unk58) != 0)
			{
				arg0->unk54 = rand_fBounded(0.0f, 360.0f);
				if (arg0->rotation[2] == 90.0f)
				{
					arg0->unk50 = 270.0f;
				}
				else
				{
					arg0->unk50 = 90.0f;
				}
				ml_vec3f_copy((f32*)&arg0->actorData[4], arg0->position);
				p = (f32*)arg0->actorData;
				func_800CD08C(arg0->unk70_25 - 1, p);
				if (func_80800BA8_chgoldfish(arg0, p) != 0)
				{
					func_808005F0_chgoldfish(arg0, 4);
				}
			}
			break;
		case 4:
			if (func_80800AB4_chgoldfish(arg0, (f32*)&arg0->actorData[4], (f32*)arg0->actorData, arg0->position, 0.5f, 50.0f) == 1.0f)
			{
				func_808005F0_chgoldfish(arg0, 3);
			}
			break;
		case 5:
			p = (f32*)arg0->actorData;
			func_8008FE94(1, p);
			sp3C = func_80800AB4_chgoldfish(arg0, (f32*)&arg0->actorData[4], p, arg0->position, 1.0f, 150.0f);
			if (sp3C == 1.0f)
			{
				func_80090708(0);
				func_808005F0_chgoldfish(arg0, 6);
			}
			arg0->scale = *(f32*)&arg0->actorData[3] * (1.0f - sp3C * 0.5f);
			func_80800924_chgoldfish(arg0);
			break;
		case 6:
			p = arg0->position;
			activePlayer_getCoords(p);
			arg0->position[1] += 200.0f;
			if (timer_reachedZero_dupe(&arg0->unk58) != 0)
			{
				arg0->unk58 = 40.0f;
				_subaddiedialog_entrypoint_11(arg0->unk0, rand_iBounded(0x15C2, 0x15C5), 0xE, p, 0x67);
			}
			if (func_800F71D4(character_getActiveIndex()) != 0)
			{
				func_808005F0_chgoldfish(arg0, 7);
			}
			break;
		case 7:
			sp34 = arg0->position[1];
			p = arg0->position;
			sp38 = func_80800AB4_chgoldfish(arg0, (f32*)&arg0->actorData[4], (f32*)arg0->actorData, p, 1.0f, 200.0f);
			arg0->rotation[0] = func_80013970(ml_mapNormal_f(sp38, 270.0f, 540.0f)) * 70.0f;
			if (timer_reachedZero_dupe(&arg0->unk58) != 0)
			{
				func_808005F0_chgoldfish(arg0, 8);
			}
			if (arg0->position[1] <= *(f32*)&arg0->actorData[7] && *(f32*)&arg0->actorData[7] < sp34)
			{
				func_80800964_chgoldfish(p);
			}
			arg0->scale = *(f32*)&arg0->actorData[3] * sp38;
			break;
		case 8:
			if (func_8010CE70(arg0, 6, -1) != 0)
			{
				func_808005F0_chgoldfish(arg0, 9);
			}
			break;
		case 9:
		case 10:
			break;
	}
}
#endif

s32 func_808004AC_chgoldfish(Actor* arg0, s32 arg1, s32 arg2)
{
	s16 split0 = ((s16*)&arg2)[0];
	s16 split2 = ((s16*)&arg2)[1];

	switch (arg1)
	{
		//Dialog End
		case EVENT_2E_ACTOR_DIALOG_ENDED:
			switch (split0)
			{
			case 0x15BF:
				func_808005F0_chgoldfish(arg0, 3);
				break;
			case 0x15C0:
				func_800C7074(0x30, !flag_getValue(FLAG2_648_UNK));
				func_808005F0_chgoldfish(arg0, 0xA);
				break;
			default:
				break;
			}
			return 1;
		case 0x2F:

			switch (split0)
			{
			case 0x15C0:
				if (split2 == 1 && flag_getValue(FLAG2_649_UNK))
				{
					func_800CF700();
				}
				break;
			}
			return 1;
		case 0x52:
			_gcdialogcamera_entrypoint_3(D_80800D3C_chgoldfish, arg0->scale);
			return 1;
		case EVENT_3E_ACTOR_TOUCHED:
			if (((arg0->unk70_10 == 3) || (arg0->unk70_10 == 4)) && (character_includedInTransformMask(character_getActiveIndex(), 1) != 0))
			{
				func_808005F0_chgoldfish(arg0, 5);
			}
			return 1;
		default:
			break;
	}
	return 0 * split0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gold/fish/func_808005F0_chgoldfish.s")
#else
// NONMATCHING: jump table label, float register allocation
void func_808005F0_chgoldfish(Actor* arg0, s32 arg1)
{
	f32 sp6C[3];
	f32 sp60[3];
	f32* p;
	s32 i;
	s32 hit;

	switch (arg1)
	{
		case 3:
			arg0->unk58 = 1.0f;
			func_80102424(arg0, 3);
			break;
		case 4:
			arg0->unk58 = 0.5f;
			func_80102424(arg0, 4);
			break;
		case 5:
			func_800FC6B0(0xE);
			func_8008FE94(1, (f32*)arg0->actorData);
			ml_vec3f_copy((f32*)&arg0->actorData[4], arg0->position);
			arg0->unk58 = 1.0f;
			arg0->unk54 = func_80090010();
			arg0->unk50 = 0.0f;
			func_80090708(1);
			func_80102424(arg0, 5);
			break;
		case 6:
			arg0->unk64_16 = 0;
			arg0->unk58 = 40.0f;
			func_80102424(arg0, 6);
			break;
		case 7:
			arg0->unk58 = 1.0f;
			p = (f32*)&arg0->actorData[4];
			func_8008FE94(1, p);
			arg0->unk54 = func_80090010();
			for (i = 0; i != 4; i++)
			{
				func_800EFCD8((f32*)arg0->actorData, arg0->unk54, 300.0f);
				ml_vec3f_add((f32*)arg0->actorData, p);
				ml_vec3f_copy(sp6C, (f32*)arg0->actorData);
				sp6C[1] = *(f32*)&arg0->actorData[5] + 500.0f;
				arg0->rotation[2] = 0.0f;
				arg0->unk50 = 0.0f;
				*(f32*)&arg0->actorData[1] = *(f32*)&arg0->actorData[5] - 500.0f;
				hit = func_800BEF00(sp6C, (f32*)arg0->actorData, sp60, 0);
				if (hit != 0)
				{
					if (func_800C84B0(((s32*)hit)[2]) == 4)
					{
						*(f32*)&arg0->actorData[7] = *(f32*)&arg0->actorData[1];
						ml_vec3f_copy(sp6C, (f32*)arg0->actorData);
						*(f32*)&arg0->actorData[1] = *(f32*)&arg0->actorData[1] - 3.0f * func_80103EF4(arg0);
						if (func_800BEF00(sp6C, (f32*)arg0->actorData, sp60, 0) == 0)
						{
							arg0->unk64_16 = 1;
							func_80102424(arg0, 7);
							return;
						}
					}
					arg0->unk54 += 90.0f;
				}
			}
			break;
		case 8:
			func_800FC6B0(0xE);
			arg0->unk54 = func_8010CD28(arg0);
			func_800F8300(character_getActiveIndex(), 1, arg0->position);
			func_80102424(arg0, 8);
			break;
		case 9:
			_subaddiedialog_entrypoint_11(arg0->unk0, 0x15C0, 0x4E, arg0->position, 0x67);
			func_80102424(arg0, 9);
			break;
		case 10:
			func_800F82D4(character_getActiveIndex(), 0);
			_subaddiefade_entrypoint_3(arg0);
			func_80102424(arg0, 10);
			break;
		default:
			func_80102424(arg0, arg1);
			break;
	}
}
#endif

s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);
extern s32 D_80800D4C_chgoldfish;

void func_80800924_chgoldfish(Actor* arg0)
{
	func_800BBCB8(arg0->position, NULL, arg0->scale, 1, &D_80800D4C_chgoldfish);
}


f32 func_800BED50(f32*);
void func_800C4140(u32, f32*, u32);
s32 _fxsplash_entrypoint_2(f32*, f32);
void _fxripple_entrypoint_0(s32, f32*);
void _fxsplash25d_entrypoint_0(f32*);
s32 _fxairbub_entrypoint_1(f32[3], f32, f32, f32);

void func_80800964_chgoldfish(f32* arg0)
{
	f32 sp3C[3];
	f32 y;
	s32 s;

	y = func_800BED50(arg0);
	sp3C[0] = arg0[0];
	sp3C[1] = y;
	sp3C[2] = arg0[2];
	func_800C4140(0x7FFB5C09, arg0, 0x4B000FA);
	s = _fxsplash_entrypoint_2(sp3C, 35.0f);
	_fxripple_entrypoint_0(3, sp3C);
	func_800BA930((unkStruct800BA198*)s, -0x15E, 0x12C, -0x15E, 0x15E, 0x1F4, 0x15E);
	func_800BA22C(s, 0xA);
	func_800BA930((unkStruct800BA198*)s, -0x96, 0x1F4, -0x96, 0x96, 0x320, 0x96);
	func_800BA22C(s, 0xA);
	_fxsplash25d_entrypoint_0(sp3C);
	sp3C[1] -= 30.0f;
	s = _fxairbub_entrypoint_1(sp3C, 20.0f, y, 1.0f);
	func_800BA930((unkStruct800BA198*)s, -0x3C, -0xFA, -0x3C, 0x3C, -0x96, 0x3C);
	func_800BA22C(s, 8);
}

f32 func_80800AB4_chgoldfish(Actor* arg0, f32* arg1, f32* arg2, f32* arg3, f32 arg4, f32 arg5)
{
	f32 s;

	timer_reachedZero_dupe(&arg0->unk58);
	s = ml_map_f(arg0->unk58, arg4, 0.0f, 0.0f, 1.0f);
	func_800EFE50(arg3, arg1, arg2, s);
	arg3[1] += func_80013970(s * 180.0f) * arg5;
	arg0->rotation[1] = func_800F1FF0(arg0->rotation[1], arg0->unk54, 0.5f, 0.1f, 10.0f);
	arg0->rotation[2] = func_800F1FF0(arg0->rotation[2], arg0->unk50, 0.5f, 0.1f, 10.0f);
	return s;
}


s32 func_800BEF00(f32[3], f32[3], f32[3], s32);

s32 func_80800BA8_chgoldfish(Actor* arg0, f32* arg1)
{
	f32 sp2C[3];
	f32 sp20[3];

	ml_vec3f_assign_value(sp2C, arg1[0], arg1[1] + 300.0f, arg1[2]);
	arg1[1] -= 300.0f;
	if (func_800BEF00(sp2C, arg1, sp20, 0) != 0)
	{
		arg1[1] += 20.0f;
		return 1;
	}
	return 0;
}

extern ActorData D_80800D94_chgoldfish;
ActorData* chgoldfish_entrypoint_0()
{
    return &D_80800D94_chgoldfish;
}
