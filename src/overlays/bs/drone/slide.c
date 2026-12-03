#include "bs/drone/slide.h"
#include "ba/playerstate.h"

void func_800963C0(PlayerState *, f32 *);
s32 func_800F1988(f32 *, f32 *, f32 *);
void func_8009BF5C(PlayerState *, f32);
void func_800A4E30(PlayerState *);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/drone/slide/func_80800000_bsdroneslide.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/drone/slide/func_80800080_bsdroneslide.s")

void func_80800110_bsdroneslide(PlayerState *arg0, f32 *arg1, f32 *arg2) {
    f32 sp1C[3];

    func_800963C0(arg0, sp1C);
    func_800F1988(sp1C, arg1, arg2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/drone/slide/bsdroneslide_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/drone/slide/func_808001F4_bsdroneslide.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/drone/slide/bsdroneslide_entrypoint_1.s")

void bsdroneslide_entrypoint_2(PlayerState *arg0) {
    func_8009BF5C(arg0, 0.0f);
    func_800A4E30(arg0);
}
