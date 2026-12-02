#include "ba/sub.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ u8 unkC;
    u8 padD[3];
    /* 0x10 */ f32 unk10;
    u8 pad14[4];
    /* 0x18 */ f32 unk18;
    u8 pad1C[8];
    /* 0x24 */ f32 unk24;
    /* 0x28 */ s32 unk28;
    u8 pad2C[0x28];
    /* 0x54 */ f32 unk54;
    /* 0x58 */ f32 unk58;
    u8 pad5C;
    /* 0x5D */ u8 unk5D;
    /* 0x5E */ u8 unk5E;
} BaSub;

typedef struct {
    u8 pad0[0x130];
    /* 0x130 */ BaSub *sub;
} PlayerStateBaSub;

#define SUB(ps) (((PlayerStateBaSub *)(ps))->sub)

PlayerState *character_getPlayerState();
s32 func_800C2FDC(u8 id);
void _chping_entrypoint_0(s32);
void _bawobble_entrypoint_2(PlayerState *);
void func_80800008_basub();
void func_80800458_basub();

s32 basub_entrypoint_0() 
{
    return 0x6C;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/sub/func_80800008_basub.s")

void func_808000CC_basub(PlayerState *arg0) {
    SUB(arg0)->unk58 = 0.0f;
    SUB(arg0)->unk5E = 0;
    SUB(arg0)->unk54 = 0.0f;
    SUB(arg0)->unk5D = 0;
    func_80800008_basub(arg0, 1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/sub/func_80800110_basub.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/sub/func_80800254_basub.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/sub/func_80800358_basub.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/sub/func_80800458_basub.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/sub/func_808004C8_basub.s")

void basub_entrypoint_1(s32 arg0)
{
    func_80800458_basub(arg0, 0x5);
}

f32 basub_entrypoint_2(PlayerState *arg0) {
    BaSub *sub = SUB(arg0);

    if (0.0f < sub->unk4) {
        return sub->unk0;
    }
    return 0.0f;
}

void basub_entrypoint_3(PlayerState *arg0, f32 arg1, f32 arg2) {
    if (!(0.0f < SUB(arg0)->unk4)) {
        SUB(arg0)->unk0 = arg1;
        SUB(arg0)->unk4 = arg2;
        SUB(arg0)->unk8 = SUB(arg0)->unk4;
    }
}

void basub_entrypoint_4(void) {
    _chping_entrypoint_0(character_getPlayerState()->unk184);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/sub/basub_entrypoint_5.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/sub/basub_entrypoint_6.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/sub/basub_entrypoint_7.s")

void basub_entrypoint_8(PlayerState *arg0, f32 arg1) {
    BaSub *sub = SUB(arg0);
    u8 n = sub->unk5E;

    if (sub->unk28 + n < 10) {
        sub->unk5E = n + 1;
        SUB(arg0)->unk58 = 0.35f;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/sub/func_80800834_basub.s")

void basub_entrypoint_9(PlayerState *arg0) {
    func_80800458_basub(arg0, 0x2C);
    func_800C2FDC(SUB(arg0)->unkC);
    SUB(arg0)->unkC = 0;
    _bawobble_entrypoint_2(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/sub/basub_entrypoint_10.s")

void basub_entrypoint_11(PlayerState *arg0, f32 arg1) {
    SUB(arg0)->unk10 = arg1;
}

void basub_entrypoint_12(PlayerState *arg0, f32 arg1) {
    SUB(arg0)->unk18 = arg1;
}

void basub_entrypoint_13(PlayerState *arg0, f32 arg1) {
    SUB(arg0)->unk24 = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/sub/basub_entrypoint_14.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/sub/basub_entrypoint_15.s")
