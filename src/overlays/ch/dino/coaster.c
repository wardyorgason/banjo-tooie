#include "ch/dino/coaster.h"

extern s32 D_80800468_chdinocoaster;
extern ActorData D_808004E0_chdinocoaster;
extern f32 D_80800544_chdinocoaster[];
extern s32 D_80800528_chdinocoaster;

void _sucoaster_entrypoint_0(Actor*, s32);
void func_80102FDC(Actor*, f32);
s32 func_801051C8(Actor*, f32*);
s32 func_800F1B78(f32*, f32*, f32, f32);
f32 func_800F1F38(f32, f32, f32);
f32 time_getDelta(void);
f32 func_8010CD28(Actor*);
void func_80102BF8(Actor*, f32, f32, f32);
void _sucoaster_entrypoint_22(Actor*);
void _sucoaster_entrypoint_10(Actor*, s32);
void _sucoaster_entrypoint_2(Actor*);
s32 func_80101E14(Actor*, f32);
f32 func_800F1FF0(f32, f32, f32, f32, f32);
s32 func_800F20BC(f32, f32, f32);
s32 _subaddiedialog_entrypoint_7(Actor*, s32, s32*);
s32 actor_disableCollision(Actor*);
void func_808002CC_chdinocoaster(Actor*);

ActorData* chdinocoaster_entrypoint_0()
{
    return &D_808004E0_chdinocoaster;
}
void func_8080000C_chdinocoaster(Actor* arg0)
{
    _sucoaster_entrypoint_0(arg0, 0);
    func_80102FDC(arg0, arg0->scale * 1.25f);
    arg0->unk50 = 0.0f;
    *(f32*)((u8*)arg0 + 0x28) = 0.0f;
}

void func_80800064_chdinocoaster(Actor* arg0)
{
    f32 d;

    switch (arg0->unk70_10)
    {
        case 0x13:
            arg0->unk54 = func_8010CD28(arg0);
            func_80102BF8(arg0, 0.1f, 1.5f, 400.0f);
            _sucoaster_entrypoint_22(arg0);
            break;
        case 0x14:
            d = time_getDelta();
            arg0->rotation[1] = func_800F1FF0(arg0->rotation[1], *(f32*)((u8*)arg0 + 0x2C), 0.12f, d * 8.0f, d * 200.0f);
            if (func_800F20BC(arg0->rotation[1], *(f32*)((u8*)arg0 + 0x2C), 4.0f) != 0)
            {
                _sucoaster_entrypoint_10(arg0, 3);
            }
            _sucoaster_entrypoint_22(arg0);
            break;
        case 9:
            if (func_80101E14(arg0, 0.4f) != 0)
            {
                *(f32*)((u8*)arg0 + 0x24) = 800.0f;
            }
            _sucoaster_entrypoint_2(arg0);
            break;
        default:
            if (_subaddiedialog_entrypoint_7(arg0, arg0->position, &D_80800528_chdinocoaster) == 0)
            {
                _sucoaster_entrypoint_2(arg0);
            }
            else
            {
                *(f32*)((u8*)arg0 + 0x2C) = arg0->rotation[1];
                actor_disableCollision(arg0);
            }
            break;
    }
    func_808002CC_chdinocoaster(arg0);
}

s32 func_808001C8_chdinocoaster(Actor* arg0, s32 arg1, s32 arg2)
{
	f32 sp2C[3];
	s16* split = (s16*)&arg2;
	switch (arg1)
	{
		case EVENT_2E_ACTOR_DIALOG_ENDED:
			func_80101FDC(arg0, 0x14U);
			actor_enableCollision((s32)arg0);
			if (split[0] == 0x17B8)
			{
				func_8009032C(0x20);
			}
			break;
		case 0x38:
			func_80101074(&D_80800468_chdinocoaster);
			return 0xA;
		case 0x52:
			ml_vec3f_assign_value(sp2C, 0.0f, func_8010CD28(arg0), 0.0f);
			_gcdialogcamera_entrypoint_3(D_80800544_chdinocoaster, arg0->scale);
			_gcdialogcamera_entrypoint_5(sp2C);
			break;
		case EVENT_95_ACTOR_SPAWNED:
			arg0->unk64_20 = 0;
		default:
			return _sucoaster_entrypoint_21(arg0, arg1, arg2);
	}
	return 1;
}

void func_808002CC_chdinocoaster(Actor* arg0)
{
    f32 out[3];
    f32 vec[3];
    f32 d;

    func_801051C8(arg0, vec);
    if (func_800F1B78(out, vec, arg0->rotation[1], 1.0f) != 0)
    {
        arg0->unk50 = out[0];
        *(f32*)((u8*)arg0 + 0x28) = out[2];
    }
    else
    {
        arg0->unk50 = 0.0f;
        *(f32*)((u8*)arg0 + 0x28) = 0.0f;
    }

    if (arg0->unk64_20 == 0)
    {
        arg0->unk64_20 = 1;
        arg0->rotation[0] = arg0->unk50;
        arg0->rotation[2] = *(f32*)((u8*)arg0 + 0x28);
    }
    else
    {
        d = time_getDelta();
        arg0->rotation[0] = func_800F1F38(arg0->rotation[0], arg0->unk50, d * 30.0f);
        arg0->rotation[2] = func_800F1F38(arg0->rotation[2], *(f32*)((u8*)arg0 + 0x28), d * 30.0f);
    }
}

