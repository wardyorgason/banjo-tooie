#include "common.h"

typedef struct {
    s16 pad0;
    s16 pad2 : 5;
    s16 unk2_1 : 10;
    s16 unk2_0 : 1;
} GlSplineFuncsBits;

typedef struct {
    u8 pad0[0x44];
    f32 unk44;
    u8 pad48[8];
    f32 unk50;
    u8 pad54[0x23];
    u8 unk77;
} GlSplineFuncsActor;

s32 glsplinefuncs_entrypoint_0(s32, s32 *, f32 *, f32 *, s32, f32 *, f32 *);
void *func_80108474(s32, f32 *, s32);
void *func_80105494(void *);
void func_800D87D4(void *, s32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/funcs/glsplinefuncs_entrypoint_0.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/funcs/glsplinefuncs_entrypoint_1.s")
#else
// NONMATCHING: stack frame size/slots, and (arg1>>12)&0x3F is computed after the call instead of before
void glsplinefuncs_entrypoint_1(void *arg0, s32 arg1, s32 arg2) {
    s32 sp50;
    f32 sp48;
    f32 sp3C[3];
    f32 sp38;
    f32 sp34;
    GlSplineFuncsActor *actor;
    GlSplineFuncsBits *p;
    s32 sp4C;

    sp4C = (arg1 >> 12) & 0x3F;
    glsplinefuncs_entrypoint_0(arg1 & 0xFFF, &sp50, &sp48, sp3C, arg2, &sp38, &sp34);
    actor = func_80108474((s32)arg0, sp3C, (s32)sp38);
    p = func_80105494(actor);
    p->unk2_1 = sp50;
    *(f32 *)((u8 *)p + 0xC) = sp48;
    actor->unk50 = sp34;
    actor->unk77 |= 0x10;
    actor->unk44 = sp34;
    if (sp4C != 0) {
        func_800D87D4(actor, sp4C);
    }
}
#endif
