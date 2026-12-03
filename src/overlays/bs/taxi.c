#include "bs/taxi.h"
#include "ba/anim.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/stick.h"
#include "core2/1E75710.h"
#include "core2/1E78BF0.h"
#include "core2/1ECA640.h"

void func_80800000_bstaxi(PlayerState* self)
{
    f32 sp1C = bastick_getZonePosition(self);

    if (!bastick_getZone(self)) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
    } else {
        baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp1C, 30.0f, 200.0f));
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/func_80800064_bstaxi.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/bstaxi_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/bstaxi_entrypoint_1.s")

void bstaxi_entrypoint_2(PlayerState* self)
{
    self->unk160.word = 0;
    bstaxi_entrypoint_0(self);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/bstaxi_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/bstaxi_entrypoint_4.s")

extern s32 D_80802130_bstaxi[];

s32 bstaxi_entrypoint_5(s32 arg0)
{
    return D_80802130_bstaxi[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/func_80800420_bstaxi.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/func_808004A8_bstaxi.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/func_80800524_bstaxi.s")

void func_808005B8_bstaxi(PlayerState* self)
{
    baroll_setIdeal(self, 0.0f);
    func_8009BF5C(self, 0.0f);
    bstaxi_entrypoint_0(self);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/func_808005F0_bstaxi.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/func_808006F4_bstaxi.s")

extern s32 D_80802188_bstaxi[];

s32 bstaxi_entrypoint_6(s32 arg0)
{
    return D_80802188_bstaxi[arg0];
}

void bstaxi_entrypoint_7(PlayerState* self)
{
    bstaxi_entrypoint_0(self);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/bstaxi_entrypoint_8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/bstaxi_entrypoint_9.s")

extern s32 D_80802198_bstaxi[];

s32 bstaxi_entrypoint_10(s32 arg0)
{
    return D_80802198_bstaxi[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/func_80800A18_bstaxi.s")

void bstaxi_entrypoint_11(PlayerState* self)
{
    func_80800A18_bstaxi(self,0);
    bstaxi_entrypoint_0(self);
}

void bstaxi_entrypoint_12(PlayerState* self)
{
    bstaxi_entrypoint_1(self);
    func_8009FFD8(self, 1, 1, 3, 2);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    func_80800A18_bstaxi(self, 1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/bstaxi_entrypoint_13.s")

extern s32 D_808021A8_bstaxi[];

s32 bstaxi_entrypoint_14(s32 arg0)
{
    return D_808021A8_bstaxi[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/bstaxi_entrypoint_15.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/bstaxi_entrypoint_16.s")

void bstaxi_entrypoint_17(PlayerState* self)
{
    baphysics_reset_gravity(self);
    func_8009BF5C(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    bstaxi_entrypoint_0(self);
}

extern s32 D_808021B8_bstaxi[];

s32 bstaxi_entrypoint_18(s32 arg0)
{
    return D_808021B8_bstaxi[arg0];
}

void bstaxi_entrypoint_19(PlayerState* self)
{
    bstaxi_entrypoint_0(self);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/bstaxi_entrypoint_20.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/bstaxi_entrypoint_21.s")

extern s32 D_808021C8_bstaxi[];

s32 bstaxi_entrypoint_22(s32 arg0)
{
    return D_808021C8_bstaxi[arg0];
}

void bstaxi_entrypoint_23(PlayerState* self)
{
    bstaxi_entrypoint_0(self);
}

void bstaxi_entrypoint_24(PlayerState* self)
{
    bstaxi_entrypoint_1(self);
    baanim_playForDuration_onceSmooth(self, 0x128, 1.4f);
    func_8009FFD8(self, 1, 1, 3, 2);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/bstaxi_entrypoint_25.s")

extern s32 D_808021D8_bstaxi[];

s32 bstaxi_entrypoint_26(s32 arg0)
{
    return D_808021D8_bstaxi[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/func_80801600_bstaxi.s")

void bstaxi_entrypoint_27(PlayerState* self)
{
    func_80801600_bstaxi(self,0);
    bstaxi_entrypoint_0(self);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/bstaxi_entrypoint_28.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/bstaxi_entrypoint_29.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/bstaxi_entrypoint_30.s")

extern s32 D_808021E8_bstaxi[];

s32 bstaxi_entrypoint_31(s32 arg0)
{
    return D_808021E8_bstaxi[arg0];
}

void bstaxi_entrypoint_32(PlayerState* self)
{
    func_80090A2C(self);
    bstaxi_entrypoint_0(self);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/bstaxi_entrypoint_33.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/taxi/bstaxi_entrypoint_34.s")

extern s32 D_808021F8_bstaxi[];

s32 bstaxi_entrypoint_35(s32 arg0)
{
    return D_808021F8_bstaxi[arg0];
}
