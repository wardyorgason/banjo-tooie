#include "bs/babykaz.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/yaw.h"
#include "core2/1E75710.h"
#include "core2/1E75920.h"
#include "core2/1E78BF0.h"

void _cheggclockwork_entrypoint_3(f32*, f32, s32, s32);

void bsbabykaz_entrypoint_0(PlayerState* self) {
    f32 sp24[3];
    s32 pad20;
    f32 sp1C;

    player_getCoords(self, sp24);
    sp1C = yaw_get(self);
    _cheggclockwork_entrypoint_3(sp24, sp1C, _bababykaz_entrypoint_4(self), self->unk160.word);
}

void func_80800050_bsbabykaz(PlayerState* self) {
    self->unk170 = 0.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_8080005C_bsbabykaz.s")

void func_808000F8_bsbabykaz(PlayerState* self) {
    if (bakey_pressed(self, 9)) {
        _bababykaz_entrypoint_7(self, 1);
    }
    _bababykaz_entrypoint_3(self);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_80800134_bsbabykaz.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_808001A8_bsbabykaz.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_80800214_bsbabykaz.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/bsbabykaz_entrypoint_1.s")

void func_808003D0_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_3(self);
}

void func_808003F0_bsbabykaz(PlayerState* self) {
    bsbabykaz_entrypoint_4(self);
    func_8009FFD8(self, 1, 1, 1, 2);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_80800438_bsbabykaz.s")

extern s32 D_80801730_bsbabykaz[];

s32 bsbabykaz_entrypoint_2(s32 arg0) {
    return D_80801730_bsbabykaz[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/bsbabykaz_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/bsbabykaz_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/bsbabykaz_entrypoint_5.s")

void func_8080072C_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_3(self);
    _bsdrone_entrypoint_2(self);
}
void func_80800754_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_4(self);
    _bsdrone_entrypoint_0(self);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_8080077C_bsbabykaz.s")

extern s32 D_80801740_bsbabykaz[];

s32 bsbabykaz_entrypoint_6(s32 arg0) {
    return D_80801740_bsbabykaz[arg0];
}

void func_808007EC_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_3(self);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_8080080C_bsbabykaz.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_80800864_bsbabykaz.s")

extern s32 D_80801750_bsbabykaz[];

s32 bsbabykaz_entrypoint_7(s32 arg0) {
    return D_80801750_bsbabykaz[arg0];
}

void func_808009C4_bsbabykaz(PlayerState* self)
{
    baphysics_reset_gravity(self);
    bsbabykaz_entrypoint_3(self);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_808009EC_bsbabykaz.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_80800B54_bsbabykaz.s")

extern s32 D_80801760_bsbabykaz[];

s32 bsbabykaz_entrypoint_8(s32 arg0) {
    return D_80801760_bsbabykaz[arg0];
}

void func_80800D18_bsbabykaz(PlayerState* self)
{
    _bsrest_entrypoint_14(self);
    bsbabykaz_entrypoint_3(self);
}
void func_80800D40_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_4(self);
    _bsrest_entrypoint_16(self);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_80800D68_bsbabykaz.s")

extern s32 D_80801770_bsbabykaz[];

s32 bsbabykaz_entrypoint_9(s32 arg0) {
    return D_80801770_bsbabykaz[arg0];
}

void func_80800DD4_bsbabykaz(PlayerState* self) {
    func_8009BF5C(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    bsbabykaz_entrypoint_3(self);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_80800E0C_bsbabykaz.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_80800EC8_bsbabykaz.s")

extern s32 D_80801780_bsbabykaz[];

s32 bsbabykaz_entrypoint_10(s32 arg0) {
    return D_80801780_bsbabykaz[arg0];
}

void func_80801014_bsbabykaz(PlayerState* self)
{
    func_80090A2C(self);
    func_800951B4(self);
    bsbabykaz_entrypoint_3(self);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_80801044_bsbabykaz.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_808010AC_bsbabykaz.s")

extern s32 D_80801790_bsbabykaz[];

s32 bsbabykaz_entrypoint_11(s32 arg0) {
    return D_80801790_bsbabykaz[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_80801134_bsbabykaz.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_808011EC_bsbabykaz.s")

void func_808012C4_bsbabykaz(PlayerState* self)
{
    func_80091E6C(self);
    bsbabykaz_entrypoint_3(self);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_808012EC_bsbabykaz.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/func_80801384_bsbabykaz.s")

extern s32 D_808017A0_bsbabykaz[];

s32 bsbabykaz_entrypoint_12(s32 arg0) {
    return D_808017A0_bsbabykaz[arg0];
}

void bsbabykaz_entrypoint_13(PlayerState* self)
{
    _bababykaz_entrypoint_7(self,1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/babykaz/bsbabykaz_entrypoint_14.s")
