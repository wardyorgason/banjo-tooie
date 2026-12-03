#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/_lagoonmid/gcmapsects_lagoonmid_entrypoint_0.s")

typedef struct {
    u8 pad0[0x7E];
    /* 0x7E */ u8 unk7E;
} LagoonMidActor;

extern s16 D_808002F4_gcmapsects_lagoonmid[];

void func_800E39A8(f32 *, f32 *);
f32 ml_absNormalizeAngle_f(f32);
f32 ml_normalizeAngle_f(f32);
s32 func_800E3E8C(void *, f32);

void gcmapsects_lagoonmid_entrypoint_1(LagoonMidActor *arg0) {
    f32 sp2C[3];
    f32 sp20[3];

    func_800E39A8(sp2C, sp20);
    sp20[0] = ml_absNormalizeAngle_f(sp20[0]);
    sp20[1] = ml_normalizeAngle_f(sp20[1]);
    if (arg0->unk7E != 0) {
        if ((sp2C[1] < 8000.0f && sp20[0] < -20.0f) ||
            (sp2C[1] < 6000.0f && sp20[0] < 0.0f)) {
            arg0->unk7E = 0;
        }
    }
    if (arg0->unk7E != 0) {
        if (sp2C[1] < 4000.0f && 0.0f <= sp20[0]) {
            arg0->unk7E = func_800E3E8C(&D_808002F4_gcmapsects_lagoonmid, 982.0f);
        }
    }
}