#include "bs/ride.h"
#include "ba/anim.h"
#include "core2/1E6B900.h"
#include "core2/1E75920.h"
#include "core2/1E78170.h"

extern s32 D_808009C0_bsride[];
extern s32 D_80800A70_bsride[];
extern s32 D_80800A80_bsride[];
extern s32 D_80800A90_bsride[];

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/ride/func_80800000_bsride.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/ride/func_8080008C_bsride.s")

void func_808000F0_bsride(PlayerState *arg0)
{
    func_8009EAE8(0);
    func_8080008C_bsride(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/ride/func_8080011C_bsride.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/ride/func_808004D8_bsride.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/ride/func_80800524_bsride.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/ride/func_8080066C_bsride.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/ride/func_80800878_bsride.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/ride/func_80800904_bsride.s")

s32 bsride_entrypoint_3(s32 arg0)
{
    return D_80800A90_bsride[arg0];
}
