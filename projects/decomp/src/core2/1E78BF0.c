#include "core2/1E78BF0.h"

typedef struct {
    /* 0x0 */ u8 unk0[0x12C];
    /* 0x12C */ s32 *unk12C;
} PlayerState12C;

extern void func_800FC240(s32, s32);
extern s32 func_800966E0(PlayerState *);
extern void func_800A0064(PlayerState *, f32 *);
void func_800A0150(PlayerState *self);
void func_800A30B4(PlayerState *, f32 *, f32 *);
s32 func_800F1660(f32, f32);
void func_8001980C(f32 *, f32 *, f32, f32 *);
void func_800193C4(f32 *, f32 *);

s32 func_8009F300(void)
{
    return 0x4;
}

f32 func_8009F308(PlayerState *self)
{
    f32 sp2C[3];
    f32 sp20[3];
    f32 sp1C;

    player_getCoords(self, sp2C);
    func_800CA7E4((s32)func_800A4C48(self), sp20);
    func_800F1E6C(sp2C, sp20, &sp1C);
    return sp1C;
}

s32 func_8009F354(PlayerState *self)
{
    s32 temp;

    if (baflag_isTrue(self, BA_FLAG_F) != 0)
    {
        return 0;
    }

    baflag_set(self, BA_FLAG_F);
    temp = _badata_entrypoint_24(self);
    if (bs_getCurrentState(self) != temp)
    {
        return temp;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E78BF0/func_8009F3BC.s")
#else
// NONMATCHING: D_801253A0 (1/60, this file's late_rodata in the unsplit rodata blob) address gets hoisted out of the loop; regs differ
extern f32 D_801253A0;

f32 func_8009F3BC(PlayerState *self, f32 y, f32 floor, f32 vel, f32 gravity)
{
    f32 t;

    t = 0.0f;
    while (0.0f < vel || floor < y)
    {
        t += D_801253A0;
        y += vel * D_801253A0;
        vel += gravity * D_801253A0;
    }
    return t;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E78BF0/func_8009F440.s")
#else
// NONMATCHING: register choice, stack frame (128 vs 112), branch-likely/plain and instruction scheduling differ; calls and their order match
s32 func_8009F440(PlayerState *self, f32 *arg1, f32 *arg2, s32 *arg3, s32 *arg4, f32 arg5)
{
    f32 *p3;
    f32 *p4;
    f32 sp34[3];
    f32 sp40[3];
    f32 sp4C[3];
    f32 sp58[3];
    f32 sp64[3];
    f32 dx1;
    f32 dx2;
    f32 dz1;
    f32 dz2;
    f32 sx;
    f32 sz;
    f32 step;
    f32 r;

    p3 = (f32 *)arg3;
    p4 = (f32 *)arg4;
    func_800A30B4(self, sp40, sp4C);
    func_800F4200(self, sp58);
    func_80019CD4();
    func_8001980C(arg1, arg2, 1.0f, NULL);
    func_800193C4(sp64, sp58);
    ml_vec3f_add(sp40, sp64);
    ml_vec3f_add(sp4C, sp64);

    if (sp4C[1] <= p3[1])
    {
        return 0;
    }
    if (p4[1] <= sp40[1])
    {
        return 0;
    }
    dx1 = p3[0] - sp4C[0];
    if (dx1 >= 0.0f)
    {
        return 0;
    }
    dx2 = p4[0] - sp40[0];
    if (dx2 <= 0.0f)
    {
        return 0;
    }
    dz1 = p3[2] - sp4C[2];
    if (dz1 >= 0.0f)
    {
        return 0;
    }
    dz2 = p4[2] - sp40[2];
    if (dz2 <= 0.0f)
    {
        return 0;
    }
    sx = (dx2 < -dx1) ? dx2 : dx1;
    sz = (dz2 < -dz1) ? dz2 : dz1;
    step = time_getDelta() * arg5;
    if (func_800F1660(sx, sz))
    {
        r = func_800F0DC0(sz, step);
        ml_vec3f_assign_value(sp34, 0.0f, 0.0f, r);
    }
    else
    {
        r = func_800F0DC0(sx, step);
        ml_vec3f_assign_value(sp34, r, 0.0f, 0.0f);
    }
    ml_vec3f_add(sp64, sp34);
    func_80019CD4();
    func_80019750(arg1, arg2, 1.0f, NULL);
    func_800193C4(sp58, sp64);
    func_800F4648(self, sp58);
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E78BF0/func_8009F678.s")
#else
// NONMATCHING: register choice, stack frame, branch-likely/plain and scheduling differ; calls and their order match
s32 func_8009F678(PlayerState *self, s32 arg1, s32 arg2, f32 arg3)
{
    f32 *p3;
    f32 *p4;
    f32 sp30[3];
    f32 sp3C[3];
    f32 sp48[3];
    f32 sp54[3];
    f32 dx1;
    f32 dx2;
    f32 dz1;
    f32 dz2;
    f32 sx;
    f32 sz;
    f32 step;
    f32 r;

    p3 = (f32 *)arg1;
    p4 = (f32 *)arg2;
    func_800A30B4(self, sp3C, sp48);
    func_800F4200(self, sp54);
    ml_vec3f_add(sp3C, sp54);
    ml_vec3f_add(sp48, sp54);

    if (sp48[1] <= p3[1])
    {
        return 0;
    }
    if (p4[1] <= sp3C[1])
    {
        return 0;
    }
    dx1 = p3[0] - sp48[0];
    if (dx1 >= 0.0f)
    {
        return 0;
    }
    dx2 = p4[0] - sp3C[0];
    if (dx2 <= 0.0f)
    {
        return 0;
    }
    dz1 = p3[2] - sp48[2];
    if (dz1 >= 0.0f)
    {
        return 0;
    }
    dz2 = p4[2] - sp3C[2];
    if (dz2 <= 0.0f)
    {
        return 0;
    }
    sx = (dx2 < -dx1) ? dx2 : dx1;
    sz = (dz2 < -dz1) ? dz2 : dz1;
    step = time_getDelta() * arg3;
    if (func_800F1660(sx, sz))
    {
        r = func_800F0DC0(sz, step);
        ml_vec3f_assign_value(sp30, 0.0f, 0.0f, r);
    }
    else
    {
        r = func_800F0DC0(sx, step);
        ml_vec3f_assign_value(sp30, r, 0.0f, 0.0f);
    }
    ml_vec3f_add(sp54, sp30);
    func_800F4648(self, sp54);
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E78BF0/func_8009F860.s")
#else
// NONMATCHING: stack slots and frame (112 vs 104), register choice and scheduling differ (a2/a3 reinterpreted through the stack); calls and their order match
s32 func_8009F860(PlayerState *self, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5)
{
    f32 *p;
    f32 a2f;
    f32 a3f;
    f32 diff[3];
    f32 pos[3];
    f32 radius;
    f32 yOff;
    f32 height;
    f32 sumLen;
    f32 mv;
    f32 dist2;
    f32 dist;
    f32 r1;
    f32 r2;

    a2f = *(f32 *)&arg2;
    a3f = *(f32 *)&arg3;
    p = (f32 *)arg1;
    func_800A3148(self, &radius, &yOff, &height);
    func_800F4200(self, pos);
    height = height * 0.5f;
    if (((pos[1] + yOff) + height) < (p[1] + a3f))
    {
        return 0;
    }
    if ((p[1] + a2f) < ((pos[1] + yOff) - height))
    {
        return 0;
    }
    ml_vec3f_assign_value(diff, pos[0] - p[0], 0.0f, pos[2] - p[2]);
    sumLen = arg4 + radius;
    dist2 = diff[2] * diff[2] + (diff[0] * diff[0] + diff[1] * diff[1]);
    if (sumLen * sumLen < dist2)
    {
        return 0;
    }
    dist = sqrtf(dist2);
    mv = ml_min_f(time_getDelta() * arg5, sumLen - dist);
    if (dist == 0.0f)
    {
        r1 = rand_f();
        r2 = rand_f();
        ml_vec3f_assign_value(diff, r1, 0.0f, r2);
    }
    ml_vec3f_set_length(diff, mv);
    ml_vec3f_add(pos, diff);
    func_800F4648(self, pos);
    return 1;
}
#endif

void func_800A3200(PlayerState *, f32 *, f32 *);

s32 func_8009FA20(PlayerState *self, f32 *arg1, f32 arg2, f32 arg3, f32 arg4)
{
    f32 maxDist;
    f32 dist;
    s32 pad;
    f32 len;
    f32 radius;
    f32 height;
    f32 pos[3];
    f32 diff[3];
    f32 target[3];

    ml_vec3f_assign_value(target, arg1[0], arg1[1] + arg2, arg1[2]);
    func_800A3200(self, &radius, &height);
    func_800F4200(self, pos);
    ml_vec3f_assign_value(diff, pos[0] - target[0], (pos[1] + height) - target[1], pos[2] - target[2]);
    dist = diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2];
    maxDist = arg3 + radius;
    if (maxDist * maxDist < dist)
    {
        return 0;
    }
    dist = sqrtf(dist);
    len = ml_min_f(time_getDelta() * arg4, maxDist - dist);
    if (dist == 0.0f)
    {
        ml_vec3f_assign_value(diff, rand_f(), rand_f(), rand_f());
    }
    ml_vec3f_set_length(diff, len);
    ml_vec3f_add(pos, diff);
    func_800F4648(self, pos);
    return 1;
}

s32 func_8009FBB0(PlayerState *self, f32 *arg1, f32 arg2)
{
    f32 temp;

    temp = player_getWaterHeight(self);
    return _fxairbub_entrypoint_1(arg1, arg2, temp, 1.0f);
}

void func_8009FBE8(PlayerState *self, f32 *arg1)
{
    f32 sp2C[3];
    f32 sp20[3];

    player_getCoords(self, sp2C);
    func_800CA7E4((s32)func_800A4C48(self), sp20);
    ml_getdiff_vec3f(arg1, sp20, sp2C);
}

void func_8009FC34(PlayerState *self, s32 arg1)
{
    f32 sp1C[3];

    player_getCoords(self, sp1C);
    sp1C[1] = player_getWaterHeight(self);
    _fxripple_entrypoint_1(arg1, sp1C, func_800966E0(self));
}

extern s32 D_80119220;

void func_8009FC80(PlayerState *self)
{
    f32 sp24[3];

    player_getCoords(self, sp24);
    sp24[0] += rand_fBounded(-30.0f, 30.0f);
    sp24[1] += rand_fBounded(95.0f, 105.0f);
    sp24[2] += rand_fBounded(-30.0f, 30.0f);
    func_800BBCB8(sp24, NULL, 1.0f, 1, &D_80119220);
}

void func_8009FD24(PlayerState *self, s32 arg1)
{
    f32 pos[3];
    f32 yaw;
    unkStruct800BA198 *p;

    if (!func_80096544(self))
    {
        return;
    }
    if (arg1)
    {
        func_80092C24(self, pos);
    }
    else
    {
        func_80092C00(self, pos);
    }
    pos[1] = player_getWaterHeight(self);
    yaw = yaw_get(self);
    p = (unkStruct800BA198 *)_fxsplash_entrypoint_2(pos, 8.0f);
    func_800BA994(p, -0x8C, (s16)(yaw - 35.0f), 0xC8, -0x78, (s16)(yaw + 35.0f), 0xFA);
    func_800BA22C((s32)p, 3);
    func_800BA994(p, -0x64, (s16)(yaw - 35.0f), 0x12C, -0x5A, (s16)(yaw + 35.0f), 0x190);
    func_800BA22C((s32)p, 2);
}

void func_8009FE58(PlayerState* arg0)
{
    func_800A2E18(arg0);
}

void func_8009FE78(PlayerState *self)
{
    ((PlayerState12C *)self)->unk12C[0] = 0;
}

BanjoStateId bs_getTypeOfJump(PlayerState *self)
{
    if (bakey_held(self, 1) && player_canFlapFlip((s32)self))
    {
        return BS_STATE_12_FLAP_FLIP;
    }
    if (baflag_isTrue(self, 2))
    {
        return BS_STATE_5_JUMP;
    }
    if (player_canFly(self))
    {
        return BS_STATE_23_FLIGHT_LAUNCH;
    }
    return BS_STATE_5_JUMP;
}

void func_8009FF00(PlayerState *self)
{
    s32 (*fn)(PlayerState *, f32);

    fn = (s32 (*)(PlayerState *, f32))_badata_entrypoint_28(self);
    if (fn != 0)
    {
        fn(self, baphysics_get_horizontal_velocity(self));
    }
}

void func_8009FF44(PlayerState *self, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5)
{
    AnimCtrl *anim;

    anim = baanim_getAnimCtrlPtr(self);
    if (anctrl_getIndex(anim) != arg1)
    {
        anctrl_setIndex(anim, arg1);
        anctrl_start(anim);
    }
    func_8008CA4C(self, 2);
    baanim_setDurationRange(self, 0.2345f, 3.9876f);
    func_8008C9F0(self, arg2, arg3, arg4, arg5);
}

void func_8009FFD8(PlayerState *self, BaAnimUpdateType anim_update_type, YawType yaw_state, s32 arg2, BaPhysicsType arg3)
{
    func_8008CA4C(self, anim_update_type);
    yaw_setUpdateType(self, yaw_state);
    func_8009D2D8(self, arg2);
    baphysics_set_type(self, arg3);
}

void func_800A0024(PlayerState *self)
{
    f32 sp1C[3];

    if (func_8009CC68(self) == 0)
    {
        return;
    }
    if (func_8009CC18(self, sp1C) == 0)
    {
        return;
    }
    func_800A0064(self, sp1C);
}

void func_800A0064(PlayerState *self, f32 *arg1)
{
    f32 sp24[3];
    f32 sp18[3];

    player_getCoords(self, sp24);
    func_800F18FC(sp24, arg1, sp18);
    func_8009BF5C(self, -sp18[0]);
    yaw_setIdeal(self, sp18[1]);
    baroll_setIdeal(self, 0.0f);
}

s32 func_800A00CC(PlayerState *self, f32 *arg1)
{
    f32 sp24[3];
    f32 sp18[3];

    player_getCoords(self, sp24);
    func_800F18FC(sp24, arg1, sp18);
    yaw_setIdeal(self, sp18[1]);
}

void func_800A0110(PlayerState *self, AnimCtrl *arg1)
{
    f32 sp1C;
    s32 sp18;

    _badata_entrypoint_3(self, (AssetId *)&sp18, &sp1C);
    anctrl_setIndex(arg1, sp18);
    anctrl_setDuration(arg1, sp1C);
}

void func_800A0150(PlayerState *self)
{
    func_800FC240(0, 0xFA0);
    func_800FC660((s32)self);
}

void func_800A0180(PlayerState *self)
{
    s32 sp1C;

    sp1C = _badata_entrypoint_16();
    if (func_800D395C())
    {
        if (func_800FCCD4(sp1C) == 0)
        {
            func_800A0150((PlayerState *)sp1C);
        }
    }
    else if (baflag_isTrue(self, 0x41) == 0)
    {
        baflag_set(self, 0x41);
        func_800A0150((PlayerState *)sp1C);
        func_800FE4E4();
    }
}

BanjoStateId func_800A01F8(PlayerState *self, BanjoStateId arg1)
{
    if (baflag_isTrue(self, 0xF))
    {
        return arg1;
    }
    if (bakey_pressed(self, 8))
    {
        arg1 = bs_getTypeOfJump(self);
    }
    if (bakey_pressed(self, 9))
    {
        arg1 = bs_getTypeOfGroundedAttack(self, arg1);
    }
    if (bakey_held(self, 1) && bainput_should_beak_barge(self))
    {
        arg1 = 0x13;
    }
    if (bainput_should_enter_first_person(self))
    {
        arg1 = _badrone_entrypoint_24(self);
    }
    if (func_8008E148(self))
    {
        arg1 = _badrone_entrypoint_25(self);
    }
    return arg1;
}

BanjoStateId func_800A02DC(PlayerState *self, BanjoStateId arg1)
{
    s32 xform;

    xform = player_getTransformation(self);
    if (!player_isStable(self))
    {
        return arg1;
    }
    if (baflag_isTrue(self, 0x19))
    {
        arg1 = _badrone_entrypoint_28(self);
    }
    if (baflag_isTrue(self, 0x1A))
    {
        arg1 = 0x34;
    }
    if (baflag_isTrue(self, 0xE))
    {
        if (xform == 0xB)
        {
            arg1 = 0x47;
        }
        else
        {
            arg1 = 0x25;
        }
    }
    if ((baflag_isTrue(self, 0x10) || baflag_isTrue(self, 0x37) || baflag_isTrue(self, 0x38)) && xform != 0xB && !func_8009E674(self, 0x40))
    {
        arg1 = 0x14;
    }
    if (baflag_isTrue(self, 6))
    {
        arg1 = 0x53;
    }
    if (baflag_isTrue(self, 7))
    {
        arg1 = 0x44;
    }
    if (baflag_isTrue(self, 0x14))
    {
        arg1 = 0x53;
    }
    baflag_clear(self, 0xF);
    return arg1;
}

void func_800A042C(PlayerState *self)
{
    func_8009BF5C(self, 0.0f);
    func_8009BFBC(self);
    baroll_setIdeal(self, 0.0f);
    baroll_applyIdeal(self);
}

void _bsjig_entrypoint_4(PlayerState *);

void func_800A046C(PlayerState *self)
{
    if (baflag_isFalse(self, 7))
    {
        return;
    }
    if (baflag_isTrue(self, 0xF) && baflag_isFalse(self, 6) && baflag_isFalse(self, 0x14))
    {
        baflag_clear(self, 0xF);
    }
    baflag_clear(self, 7);
    _bsjig_entrypoint_4(self);
    func_800FC660(5);
}

BanjoStateId func_800A04F4(PlayerState *arg0, BanjoStateId arg1)
{
    if (player_isSplitUp(arg0))
    {
        if (player_canPackWhack(arg0) != 0)
        {
            return BS_STATE_E4_PACK_WHACK;
        }
        return arg1;
    }
    if (player_canRoll(arg0) != 0)
    {
        return 0x31;
    }
    return arg1;
}

BanjoStateId bs_getTypeOfGroundedAttack(PlayerState* arg0, BanjoStateId arg1)
{
	if (player_isSplitUp(arg0))
	{
		if (player_canPackWhack(arg0) != 0)
		{
			return BS_STATE_E4_PACK_WHACK;
		}

		return arg1;
	}
	//We Can Peck
	if (player_canPeck(arg0) != 0)
	{
		//Is Dragon Kazooie
		if (bs_getDragonKazooieState())
		{
			return BS_STATE_18A_FLAMETHROWER;
		}
		return BS_STATE_6_PECK;
	}
	return arg1;
}

void func_800A9CDC(void);
void func_800F8F3C(void);
s32 func_800F8DA8(s32);
s32 func_800F89E4(s32, f32 *);
u8 func_800F8A80(s32);
void func_800A794C(s32, s32, s32);

void func_800A05DC(PlayerState *self)
{
    s16 map;
    s16 exit;
    s16 sp2A;
    s16 sp28;
    f32 sp1C[3];
    s32 a;

    map = 0;
    exit = 0;
    func_800F9110(1);
    if (func_800A9C98())
    {
        func_800A9CDC();
        return;
    }
    if (player_isSplitUp(self))
    {
        func_800F8F3C();
        a = func_800F8DA8(10) ? 10 : 11;
        map = func_800F89E4(a, sp1C);
        if (map_getCurrent() != map)
        {
            exit = func_800F8A80(a);
        }
        else
        {
            exit = func_800EA090();
        }
    }
    if (map)
    {
        func_8009EB24(map, exit);
    }
    func_8009EC08(&sp2A, &sp28);
    if (map)
    {
        func_8009EBD0();
    }
    func_800A794C(sp2A, sp28, 1);
}
