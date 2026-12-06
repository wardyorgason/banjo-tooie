#include "bs/vanswim.h"
#include "ba/playerstate.h"

void func_8009BC34(PlayerState *);
void func_800961AC(PlayerState *, s32);
s32 func_8009E69C(PlayerState *, s32);
s32 func_8009E6C4(PlayerState *, s32);
void baphysics_reset_terminal_velocity(PlayerState *);
void baphysics_reset_gravity(PlayerState *);
void baphysics_set_gravity(PlayerState *, f32);
void baphysics_set_terminal_velocity(PlayerState *, f32);
void baphysics_set_target_horizontal_velocity(PlayerState *, f32);
s32 bastick_getZone(PlayerState *);
f32 bastick_getZonePosition(PlayerState *);
f32 ml_mapNormal_f(f32, f32, f32);
void baanim_playForDuration_loopSmooth(PlayerState *, s32, f32);
void func_8009FFD8(PlayerState *, s32, s32, s32, s32);
void yaw_setVelocityBounded(PlayerState *, f32, f32);
void bs_setState(PlayerState *, s32);

s32 _bsrest_entrypoint_20();
void _bsvan_entrypoint_0();
void _bsvan_entrypoint_1();
void _bsvan_entrypoint_3();

extern s32 D_80800980_bsvanswim[];
extern s32 D_80800990_bsvanswim[];
extern s32 D_808009A0_bsvanswim[];
extern s32 D_808009B0_bsvanswim[];
extern s32 D_808009C0_bsvanswim[];

s32 func_80096544(PlayerState *);
f32 rand_f(void);
void func_80092C00(PlayerState *, f32[3]);
void func_80092C24(PlayerState *, f32[3]);
s32 func_8009FBB0(PlayerState *, f32[3], f32);
void func_800BA930(s32, s16, s16, s16, s16, s16, s16);
void func_800BA22C(s32, s32);
void func_8008CA4C(PlayerState *, s32);
void baanim_setDurationRange(PlayerState *, f32, f32);
void func_8008C9F0(PlayerState *, f32, f32, f32, f32);
void yaw_setUpdateType(PlayerState *, s32);
void func_8009D2D8(PlayerState *, s32);
void baphysics_set_type(PlayerState *, s32);
void func_8009BC5C(PlayerState *, f32);
void func_800A046C(PlayerState *);
f32 func_800A3298(PlayerState *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void baphysics_set_vertical_velocity(PlayerState *, f32);

void func_80800000_bsvanswim(PlayerState *self)
{
    f32 sp2C[3];
    s32 handle;

    if (func_80096544(self))
    {
        if (0.5f < rand_f())
        {
            func_80092C00(self, sp2C);
        }
        else
        {
            func_80092C24(self, sp2C);
        }
        handle = func_8009FBB0(self, sp2C, 0.0f);
        func_800BA930(handle, -60, -100, -60, 60, 0, 60);
        func_800BA22C(handle, 1);
    }
}

void func_808000B0_bsvanswim(PlayerState *self)
{
    f32 pos = bastick_getZonePosition(self);

    if (bastick_getZone(self) == 0)
    {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
    }
    else
    {
        baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(pos, 30.0f, 200.0f));
    }
}

void func_80800114_bsvanswim(self)
    PlayerState *self;
{
    _bsvan_entrypoint_1(self);
    if (!func_8009E6C4(self, 1))
    {
        baphysics_set_gravity(self, 100.0f);
        baphysics_set_terminal_velocity(self, 133.33f);
        func_800961AC(self, 3);
    }
}

void func_80800174_bsvanswim(self)
    PlayerState *self;
{
    if (!func_8009E69C(self, 1))
    {
        baphysics_reset_terminal_velocity(self);
        baphysics_reset_gravity(self);
        func_800961AC(self, 1);
    }
    _bsvan_entrypoint_0(self);
}

void func_808001CC_bsvanswim(PlayerState *self)
{
    func_8009BC34(self);
    func_800961AC(self, 1);
    _bsvan_entrypoint_0(self);
}

void func_80800200_bsvanswim(PlayerState *self)
{
    f32 sp2C;

    _bsvan_entrypoint_1(self);
    baphysics_set_gravity(self, 0.0f);
    baphysics_set_terminal_velocity(self, -399.99f);
    func_800961AC(self, 3);
    func_8009BC5C(self, 2.0f);
    func_800A046C(self);
    sp2C = func_800A3298(self);
    baanim_playForDuration_loopSmooth(self, 0xE7, 6.5f);
    self->unk16C = ml_map_f(sp2C, 40.0f, 1000.0f, -300.0f, -1200.0f);
    baphysics_set_vertical_velocity(self, self->unk16C);
    func_8009FFD8(self, 1, 3, 3, 6);
}

void *baanim_getAnimCtrlPtr(PlayerState *);
s32 anctrl_isAt(void *, f32);
void func_8009FD24(PlayerState *, s32);
void func_8009FC34(PlayerState *, s32);
void func_8009DE74(PlayerState *, s32, f32, f32);
void func_8009DEC0(PlayerState *, s32, f32, f32, s32, s32);
s32 player_inWater(PlayerState *);
s32 player_atWaterSurface(PlayerState *);
s32 player_isStable(PlayerState *);
s32 bakey_pressed(PlayerState *, s32);
void player_getCoords(PlayerState *, f32[3]);
f32 mlAbsF(f32);
f32 ml_max_f(f32, f32);
f32 baphysics_get_vertical_velocity(PlayerState *);
s32 func_8001210C(s32);

void func_808002D0_bsvanswim(PlayerState *self)
{
    s32 next = 0;
    f32 sp40[3];
    s32 handle;

    player_getCoords(self, sp40);
    sp40[1] += 60.0f;
    handle = func_8009FBB0(self, sp40, 20.0f);
    func_800BA930(handle, -30, -30, -30, 30, 30, 30);
    func_800BA22C(handle, 1);
    if (self->unk16C < 0.0f)
    {
        self->unk16C += ml_max_f(mlAbsF(self->unk16C) * 0.1f, 50.0f);
        baphysics_set_vertical_velocity(self, self->unk16C);
    }
    if (player_isStable(self))
    {
        next = 0x11B;
    }
    if (!player_inWater(self))
    {
        next = 0x11A;
    }
    if (0.0f <= baphysics_get_vertical_velocity(self))
    {
        next = 0x11B;
    }
    _bsvan_entrypoint_3(self);
    bs_setState(self, next);
}

s32 bsvanswim_entrypoint_0(s32 arg0)
{
    return D_80800980_bsvanswim[arg0];
}

void func_8080042C_bsvanswim(PlayerState *self)
{
    func_80800114_bsvanswim(self);
    baanim_playForDuration_loopSmooth(self, 0xE7, 6.5f);
    func_8009FFD8(self, 1, 3, 3, 2);
    yaw_setVelocityBounded(self, 500.0f, 5.0f);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
}

void func_8080049C_bsvanswim(PlayerState *self)
{
    s32 next = 0;
    void *anctrl = baanim_getAnimCtrlPtr(self);

    if (!func_8001210C(7) && rand_f() < 0.5f)
    {
        func_8009FC34(self, 1);
    }
    if (!func_8001210C(7) && rand_f() < 0.5f)
    {
        func_80800000_bsvanswim(self);
    }
    if (anctrl_isAt(anctrl, 0.01f))
    {
        func_8009DEC0(self, 0x46F, 0.85f, 1.15f, 16000, 16000);
    }
    if (bastick_getZone(self) == 1)
    {
        next = 0x11C;
    }
    if (!player_inWater(self))
    {
        next = 0x11A;
    }
    if (player_atWaterSurface(self) && bakey_pressed(self, 8))
    {
        next = 0x115;
    }
    _bsvan_entrypoint_3(self);
    bs_setState(self, next);
}

void func_808005E8_bsvanswim()
{
    func_80800174_bsvanswim();
}

s32 bsvanswim_entrypoint_1(s32 arg0)
{
    return D_80800990_bsvanswim[arg0];
}

void func_8080061C_bsvanswim(PlayerState *self)
{
    func_80800114_bsvanswim(self);
    baanim_playForDuration_loopSmooth(self, 0xE8, 0.8f);
    func_8008CA4C(self, 2);
    baanim_setDurationRange(self, 0.3f, 1.5f);
    func_8008C9F0(self, 30.0f, 200.0f, 0.8f, 0.45f);
    yaw_setUpdateType(self, 3);
    yaw_setVelocityBounded(self, 500.0f, 5.0f);
    func_8009D2D8(self, 1);
    baphysics_set_type(self, 2);
}

void func_808006D0_bsvanswim(PlayerState *self)
{
    s32 next = 0;
    void *anctrl = baanim_getAnimCtrlPtr(self);

    if (anctrl_isAt(anctrl, 0.38f))
    {
        func_8009FD24(self, 1);
    }
    if (anctrl_isAt(anctrl, 0.88f))
    {
        func_8009FD24(self, 0);
    }
    if (anctrl_isAt(anctrl, 0.2f))
    {
        func_8009DE74(self, 0x40C, 0.9f, 1.1f);
    }
    if (anctrl_isAt(anctrl, 0.7f))
    {
        func_8009DE74(self, 0x40C, 0.9f, 1.1f);
    }
    func_808000B0_bsvanswim(self);
    if (bastick_getZone(self) == 0)
    {
        next = 0x11B;
    }
    if (!player_inWater(self))
    {
        next = 0x11A;
    }
    if (player_atWaterSurface(self) && bakey_pressed(self, 8))
    {
        next = 0x115;
    }
    _bsvan_entrypoint_3(self);
    bs_setState(self, next);
}

void func_80800808_bsvanswim()
{
    func_80800174_bsvanswim();
}

s32 bsvanswim_entrypoint_2(s32 arg0)
{
    return D_808009A0_bsvanswim[arg0];
}

void func_8080083C_bsvanswim(s32 arg0)
{
    _bsrest_entrypoint_14();
    func_80800174_bsvanswim(arg0);
}

void func_80800864_bsvanswim(s32 arg0)
{
    func_80800114_bsvanswim();
    _bsrest_entrypoint_16(arg0);
}

void func_8080088C_bsvanswim(PlayerState *self)
{
    s32 next = 0;

    if (_bsrest_entrypoint_20(self))
    {
        next = 0x11B;
    }
    _bsvan_entrypoint_3(self);
    bs_setState(self, next);
}

s32 bsvanswim_entrypoint_3(s32 arg0)
{
    return D_808009B0_bsvanswim[arg0];
}

void func_808008E4_bsvanswim(s32 arg0)
{
    func_80800114_bsvanswim();
    _bsdrone_entrypoint_0(arg0);
}

void func_8080090C_bsvanswim(s32 arg0)
{
    _bsdrone_entrypoint_1();
    _bsvan_entrypoint_3(arg0);
}

void func_80800934_bsvanswim(s32 arg0)
{
    _bsdrone_entrypoint_2();
    func_80800174_bsvanswim(arg0);
}

s32 bsvanswim_entrypoint_4(s32 arg0)
{
    return D_808009C0_bsvanswim[arg0];
}
