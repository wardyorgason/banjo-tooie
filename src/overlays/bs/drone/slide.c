#include "bs/drone/slide.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/data.h"
#include "ba/physics.h"
#include "ba/timer.h"
#include "core2/1E75710.h"
#include "core2/1E76CC0.h"
#include "core2/1E78BF0.h"

void func_800963C0(PlayerState *, f32 *);
s32 func_800F1988(f32 *, f32 *, f32 *);
void func_8009BF5C(PlayerState *, f32);
void func_800A4E30(PlayerState *);

void func_80800000_bsdroneslide(PlayerState *arg0, s32 arg1, f32 arg2) {
    baanim_playForDuration_loopSmooth(arg0, arg1, arg2);
    func_8009FFD8(arg0, 1, 1, 3, 3);
    func_8009BFE4(arg0, 800.0f, 8.0f);
    baphysics_set_target_horizontal_velocity(arg0, 0.0f);
    func_8009D658(arg0);
    _batimer_set(arg0, 10, 1.0f);
}

void func_80800080_bsdroneslide(PlayerState *arg0, s32 arg1) {
    f32 sp2C;
    s32 sp28;

    switch (arg1) {
    case 1:
        _badata_entrypoint_13(arg0, &sp28, &sp2C);
        func_80800000_bsdroneslide(arg0, sp28, sp2C);
        break;
    case 2:
        _badata_entrypoint_12(arg0, &sp28, &sp2C);
        func_80800000_bsdroneslide(arg0, sp28, sp2C);
        break;
    }
    arg0->unk190.bytes[0] = arg1;
}

void func_80800110_bsdroneslide(PlayerState *arg0, f32 *arg1, f32 *arg2) {
    f32 sp1C[3];

    func_800963C0(arg0, sp1C);
    func_800F1988(sp1C, arg1, arg2);
}

void bsdroneslide_entrypoint_0(PlayerState *arg0) {
    f32 yaw;
    f32 sp30;
    f32 sp2C;
    s32 sp28;

    arg0->unk190.bytes[0] = 0;
    sp28 = 1;
    if (func_8008E148(arg0) != 0) {
        func_80800110_bsdroneslide(arg0, &sp30, &sp2C);
        yaw = ml_normalizeAngle_f(yaw_get(arg0) - sp2C);
        if (yaw < 90.0f || yaw > 270.0f) {
            sp28 = 2;
        }
        baphysics_set_target_yaw(arg0, sp2C);
    }
    func_80800080_bsdroneslide(arg0, sp28);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/drone/slide/func_808001F4_bsdroneslide.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/drone/slide/bsdroneslide_entrypoint_1.s")

void bsdroneslide_entrypoint_2(PlayerState *arg0) {
    func_8009BF5C(arg0, 0.0f);
    func_800A4E30(arg0);
}
