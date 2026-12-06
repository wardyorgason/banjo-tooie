#define func_8001B710 func_8001B710_header_proto
#define func_8001B7B8 func_8001B7B8_header_proto
#include "core2/1ED8C80.h"
#undef func_8001B710
#undef func_8001B7B8

/* The header declares these void; the original uses their results (realloc, size). */
void *func_8001B710(s16, s32);
s32 func_8001B7B8(s16);

extern s32 D_80135A50;

void func_800FF390(void)
{
	D_80135A50 = 0;
	//Create New Actor Vector
	actorList_new();
	//Create new freelist (func_8008B4F4(), 0x20)
	func_80104170();
	//Create new freelist (0x2C,8)
	func_80104350();
	//Create new freelist (0x48,8)
	func_80105410();
	//Create new freelist (0x8,0)
	func_80105C20();
	//Nothing
	func_80106A20();
	//Create new freelist (0x18,0xC)
	func_80106DF0();
	func_80107BB0();
}

void func_800FF3EC(Actor* actor)
{
	ActorData* temp_v0;

	if (!(actor->unk64_26))
	{
		temp_v0 = actor_getActorData(actor);
		if (temp_v0->unk28_func != NULL)
		{
			temp_v0->unk28_func(actor);
		}
		actor->unk64_26 = 1;
	}
}

void func_800FF44C(void)
{
	s32 actorIterator;
	Actor* actor;

	func_80101238(0x93, 0);
	actor = actorList_getLast(&actorIterator);
	while (actor != NULL)
	{
		func_800FF3EC(actor);
		actor = actorList_getNext(&actorIterator);
	}
}

void func_8010381C(Actor*);
void func_80103938(Actor*);
void* func_80105494(Actor*);
void func_80105634(Actor*);
void func_80104328(Actor*);
void func_80104504(Actor*);
void func_80106EE0(Actor*);
void func_800D8808(s32);
void _subaddieaudioloop_entrypoint_2(Actor*);

void func_800FF4A4(Actor* arg0)
{
	Unk80132ED0* temp_s0;
	void* temp_v0;
	s32 i;

	temp_s0 = arg0->unk0;
	func_8010381C(arg0);
	func_80103938(arg0);
	if (*(u32*)((u8*)arg0 + 0x7C) & 0xFFF)
	{
		temp_v0 = func_80105494(arg0);
		func_800D8808(((u32)*(s32*)((u8*)temp_v0 + 0x24) << 23) >> 29);
		func_80105634(arg0);
	}
	*(u16*)((u8*)temp_s0 + 0x24) = *(u16*)((u8*)temp_s0 + 0x24) & 0x3F;
	func_80104328(arg0);
	_subaddieaudioloop_entrypoint_2(arg0);
	func_80104504(arg0);
	func_80106EE0(arg0);
	for (i = 0; i != 3; i++)
	{
		func_80100074(arg0, i, 0);
	}
}

extern s32 D_80127194;
s32 func_80101238(s32, s32);
void func_800EBFF4(Unk80132ED0*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED8C80/func_800FF564.s")
#else
// NONMATCHING: scheduling only, sw zero,0(s0) goes before move a0,s1 instead of into the getNext delay slot
void func_800FF564(void)
{
	s32 actorIterator;
	Actor* actor;

	func_80101238(0x93, 0);
	actor = actorList_getLast(&actorIterator);
	while (actor != NULL)
	{
		func_800FF3EC(actor);
		func_800FF4A4(actor);
		if (actor->unk0 != NULL)
		{
			func_800EBFF4(actor->unk0);
		}
		actor->unk0 = NULL;
		actor = actorList_getNext(&actorIterator);
	}
	D_80135A50 = 0;
	D_80127194 = 0;
	func_801041A0();
	func_80104378();
	func_80105438();
	func_80105C48();
	actorList_free();
	func_80106A28();
	func_80106E18();
	func_8010DF98();
}
#endif

void func_800FF62C(void)
{
	Actor* actor;
	ActorData* temp_v0;
	s32 actorIterator;
	f32 sp40[3];
	s32 pad;
	Unk80132ED0* temp_s1;
	s32 var_s3;

	if (func_800BEC1C() != 0)
	{
		var_s3 = 1;
	}
	else
	{
		var_s3 = 0;
		if (1) {}
	}
	func_8010D1E8();
	if (func_800DB9B0() != 0)
	{
		func_800E3980(sp40);
	}
	else
	{
		func_8010D254(sp40);
	}

	actor = actorList_getLast(&actorIterator);
	//Loop through all actors
	while (actor != NULL)
	{
		temp_s1 = actor->unk0;
		if (!(actor->unk64_17))
		{
			if (actor->unk74_4)
			{
				if (func_8010038C(actor, sp40) != 0)
				{
					actor_getActorData(actor)->unk10_func(actor);
				}
			}
			else
			{
				func_80100120(actor);
				if (func_8010038C(actor, sp40) != 0)
				{
					temp_v0 = actor_getActorData(actor);
					//If there is an update function for the actor call it
					if (temp_v0->update_func != NULL)
					{
						temp_v0->update_func(actor);
					}
				}
			}
			if ((actor->unk8C != 0) && (actor->unk74_27))
			{
				//Animate Actors
				func_8008ADE4(func_80104248(actor));
			}
			if (actor->unk90 != 0)
			{
				func_801061D8(actor);
			}
			if (actor->unk79_0)
			{
				_subaddiefade_entrypoint_7(actor);
			}
			if (actor->unk94_20 != 0)
			{
				func_80106F70(actor);
			}
			if (actor->unk8E != 0)
			{
				func_80104780(actor);
			}
			if (actor->unk7A_3)
			{
				_chbounce_entrypoint_8(actor);
				func_80103014(actor);
				if (var_s3 != 0)
				{
					_subaddiezone_entrypoint_0(actor);
				}
			}
			else if (!(actor->unk74_5))
			{
				func_80103014(actor);
				if (var_s3 != 0)
				{
					_subaddiezone_entrypoint_0(actor);
				}
			}
			else
			{
				temp_s1->unk28_23 = ml_normalizeAngle_f(actor->rotation[1]);
				temp_s1->unk24_7 = ml_normalizeAngle_f(actor->rotation[0]);
				temp_s1->unk28_14 = ml_normalizeAngle_f(actor->rotation[2]);
			}
			func_80103040(actor);
		}
		actor = actorList_getNext(&actorIterator);

	}
	func_8010DF3C();
}

void func_800FFA3C(Actor* actor)
{
	Unk80132ED0* sp1C;

	sp1C = actor->unk0;
	func_800FF3EC(actor);
	func_800FF4A4(actor);
	actorList_erase(sp1C->unk18_5);
	func_800EBFF4(sp1C);
}


void func_800FFA88(Unk80132ED0* a0)
{
    actor_mark_delete(func_80106790(a0));
}

void actor_mark_delete(Actor* actor)
{
	Actor* temp_v0;
	Unk80132ED0* temp_a2;
	actor->unk64_17 = 1;
	D_80135A50++;
	temp_a2 = actor->unk40;
	if (temp_a2 != 0 && actor->unk6C_9 != 0x243)
	{
		temp_v0 = func_80106790((Unk80132ED0*)actor->unk40);
		temp_v0->unk64_17 = 1;
		actor->unk40 = 0;
		temp_v0->unk40 = 0;
		D_80135A50++;
	}
	actor->unk7A_2 = 0;
	actor->unk74_24 = actor->unk7A_2;
}

void func_800FFA3C(Actor*);

void func_800FFB74(void)
{
	Actor* actor;
	s32 actorIterator;

	if (D_80135A50 > 0)
	{
		actor = actorList_getLast(&actorIterator);
		while (actor != NULL)
		{
			if (actor->unk64_17)
			{
				func_800FFA3C(actor);
			}
			actor = actorList_getNext(&actorIterator);
		}
		D_80135A50 = 0;
	}
}

void func_800FFBE4(void) {
}

void func_800FFC3C(void);

void func_800FFBEC()
{
    func_800FFC3C();
    func_8010DEFC();
}

void func_800FFC14()
{
    func_800FFC3C();
    func_8010DEFC();
}

void func_800FFC3C(void)
{
	Actor* actor;
	s32 actorIterator;

	actor = actorList_getLast(&actorIterator);
	while (actor != NULL)
	{
		actor->unk7C_12 = 0;
		actor = actorList_getNext(&actorIterator);
	}
}

typedef struct {
    u8 pad[0x71];
    u8 unk71_7 : 1;
    u8 unk71_6 : 1;
    u8 unk71_5 : 1;
    u8 unk71_4 : 1;
    u8 unk71_3 : 1;
    u8 unk71_2 : 1;
    u8 unk71_1 : 1;
    u8 unk71_0 : 1;
} ActorByte71;

void func_800FFC90(void)
{
	Actor* actor;
	s32 actorIterator;

	actor = actorList_getLast(&actorIterator);
	while (actor != NULL)
	{
		if (actor->unk7C_12 && ((*(u8*)((u8*)actor + 0x70) & 1) != 0))
		{
			((ActorByte71*)actor)->unk71_7 ^= 1;
		}
		actor = actorList_getNext(&actorIterator);
	}
}

extern s32 D_80124390;
void func_8010381C(Actor*);
s32 func_80103AC0(Actor*);
Actor* func_80106920(s32*);

void func_800FFD10(s32 arg0)
{
	s32 count;
	Actor* actor;

	if (arg0 == 1)
	{
		count = 10;
	}
	else
	{
		count = actorList_getSize();
	}
	actor = func_801068A8(&D_80124390);
	if (actor != NULL && count > 0)
	{
		do
		{
			if (actor->unk70_3)
			{
				if (func_80103AC0(actor) == 0)
				{
					func_8010381C(actor);
				}
			}
			actor = func_80106920(&D_80124390);
			count--;
		} while (actor != NULL && count > 0);
	}
}

void func_800FFDBC(void)
{
	Actor* actor;
	s32 actorIterator;

	actor = actorList_getLast(&actorIterator);
	while (actor != NULL)
	{
		func_8010381C(actor);
		actor = actorList_getNext(&actorIterator);
	}
}

extern s32 D_80124394;
void func_801043A0(void);
void func_8010545C(void);
void func_80105CD0(void);
void func_80106A60(void);
void func_80106E50(void);
void func_80107C10(void);

void func_800FFE08(void)
{
	s32 i;
	Unk80132ED0* temp_s0;
	s32 limit;
	Actor* actor;

	i = 0;
	actor = func_801068A8(&D_80124394);
	limit = 8;
	if (actor != NULL)
	{
		do
		{
			temp_s0 = actor->unk0;
			if (temp_s0->unk4 != 0)
			{
				temp_s0->unk4 = (u32)func_800DC060((UNKfunc_800DBEB0_ARG0*)temp_s0->unk4);
			}
			actor = func_80106920(&D_80124394);
			i++;
			if (actor == NULL)
			{
				break;
			}
		} while (i != limit);
	}
	actorList_defrag();
	func_801041C8();
	func_801043A0();
	func_8010545C();
	func_80105CD0();
	func_80106A60();
	func_80106E50();
	func_80107C10();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED8C80/func_800FFECC.s")
#else
// NONMATCHING: spill slots 4/8 bytes higher than the original (sp+28/32/44 vs 24/28/36); same instructions otherwise
u32* func_800FFECC(Actor* arg0, u32 arg1, u32 arg2)
{
    u32* ret;
    s32 size;
    s32 oldSize;
    s32 i;

    if (arg2 != 0)
    {
        size = (arg2 + 3) & 0x7FFFFFFC;
        if (arg0->unk82[arg1] != 0)
        {
            oldSize = func_8001B7B8(arg0->unk82[arg1]);
            ret = (u32*)func_8001B710(arg0->unk82[arg1], size);
            if (oldSize < size)
            {
                for (i = (size >> 2) - 1; i >= (oldSize >> 2); i--)
                {
                    ret[i] = 0;
                }
            }
        }
        else
        {
            arg0->unk82[arg1] = func_8001B668(4, size);
            ret = (u32*)func_8001B798(arg0->unk82[arg1]);
            for (i = (size >> 2) - 1; i >= 0; i--)
            {
                ret[i] = 0;
            }
        }
    }
    else if (arg0->unk82[arg1] != 0)
    {
        func_8001B754(arg0->unk82[arg1]);
        arg0->unk82[arg1] = 0;
    }
    if (arg0->unk82[arg1] != 0)
    {
        return (u32*)func_8001B798(arg0->unk82[arg1]);
    }
    return NULL;
}
#endif

u32* func_80100074(Actor* a0, u32 a1, u32 a2)
{
    return func_800FFECC(a0,a1,a2);
}

void* actor_getAdditionalMem(Actor* actor, u32 arg1)
{

    if (actor->unk82[arg1] != 0)
    {
        return func_8001B798(actor->unk82[arg1]);
    }
    return NULL;
}

s32 func_801000D8(Actor* a0, s32 a1, s32 a2)
{
    if (actor_getAdditionalMem(a0, a1) == 0)
    {
        func_80100074(a0, a1, a2);
    }
    return (s32)actor_getAdditionalMem(a0, a1);
}

void func_80100120(Actor* arg0)
{
	void (*fn)(Actor*);
	ActorData* data;

	if (arg0->unk74_21)
	{
		return;
	}
	data = actor_getActorData(arg0);
	fn = data->unk34_func;
	if (fn != NULL)
	{
		if (arg0->unk70_3)
		{
			if (func_80102F74(arg0, 0x80080000) != 0)
			{
				func_8010381C(arg0);
			}
		}
		fn(arg0);
		if (arg0->unk64_17)
		{
			arg0->unk7C_15 = 1;
			arg0->unk7C_14 = 0;
		}
	}
	arg0->unk74_21 = 1;
}

void func_800FFB74(void);

void func_801001D8(void)
{
	s32 actorIterator;
	Actor* actor;

	func_8010D1E8();
	actor = actorList_getLast(&actorIterator);
	while (actor != NULL)
	{
		func_80100120(actor);
		actor = actorList_getNext(&actorIterator);
	}
	func_800FFB74();
}

s32 func_80100230(Actor* actor, f32* arg1)
{
	if (!actor->unk7C_14)
	{
		return 0;
	}
	if (!actor->unk7C)
	{
		return 1;
	}
	return ml_vec3f_distance_sq(arg1, actor->position) > (f32)(actor->unk7C * actor->unk7C);
}

void _suautobaddies_entrypoint_1(void);

void func_801002C0(void)
{
	s32 actorIterator;
	Actor* actor;
	f32 sp2C[3];

	func_801001D8();
	_suautobaddies_entrypoint_1();
	func_800FFB74();
	character_getCoords(character_getActiveIndex(), sp2C);
	actor = actorList_getLast(&actorIterator);
	while (actor != NULL)
	{
		if (func_80100230(actor, sp2C) != 0)
		{
			if (func_80081D34(actor->pointerToSyscallEntry) != 0)
			{
				func_800819B4((Syscall*)actor->pointerToSyscallEntry);
			}
		}
		actor = actorList_getNext(&actorIterator);
	}
}

ActorData* actor_getActorData(Actor* arg0)
{
    return (*arg0->pointerToSyscallEntry)();
}

int func_8010038C(Actor* actor, f32* arg1)
{

	if (!actor->unk7C_15)
	{
		actor->unk7C_15 = 1;
		event_sendToActor(actor, EVENT_95_ACTOR_SPAWNED, 0);
		if (actor->unk64_17)
		{
			return 0;
		}
		if (actor->unk7A_5)
		{
			func_80081D34(actor->pointerToSyscallEntry);
		}
	}
	if (!(actor->unk7C_14))
	{
		return 0;
	}
	if (!actor->unk7C)
	{
		return 1;
	}
	if ((actor->unk7C_13) && (actor->unk7C_12))
	{
		return 1;
	}
	return position_isWithinRangeOf(actor->position, (s32)actor->unk7C, arg1);
}
