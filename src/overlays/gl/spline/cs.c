#include "common.h"
#include "core2/1EA9160.h"
#include "core2/anctrl.h"
#include "core2/1EDB4D0.h"

s32 glsplinecs_entrypoint_0(s32 arg0, s32 arg1, s32 arg2) {
    func_800D035C(1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/cs/func_8080002C_glsplinecs.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/cs/func_80800228_glsplinecs.s")

extern AnimCtrl *func_801042B8(Actor *);

typedef struct {
    s32 pad0_11 : 21;
    s32 unk0_1 : 10;
    s32 unk0_0 : 1;
    u8 pad4[0x10];
    f32 unk14;
    u8 pad18[0x18];
    f32 unk30;
    f32 unk34;
} Unk80800310;

void *func_80105494(Actor *);
void *func_800D7520(s32);
f32 func_800C7AE4(void *, f32, f32);

void func_80800310_glsplinecs(Actor *arg0, Actor *arg1, s32 arg2, s32 arg3) {
    Unk80800310 *p;

    p = func_80105494(arg1);
    p->unk30 = p->unk14;
    p->unk34 = func_800C7AE4(func_800D7520(p->unk0_1), (f32)arg2 / 4000000.0f, 1.0f) / ((f32)arg3 * 0.25f);
}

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
