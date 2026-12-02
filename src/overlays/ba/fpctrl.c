#include "common.h"
#include "ba/playerstate.h"

typedef struct {
    s32 unk0;
    f32 unk4[3];
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    u8 unk14;
    u8 pad15[3];
    f32 unk18;
} BaFpCtrl;

typedef struct {
    u8 pad0[0x90];
    BaFpCtrl *fpctrl; /* 0x90 */
} FpCtrlPlayerState;

#define FPCTRL(self) (((FpCtrlPlayerState *)(self))->fpctrl)

s32 func_800A4C68(PlayerState *);
PlayerState *func_800A4CA8(PlayerState *);
void func_800C51A4(s32, s32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void _baeggcursor_entrypoint_6(PlayerState *, s32);
void _ncba1p_entrypoint_6(PlayerState *self, f32[3]);
void func_808005FC_bafpctrl(PlayerState *self, f32 arg1[3]);
void bafpctrl_entrypoint_14(PlayerState *self, s32 arg1);

s32 bafpctrl_entrypoint_0() 
{
    return 0x1C;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/func_80800008_bafpctrl.s")

void func_808000DC_bafpctrl(PlayerState *self, s32 arg1, f32 arg2) {
    FPCTRL(self)->unk18 = arg2;
    func_800C51A4(func_800A4C68(self), arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/func_80800114_bafpctrl.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/func_8080022C_bafpctrl.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/func_808002A4_bafpctrl.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/func_808003BC_bafpctrl.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/func_80800424_bafpctrl.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/func_808005FC_bafpctrl.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/func_8080064C_bafpctrl.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/func_80800704_bafpctrl.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/func_80800880_bafpctrl.s")

void func_808008CC_bafpctrl(PlayerState *self) {
    f32 sp1C[3];

    func_808005FC_bafpctrl(self, sp1C);
    _ncba1p_entrypoint_6(func_800A4CA8(self), sp1C);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/func_80800904_bafpctrl.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/func_80800970_bafpctrl.s")

s32 bafpctrl_entrypoint_1(PlayerState *self) {
    return FPCTRL(self)->unk11;
}

s32 bafpctrl_entrypoint_2(PlayerState *self) {
    return FPCTRL(self)->unk12;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/bafpctrl_entrypoint_3.s")

s32 bafpctrl_entrypoint_4(PlayerState *self) {
    return FPCTRL(self)->unk10;
}

s32 bafpctrl_entrypoint_5(PlayerState *self) {
    return FPCTRL(self)->unk14 == 2;
}

s32 bafpctrl_entrypoint_6(PlayerState *self) {
    return FPCTRL(self)->unk13;
}

void bafpctrl_entrypoint_7(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/bafpctrl_entrypoint_8.s")

void bafpctrl_entrypoint_9(PlayerState *self, s32 arg1) {
    FPCTRL(self)->unk11 = arg1;
}

void bafpctrl_entrypoint_10(PlayerState *self, s32 arg1) {
    FPCTRL(self)->unk12 = arg1;
}

void bafpctrl_entrypoint_11(PlayerState *self, s32 arg1, s32 arg2) {
    if (arg2) {
        FPCTRL(self)->unk0 |= arg1;
    } else {
        FPCTRL(self)->unk0 &= ~arg1;
    }
}

void bafpctrl_entrypoint_12(PlayerState *self, f32 arg1[3]) {
    ml_vec3f_copy(FPCTRL(self)->unk4, arg1);
}

void bafpctrl_entrypoint_13(PlayerState *self, s32 arg1) {
    FPCTRL(self)->unk13 = arg1;
    _baeggcursor_entrypoint_6(self, arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/bafpctrl_entrypoint_14.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/func_80800E30_bafpctrl.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/bafpctrl_entrypoint_15.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/bafpctrl_entrypoint_16.s")

void bafpctrl_entrypoint_17(PlayerState *self) {
    if (FPCTRL(self)->unk13) {
        bafpctrl_entrypoint_14(self, 1);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/bafpctrl_entrypoint_18.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/fpctrl/bafpctrl_entrypoint_19.s")
