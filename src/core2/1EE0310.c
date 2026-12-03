#include "core2/1EE0310.h"

extern s32 D_80136EF0;

typedef struct {
    u8 pad0[0x60];
    s16 unk60;
    u8 pad62[0x16];
    u32 pad78_8 : 24;
    u32 unk78_6 : 2;
    u32 unk78_2 : 4;
    u32 unk78_1 : 1;
    u32 unk78_0 : 1;
    u8 pad7C[0x1A];
    s16 unk96;
    u8 unk98;
    u8 unk99;
    u8 unk9A;
    u8 unk9B;
} LocalActor1EE0310;

void func_800DF660(s32, s32, s32, s32);
s32 func_80100AC4(s32);
void func_800DF720(s32);
s32 func_800B27A0(void *);
s32 func_80106C4C(Actor *arg0);

void _subaddiefade_entrypoint_9(Actor *, s32 *);
s32 func_800B3310(s32);
void func_800B3370(s32);
void func_800B36C0(s32, f32 *, s32 *, f32);
s32 func_800B3494(s32, f32 *, f32);
void func_800B37A4(s32, void *, s32 *);
void func_800B38A8(s32, s32 *);
void func_800C87B8(s32 *);
void func_800C8960(s32 *, f32 *);
f32 func_80103F38(Actor *, f32 *);
void func_80106DA4(s32 *arg0, u32 *arg1);
void func_80106D60(Actor *arg0, s32 arg1, s32 *arg2);

void func_80106A20(void) {
}

void func_80106A28(void) {
    if (D_80136EF0) {
        func_800B3370(D_80136EF0);
        D_80136EF0 = 0;
    }
}

void func_80106A60()
{
    if(D_80136EF0)
    {
       D_80136EF0 = func_800B38E8(D_80136EF0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE0310/func_80106A98.s")
#else
// NONMATCHING: temp register numbering only (original skips t7 after the first srl, so every later temp is one higher); the negu/lbu block in the sp24==0 arm is scheduled after the trailing lbu
void func_80106A98(Actor *arg0, void *arg1) {
    s32 sp24;

    if (((LocalActor1EE0310 *)arg0)->unk78_6) {
        if (((LocalActor1EE0310 *)arg0)->unk96 < 0) {
            func_800DF660(3, ((LocalActor1EE0310 *)arg0)->unk78_6, 0, ((LocalActor1EE0310 *)arg0)->unk9B);
            func_800DF720(func_80100AC4(((LocalActor1EE0310 *)arg0)->unk60));
            return;
        }
        if (arg0->unk74_25) {
            func_800DF660(2, ((LocalActor1EE0310 *)arg0)->unk78_6, 0, ((LocalActor1EE0310 *)arg0)->unk9B);
            func_800DF720(func_80100AC4(((LocalActor1EE0310 *)arg0)->unk60));
            return;
        }
        sp24 = func_80106C4C(arg0);
        if (!func_800B27A0(arg1)) {
            ((LocalActor1EE0310 *)arg0)->unk78_6 = 0;
            *(u8 *)((u8 *)arg0 + 0x77) &= ~0x40;
            return;
        }
        if (sp24) {
            func_800DF660(1, 0, sp24, ((LocalActor1EE0310 *)arg0)->unk9B);
        } else {
            func_800DF660(1, arg0->unk74_6 ? -((LocalActor1EE0310 *)arg0)->unk78_6 : ((LocalActor1EE0310 *)arg0)->unk78_6, 0, ((LocalActor1EE0310 *)arg0)->unk9B);
        }
        func_800DF720(func_80100AC4(((LocalActor1EE0310 *)arg0)->unk60));
    } else if (((LocalActor1EE0310 *)arg0)->unk78_1) {
        func_800DF5D8(((LocalActor1EE0310 *)arg0)->unk98, ((LocalActor1EE0310 *)arg0)->unk99, ((LocalActor1EE0310 *)arg0)->unk9A, ((LocalActor1EE0310 *)arg0)->unk9B);
    }
}
#endif

s32 func_80106C08(void) {
    if (D_80136EF0 == 0) {
        D_80136EF0 = func_800B3310(6);
    }
    return D_80136EF0;
}

s32 func_80106C4C(Actor *arg0) {
    f32 sp64[3];
    u8 pad60[4];
    s32 sp5C;
    s32 sp50[3];
    f32 *sp4C;
    s32 sp48;
    u8 pad44[4];
    f32 sp38[3];
    s32 sp2C[3];
    s32 temp_s1;

    if (!((LocalActor1EE0310 *)arg0)->unk78_1) {
        return 0;
    }
    _subaddiefade_entrypoint_9(arg0, sp50);
    temp_s1 = func_80106C08();
    func_80106D60(arg0, temp_s1, sp50);
    sp5C = func_800B3494(temp_s1, sp64, func_80103F38(arg0, sp64));
    func_800B37A4(temp_s1, &sp4C, &sp48);
    if (sp5C < (s32)((LocalActor1EE0310 *)arg0)->unk78_6) {
        if (arg0->unk74_6) {
            func_800C8960(sp2C, sp38);
            func_80106DA4(sp2C, sp50);
            func_800B36C0(temp_s1, sp38, sp2C, sp5C ? sp4C[6] : 500.0f);
        }
    }
    return temp_s1;
}

void func_80106D60(Actor *arg0, s32 arg1, s32 *arg2) {
    s32 sp1C[3];

    func_800C87B8(sp1C);
    func_80106DA4(sp1C, arg2);
    func_800B38A8(arg1, sp1C);
}

void func_80106DA4(s32 *arg0, u32 *arg1) {
    s32 i;

    for (i = 0; i < 3; i++) {
        arg0[i] = (s32)(arg0[i] * arg1[i]) >> 8;
    }
}
