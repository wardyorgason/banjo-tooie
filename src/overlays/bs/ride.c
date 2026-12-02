#include "bs/ride.h"
#include "ba/anim.h"
#include "core2/1E6B900.h"
#include "core2/1E75920.h"
#include "core2/1E78170.h"
#include "ba/roll.h"
#include "core2/1E77A20.h"
#include "core2/1E6F080.h"
#include "core2/1E72EA0.h"
#include "core2/1E75710.h"
#include "core2/anctrl.h"
#include "ba/flag.h"
#include "ba/physics.h"
#include "core2/1E78BF0.h"
#include "su/baddiefind.h"

void func_800A34E4(PlayerState *, s32);
f32 _chhandcart_entrypoint_1(s32);
void _chflysaucer_entrypoint_0(s32, f32);

extern s32 D_808009C0_bsride[];
extern s32 D_80800A70_bsride[];
extern s32 D_80800A80_bsride[];
extern s32 D_80800A90_bsride[];

void func_80800000_bsride(PlayerState *self)
{
    self->unk15C.word = (s32)_subaddiefind_entrypoint_2(func_8009EA64(), 0)->unk0;
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    func_800A34E4(self, 0);
    func_800961AC(self, 8);
    func_8009FFD8(self, 1, 1, 3, 7);
    func_800947EC(self, 1, 1);
}

void func_8080008C_bsride(self)
PlayerState *self;
{
    self->unk15C.word = 0;
    func_800947EC(self, 1, 0);
    func_800A34E4(self, 1);
    func_800961AC(self, 1);
    baroll_setIdeal(self, 0.0f);
    func_8009BF5C(self, 0.0f);
}

void func_808000F0_bsride(PlayerState *arg0)
{
    func_8009EAE8(0);
    func_8080008C_bsride(arg0);
}

void func_8080011C_bsride(PlayerState *self)
{
    if (func_8009E6EC(self) == 0x28)
    {
        func_808000F0_bsride(self);
        func_8009E830(self, 2);
    }
    else
    {
        func_80099B94(self);
    }
}

void func_8080016C_bsride()
{
    func_8080008C_bsride();
}

void func_8080018C_bsride(PlayerState *arg0)
{
    func_80800000_bsride(arg0);
    baanim_playForDuration_loopSmooth(arg0, 0x256, 0.9f);
    player_getCoords(arg0, (f32 *)((u8 *)arg0 + 0x16C));
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/ride/func_808001CC_bsride.s")

s32 bsride_entrypoint_0(s32 arg0)
{
    return D_808009C0_bsride[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/ride/func_808002A0_bsride.s")

void func_808004AC_bsride(PlayerState *arg0)
{
    func_80093230(arg0, 1.0f);
    func_8080008C_bsride(arg0);
}

void func_808004D8_bsride(PlayerState *self)
{
    func_80800000_bsride(self);
    baanim_playForDuration_loopSmooth(self, 0x281, 0.7f);
    func_80093230(self, 1.35f);
    self->unk160.word = 0;
}

void func_80800524_bsride(PlayerState *self)
{
    s32 next_state = 0;

    if (self->unk160.word == 1 && baanim_isStopped(self))
    {
        baanim_playForDuration_loopSmooth(self, 0x281, 0.7f);
        self->unk160.word = 0;
    }
    if (self->unk15C.word == 0)
    {
        next_state = 0x2F;
    }
    bs_setState(self, next_state);
}

s32 bsride_entrypoint_1(s32 arg0)
{
    return D_80800A70_bsride[arg0];
}

void func_808005B8_bsride()
{
    func_8080008C_bsride();
}

void func_808005D8_bsride(PlayerState *arg0)
{
    func_80800000_bsride(arg0);
    baanim_playForDuration_loopSmooth(arg0, 0x83, 1.8f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/ride/func_8080060C_bsride.s")

void func_8080066C_bsride(PlayerState *self)
{
    if (func_8009E6EC(self) == 0x28)
    {
        func_808000F0_bsride(self);
        func_8009E830(self, 2);
    }
    else
    {
        func_80099B94(self);
    }
}

s32 bsride_entrypoint_2(s32 arg0)
{
    return D_80800A80_bsride[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/ride/func_808006D0_bsride.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/ride/func_80800798_bsride.s")

void func_8080084C_bsride(s32 arg0)
{
    func_808006D0_bsride(arg0,0);
    func_8080008C_bsride(arg0);
}

void func_80800878_bsride(PlayerState *self)
{
    func_80800000_bsride(self);
    baanim_playForDuration_loopSmooth(self, 0x481, 0.83f);
    func_8009FFD8(self, 1, 1, 3, 7);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    func_800A34E4(self, 0);
    func_800961AC(self, 6);
    self->unk160.word = 0;
    func_808006D0_bsride(self, 1);
}

void func_80800904_bsride(PlayerState *self)
{
    AnimCtrl *anctrl;
    s32 next_state;

    anctrl = baanim_getAnimCtrlPtr(self);
    next_state = 0;
    switch (self->unk160.word)
    {
        case 1:
            break;
        case 2:
            baflag_set(self, 0x2E);
            break;
    }
    if (self->unk15C.word)
    {
        _chflysaucer_entrypoint_0(self->unk15C.word, anctrl_getAnimTimer(anctrl));
    }
    else
    {
        next_state = 0x2F;
    }
    bs_setState(self, next_state);
}

s32 bsride_entrypoint_3(s32 arg0)
{
    return D_80800A90_bsride[arg0];
}
