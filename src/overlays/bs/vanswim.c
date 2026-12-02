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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/vanswim/func_80800000_bsvanswim.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/vanswim/func_80800200_bsvanswim.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/vanswim/func_808002D0_bsvanswim.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/vanswim/func_8080049C_bsvanswim.s")

void func_808005E8_bsvanswim()
{
    func_80800174_bsvanswim();
}

s32 bsvanswim_entrypoint_1(s32 arg0)
{
    return D_80800990_bsvanswim[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/vanswim/func_8080061C_bsvanswim.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/vanswim/func_808006D0_bsvanswim.s")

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
