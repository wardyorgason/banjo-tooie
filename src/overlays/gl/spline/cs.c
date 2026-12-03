#include "common.h"
#include "core2/1EA9160.h"
#include "core2/anctrl.h"
#include "core2/1EDB4D0.h"

s32 glsplinecs_entrypoint_0(s32 arg0, s32 arg1, s32 arg2) {
    func_800D035C(1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/cs/func_8080002C_glsplinecs.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/cs/func_80800228_glsplinecs.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/cs/func_80800310_glsplinecs.s")

extern AnimCtrl *func_801042B8(Actor *);

s32 func_808003A8_glsplinecs(Actor *arg0) {
    AnimCtrl *p;

    p = func_80104248(arg0);
    if (p == NULL) {
        p = func_801042B8(arg0);
        anctrl_reset(p);
    }
    return (s32)p;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/cs/glsplinecs_entrypoint_1.s")
