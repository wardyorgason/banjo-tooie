#include "bs/stonehead.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/func_80800000_bsstonehead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/func_80800060_bsstonehead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/func_808000CC_bsstonehead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/func_80800194_bsstonehead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/func_808003B8_bsstonehead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/func_808003F4_bsstonehead.s")

void bsstonehead_entrypoint_0(PlayerState* self)
{
    func_80800194_bsstonehead(self,0);
}

void bsstonehead_entrypoint_1(PlayerState* self)
{
    self->unk15C.word = 0;
    func_80800194_bsstonehead(self, 1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/bsstonehead_entrypoint_2.s")

extern s32 D_80801630_bsstonehead[];
s32 bsstonehead_entrypoint_3(s32 arg0)
{
    return D_80801630_bsstonehead[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/func_808005F0_bsstonehead.s")

void bsstonehead_entrypoint_4(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    self->unk15C.word = 0;
    func_808005F0_bsstonehead(self, 1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/bsstonehead_entrypoint_5.s")

void bsstonehead_entrypoint_6(PlayerState* self)
{
    _basudie_entrypoint_6(self);
}

extern s32 D_80801640_bsstonehead[];
s32 bsstonehead_entrypoint_7(s32 arg0)
{
    return D_80801640_bsstonehead[arg0];
}

void bsstonehead_entrypoint_8(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    _bsdrone_entrypoint_0(self);
}
void bsstonehead_entrypoint_9(PlayerState* self)
{
    _bsdrone_entrypoint_1(self);
}
void bsstonehead_entrypoint_10(PlayerState* self)
{
    func_80800000_bsstonehead(self);
    _bsdrone_entrypoint_2(self);
}
extern s32 D_80801650_bsstonehead[];
s32 bsstonehead_entrypoint_11(s32 arg0)
{
    return D_80801650_bsstonehead[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/func_808008CC_bsstonehead.s")

void bsstonehead_entrypoint_12(PlayerState* self)
{
    func_808008CC_bsstonehead(self,0);
    func_80800000_bsstonehead(self);
}

void bsstonehead_entrypoint_13(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    self->unk15C.word = 1;
    func_808008CC_bsstonehead(self, 1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/bsstonehead_entrypoint_14.s")

extern s32 D_80801660_bsstonehead[];
s32 bsstonehead_entrypoint_15(s32 arg0)
{
    return D_80801660_bsstonehead[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/func_80800B38_bsstonehead.s")

void bsstonehead_entrypoint_16(PlayerState* self)
{
    func_80800B38_bsstonehead(self,0);
    func_80800000_bsstonehead(self);
}

void bsstonehead_entrypoint_17(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    self->unk15C.word = 0;
    func_80800B38_bsstonehead(self, 1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/bsstonehead_entrypoint_18.s")

extern s32 D_80801670_bsstonehead[];
s32 bsstonehead_entrypoint_19(s32 arg0)
{
    return D_80801670_bsstonehead[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/bsstonehead_entrypoint_20.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/bsstonehead_entrypoint_21.s")

void bsstonehead_entrypoint_22(PlayerState* self)
{
    func_80800000_bsstonehead(self);
    func_80090A2C(self);
}
extern s32 D_80801680_bsstonehead[];
s32 bsstonehead_entrypoint_23(s32 arg0)
{
    return D_80801680_bsstonehead[arg0];
}

void bsstonehead_entrypoint_24(PlayerState* self)
{
    _baspin_entrypoint_1(self);
    func_80800000_bsstonehead(self);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/bsstonehead_entrypoint_25.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/bsstonehead_entrypoint_26.s")

extern s32 D_80801690_bsstonehead[];
s32 bsstonehead_entrypoint_27(s32 arg0)
{
    return D_80801690_bsstonehead[arg0];
}

void bsstonehead_entrypoint_28(PlayerState* self)
{
    _babounce_entrypoint_3(self);
    func_80800000_bsstonehead(self);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/bsstonehead_entrypoint_29.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/bsstonehead_entrypoint_30.s")

extern s32 D_808016A0_bsstonehead[];
s32 bsstonehead_entrypoint_31(s32 arg0)
{
    return D_808016A0_bsstonehead[arg0];
}

void bsstonehead_entrypoint_32(PlayerState* self)
{
    _bsrest_entrypoint_14(self);
    func_80800000_bsstonehead(self);
}
void bsstonehead_entrypoint_33(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    _bsrest_entrypoint_16(self);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/bsstonehead_entrypoint_34.s")

extern s32 D_808016B0_bsstonehead[];
s32 bsstonehead_entrypoint_35(s32 arg0)
{
    return D_808016B0_bsstonehead[arg0];
}

void bsstonehead_entrypoint_36(PlayerState* self)
{
    func_80800000_bsstonehead(self);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/bsstonehead_entrypoint_37.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/bsstonehead_entrypoint_38.s")

extern s32 D_808016C0_bsstonehead[];
s32 bsstonehead_entrypoint_39(s32 arg0)
{
    return D_808016C0_bsstonehead[arg0];
}

void bsstonehead_entrypoint_40(PlayerState* self)
{
    func_80800000_bsstonehead(self);
    func_80090A2C(self);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/bsstonehead_entrypoint_41.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/stonehead/bsstonehead_entrypoint_42.s")

extern s32 D_808016D0_bsstonehead[];
s32 bsstonehead_entrypoint_43(s32 arg0)
{
    return D_808016D0_bsstonehead[arg0];
}
