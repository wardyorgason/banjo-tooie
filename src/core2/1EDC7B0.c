#include "core2/1EDC7B0.h"

s32 func_800CC338(f32 *, s32, s32);

void func_80102EC0(s32 arg0) 
{
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDC7B0/func_80102EC8.s")
#else
// NONMATCHING: flags word in $v0 (original $v1), bool in $v1 (original $v0), one extra move v0,v1 before jr ra
s32 func_80102EC8(Actor *arg0, f32 *arg1)
{
	s32 ret;

	ret = arg0->unk70_25 == 0 ||
		func_800CC338(arg1, arg0->unk70_25 - 1, arg0->unk70_4 - 1) != -1;
	return ret;
}
#endif

s32 func_80102F14(Actor *arg0)
{
	if (arg0->unk74_18)
	{
		return 1;
	}
	arg0->unk74_18 = 1;
	return 0;
}

typedef struct {
	u8 pad0[0x78];
	u32 unk78_19 : 13;
	u32 unk78_18 : 1;
	u32 unk78_0 : 18;
} Actor_1EDC7B0;

s32 func_80102F44(Actor *arg0)
{
	if (((Actor_1EDC7B0 *)arg0)->unk78_18)
	{
		return 1;
	}
	((Actor_1EDC7B0 *)arg0)->unk78_18 = 1;
	return 0;
}

s32 func_80102F74(Actor* arg0, s32 arg1)
{
	return func_80102FA0(actor_getActorData(arg0), arg1);
}

s32 func_80102FA0(ActorData* arg0, s32 arg1)
{
	s32 var_v0;
	s32 returnValue;

	if (arg1 & 0x80000000)
	{
		var_v0 = arg0->unk3Cw;
	}
	else
	{
		var_v0 = arg0->unk24w;
	}
	if (var_v0 & 0x7FFFFFFF & arg1)
	{
		returnValue = 1;
	}
	else
	{
		returnValue = 0;
	}
	return returnValue;
}

void func_80102FDC(Actor *arg0, f32 arg1)
{
	arg0->scale = arg1;
}

void func_80102FE8(Actor *arg0, s32 arg1)
{
	if (arg1)
	{
		arg0->unk74_5 = 1;
	}
	else
	{
		arg0->unk74_5 = 0;
	}
}

void func_800EC124(f32 *, Unk80132ED0 *, f32 *);

void func_80103014(Actor *arg0)
{
	func_800EC124(arg0->position, arg0->unk0, arg0->rotation);
}

void _chbadshad_entrypoint_1(Actor *, f32 *, f32);
Actor *func_80106790(Unk80132ED0 *);

void func_80103040(Actor *arg0)
{
	Actor *temp_v0;
	ActorData *data;

	if (arg0->unk74_20)
	{
		if (arg0->unk7C_12)
		{
			data = actor_getActorData(arg0);
			_chbadshad_entrypoint_1(arg0, arg0->position, arg0->scale * data->unk1C);
		}
		else if (arg0->unk40 != NULL)
		{
			temp_v0 = func_80106790(arg0->unk40);
			if (temp_v0->unk7C_12 || !temp_v0->unk64_16)
			{
				data = actor_getActorData(arg0);
			_chbadshad_entrypoint_1(arg0, arg0->position, arg0->scale * data->unk1C);
			}
		}
	}
}

void func_80103110(Actor *arg0, u32 arg1)
{
	if (arg1)
	{
		arg0->unk7C_14 = 1;
	}
	else
	{
		arg0->unk7C_14 = 0;
	}
}
