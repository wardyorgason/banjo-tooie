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

extern f32 time_getDelta(void);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern f32 ml_mapNormal_f(f32, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/move/goto/bamovegoto_entrypoint_14.s")
#else
// NONMATCHING: float register numbers differ (f14 vs f16 etc); jump table label
typedef struct {
    u8 pad0[0x4];
    /* 0x04 */ f32 unk4[3];
    /* 0x10 */ f32 unk10[3];
    u8 pad1C[0x28 - 0x1C];
    /* 0x28 */ f32 unk28[3];
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    u8 pad3C[0x54 - 0x3C];
    /* 0x54 */ u8 unk54;
    /* 0x55 */ u8 unk55;
    /* 0x56 */ u8 unk56;
    u8 pad57[0x1];
    /* 0x58 */ f32 unk58[3];
    /* 0x64 */ f32 unk64[3];
    /* 0x70 */ f32 unk70;
    /* 0x74 */ f32 unk74;
    /* 0x78 */ f32 unk78;
    /* 0x7C */ void (*unk7C)(PlayerState*, f32*, f32);
    /* 0x80 */ f32 (*unk80)(PlayerState*, f32);
} BaMoveGoto2;

#define GOTO2(self) ((BaMoveGoto2 *)(self)->unkC8)

void bamovegoto_entrypoint_14(PlayerState *self)
{
    f32 sp64;
    f32 sp60;
    f32 sp54[3];
    f32 sp48[3];
    f32 sp44;
    f32 sp38[3];
    f32 *v;

    switch (GOTO2(self)->unk54) {
    case 0:
    case 1:
    case 6:
        break;
    case 2:
        player_getCoords(self, GOTO2(self)->unk58);
        if (GOTO2(self)->unk78 != 0.0f) {
            ml_getdiff_vec3f(sp54, GOTO2(self)->unk64, GOTO2(self)->unk58);
            GOTO2(self)->unk70 = ml_vec2f_magnitude(sp54) / GOTO2(self)->unk78;
        }
        GOTO2(self)->unk74 = 0.0f;
        func_8009BA9C(self, NULL);
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        func_80800000_bamovegoto(self, 3);
        break;
    case 3:
        GOTO2(self)->unk74 += time_getDelta();
        sp64 = ml_map_f(GOTO2(self)->unk74, 0.0f, GOTO2(self)->unk70, 0.0f, 1.0f);
        if (GOTO2(self)->unk80 != NULL) {
            sp60 = GOTO2(self)->unk80(self, sp64);
        } else {
            sp60 = sp64;
        }
        ml_vec3f_copy(sp48, GOTO2(self)->unk4);
        GOTO2(self)->unk4[0] = ml_mapNormal_f(sp60, GOTO2(self)->unk58[0], GOTO2(self)->unk64[0]);
        GOTO2(self)->unk4[1] = ml_mapNormal_f(sp60, GOTO2(self)->unk58[1], GOTO2(self)->unk64[1]);
        GOTO2(self)->unk4[2] = ml_mapNormal_f(sp60, GOTO2(self)->unk58[2], GOTO2(self)->unk64[2]);
        if (GOTO2(self)->unk7C != NULL) {
            GOTO2(self)->unk7C(self, GOTO2(self)->unk4, sp64);
        }
        ml_getdiff_vec3f(GOTO2(self)->unk10, GOTO2(self)->unk4, sp48);
        ml_vec3f_apply_scale(GOTO2(self)->unk10, 1.0f / time_getDelta());
        baphysics_set_target_horizontal_velocity(self, ml_vec3f_magnitude(GOTO2(self)->unk10));
        if (sp64 == 1.0f) {
            func_80800000_bamovegoto(self, 6);
        }
        break;
    case 4:
        player_getCoords(self, GOTO2(self)->unk58);
        func_80800000_bamovegoto(self, 5);
        break;
    case 5:
        sp44 = time_getDelta();
        ml_getdiff_vec3f(sp38, GOTO2(self)->unk64, GOTO2(self)->unk4);
        sp38[1] = 0.0f;
        v = sp38;
        if (GOTO2(self)->unk78 * sp44 >= ml_vec2f_magnitude(v)) {
            func_80800000_bamovegoto(self, 6);
        } else {
            ml_vec3f_set_length(v, GOTO2(self)->unk78);
        }
        GOTO2(self)->unk10[0] = sp38[0];
        GOTO2(self)->unk10[2] = sp38[2];
        if (GOTO2(self)->unk56 != 0) {
            GOTO2(self)->unk10[1] += GOTO2(self)->unk34 * sp44;
            if (GOTO2(self)->unk10[1] < GOTO2(self)->unk38) {
                GOTO2(self)->unk10[1] = GOTO2(self)->unk38;
            }
        }
        ml_getScaledVec3f(GOTO2(self)->unk28, GOTO2(self)->unk10, sp44);
        baphysics_set_target_horizontal_velocity(self, ml_vec3f_magnitude(GOTO2(self)->unk10));
        ml_vec3f_add(GOTO2(self)->unk4, GOTO2(self)->unk28);
        break;
    }
}
#endif
