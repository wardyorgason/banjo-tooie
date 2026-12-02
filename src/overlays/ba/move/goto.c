#include "common.h"
#include "ba/playerstate.h"
#include "ba/physics.h"
#include "core2/1E75920.h"
#include "core2/1EC8070.h"

typedef struct {
    u8 pad0[0x4];
    /* 0x04 */ f32 unk4[3];
    u8 pad10[0x54 - 0x10];
    /* 0x54 */ u8 unk54;
    /* 0x55 */ u8 unk55;
    /* 0x56 */ u8 unk56;
    u8 pad57[0x1];
    /* 0x58 */ f32 unk58[3];
    /* 0x64 */ f32 unk64[3];
    /* 0x70 */ f32 unk70;
    /* 0x74 */ f32 unk74;
    /* 0x78 */ f32 unk78;
    /* 0x7C */ s32 unk7C;
    /* 0x80 */ s32 unk80;
} BaMoveGoto;

#define GOTO(self) ((BaMoveGoto *)(self)->unkC8)

void func_80800000_bamovegoto(PlayerState *self, s32 arg1);

void func_80800000_bamovegoto(PlayerState *self, s32 arg1) {
    if (arg1 == 0 || arg1 == 6) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        func_8009BA9C(self, NULL);
    }
    GOTO(self)->unk54 = arg1;
}

void bamovegoto_entrypoint_0(PlayerState *self) {
    GOTO(self)->unk80 = 0;
    GOTO(self)->unk7C = 0;
    GOTO(self)->unk78 = 0.0f;
    GOTO(self)->unk55 = 1;
    GOTO(self)->unk56 = 0;
    GOTO(self)->unk54 = 0;
    GOTO(self)->unk70 = 1.0f;
    GOTO(self)->unk74 = 0;
    ml_vec3f_clear(GOTO(self)->unk58);
    ml_vec3f_clear(GOTO(self)->unk64);
}

void bamovegoto_entrypoint_1(PlayerState *self) {
    ml_vec3f_copy(GOTO(self)->unk4, GOTO(self)->unk64);
    player_setCoords(self, GOTO(self)->unk64);
    func_80800000_bamovegoto(self, 6);
}

f32 bamovegoto_entrypoint_2(PlayerState *self) {
    return GOTO(self)->unk74;
}

f32 bamovegoto_entrypoint_3(PlayerState *self) {
    return ml_vec3f_distance(GOTO(self)->unk58, GOTO(self)->unk64);
}

s32 bamovegoto_entrypoint_4(PlayerState *self) {
    return GOTO(self)->unk54 == 6;
}

void bamovegoto_entrypoint_5(PlayerState *arg0)
{
    func_80800000_bamovegoto(arg0,0);
}

void bamovegoto_entrypoint_6(PlayerState *self) {
    GOTO(self)->unk54 = 0;
}

void bamovegoto_entrypoint_7(PlayerState *self, f32 arg1) {
    GOTO(self)->unk70 = arg1;
}

void bamovegoto_entrypoint_8(PlayerState *self, f32 arg1) {
    GOTO(self)->unk78 = arg1;
}

void bamovegoto_entrypoint_9(PlayerState *self, s32 arg1) {
    GOTO(self)->unk55 = arg1;
}

void bamovegoto_entrypoint_10(PlayerState *self, s32 arg1) {
    GOTO(self)->unk56 = arg1;
}

void bamovegoto_entrypoint_11(PlayerState *self, s32 arg1, s32 arg2) {
    GOTO(self)->unk80 = arg1;
    GOTO(self)->unk7C = arg2;
}

void bamovegoto_entrypoint_12(PlayerState *self, f32 *arg1) {
    ml_vec3f_copy(GOTO(self)->unk64, arg1);
}

void bamovegoto_entrypoint_13(PlayerState *self) {
    baphysics_set_type(self, 0xC);
    if (GOTO(self)->unk55 == 1) {
        func_80800000_bamovegoto(self, 2);
    } else {
        func_80800000_bamovegoto(self, 4);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/move/goto/bamovegoto_entrypoint_14.s")
