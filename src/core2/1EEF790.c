#include "core2/1EEF790.h"

typedef struct {
    f32 unk0[3];      /* 0x00 */
    f32 unkC;         /* 0x0C */
    u8 unk10;         /* 0x10 */
    u8 pad11[3];      /* 0x11 */
    f32 unk14[3];     /* 0x14 */
    f32 unk20;        /* 0x20 */
    u8 unk24;         /* 0x24 */
    u8 pad25[3];      /* 0x25 */
    f32 unk28;        /* 0x28 */
    u8 unk2C;         /* 0x2C */
    u8 pad2D;         /* 0x2D */
    s16 unk2E;        /* 0x2E */
    u8 pad30[0x10];   /* 0x30 */
    f32 unk40;        /* 0x40 */
    f32 unk44;        /* 0x44 */
    u8 unk48;         /* 0x48 */
    u8 pad49[3];      /* 0x49 */
    f32 unk4C;        /* 0x4C */
    f32 unk50;        /* 0x50 */
    f32 unk54;        /* 0x54 */
    f32 unk58;        /* 0x58 */
} LocalCam;           /* 0x5C */

#define CAM(self) ((LocalCam *)((PlayerState *)(self))->anim)

void func_80115F98(f32 *);
void func_80116218(PlayerState *);
void func_801107B0(PlayerState *, f32 *);
s32 func_800F1E6C(f32 *, f32 *, f32 *);

s32 func_80115EA0() 
{
    return 0x5C;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEF790/func_80115EA8.s")

void func_80115F98(f32 *arg0)
{
    arg0[2] = 0.0f;
    arg0[1] = 0.0f;
    arg0[0] = 0.0f;
}

void func_80115FB0(PlayerState *self)
{
    func_80115F98(CAM(self)->unk0);
    func_80115F98(CAM(self)->unk14);
    CAM(self)->unk4C = 0.0f;
    CAM(self)->unk50 = CAM(self)->unk54 = CAM(self)->unk4C;
    CAM(self)->unk2E = 0;
    CAM(self)->unk58 = 1.0f;
}

void func_80116024(PlayerState *self)
{
    func_80116218(self);
    CAM(self)->unk2C = 0;
}

void func_80116050(PlayerState *self, f32 arg1)
{
    CAM(self)->unk0[1] = arg1;
    CAM(self)->unk14[1] = arg1 * 0.5f;
    CAM(self)->unk40 = arg1;
}

void func_8011607C(PlayerState *self, s32 arg1)
{
    CAM(self)->unk2E = arg1;
}

void func_80116088(PlayerState *self, f32 *arg1)
{
    f32 sp1C[3];

    func_801107B0(self, sp1C);
    if (func_800F1E6C(sp1C, arg1, &CAM(self)->unk28) != 0) {
        CAM(self)->unk2C = 1;
    }
}

void func_801160DC(PlayerState *self, f32 arg1)
{
    CAM(self)->unk20 = arg1;
    CAM(self)->unkC = CAM(self)->unk20;
    CAM(self)->unk24 = 1;
    CAM(self)->unk10 = CAM(self)->unk24;
    CAM(self)->unk44 = arg1;
    CAM(self)->unk48 = 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEF790/func_80116120.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEF790/func_80116218.s")

void func_801163A0(PlayerState *self, f32 arg1)
{
    CAM(self)->unk58 = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEF790/func_801163B0.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEF790/func_8011649C.s")
#else
// NONMATCHING: FP register choice and scheduling only (original reuses f6/f8/f10 in place, looks hand-scheduled)
void func_8011649C(f32 *arg0, f32 *arg1, s32 arg2)
{
    f32 x;
    f32 y;
    f32 z;

    x = arg0[0];
    y = arg0[1];
    z = arg0[2];
    do {
        arg1[0] = arg1[0] * x + arg1[1] * y + arg1[2] * z;
        arg1 += 3;
        arg2--;
    } while (arg2 > 0);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEF790/func_801164E0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEF790/func_80116568.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEF790/func_80116684.s")
