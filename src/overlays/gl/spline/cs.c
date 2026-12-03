#include "common.h"
#include "core2/1EA9160.h"
#include "core2/anctrl.h"
#include "core2/1EDB4D0.h"

s32 glsplinecs_entrypoint_0(s32 arg0, s32 arg1, s32 arg2) {
    func_800D035C(1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/cs/func_8080002C_glsplinecs.s")
#else
// NONMATCHING: scheduling only: IDO hoists `arg2 >> 16` / `arg2 << 4` above the float->u32 conversions and adds a `move t8,t7` before the first xor-insert
void *func_80105494(Actor *);

typedef struct {
    u8 pad0[0x40];
    u32 unk40_23 : 9;
    u32 unk40_14 : 9;
    u32 unk40_5 : 9;
    u32 pad40_0 : 5;
    u32 pad44_29 : 3;
    u32 unk44_20 : 9;
    u32 pad44_0 : 20;
} Unk8080002C;

void func_8080002C_glsplinecs(s32 arg0, Actor *arg1, s32 arg2) {
    Unk8080002C *p;

    p = func_80105494(arg1);
    p->unk40_14 = arg1->rotation[1];
    p->unk40_23 = arg2 >> 16;
    p->unk40_5 = arg1->rotation[0];
    p->unk44_20 = arg2;
    arg1->unk54 = p->unk40_14;
    arg1->unk50 = p->unk40_5;
}
#endif

void *func_80105494(Actor *);

typedef struct {
    u32 pad0_24 : 8;
    u32 unk0_11 : 13;
    u32 pad0_0 : 11;
    u8 pad4[0x8];
    f32 unkC;
    u8 pad10[0x28];
    f32 unk38;
    f32 unk3C;
    u8 pad40[4];
    u8 unk44_7 : 1;
    u32 unk44_5 : 2;
} Unk80800228;

void func_80800228_glsplinecs(u8 *arg0, Actor *arg1, s32 arg2, s32 arg3, s32 *arg4) {
    Unk80800228 *p;

    p = func_80105494(arg1);
    p->unk44_5 = arg3;
    if (*arg4 == 0x10006) {
        p->unk38 = p->unkC;
        p->unk3C = (f32)arg2 / 4000000.0f;
        p->unk44_7 = 0;
    } else if (*arg4 == 0x10005) {
        p->unk38 = *(f32 *)(arg0 + 0x190);
        p->unk3C = *(f32 *)(arg0 + 0x190) + (f32)arg4[p->unk0_11];
        p->unk44_7 = 1;
    }
}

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
