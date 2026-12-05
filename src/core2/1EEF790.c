#include "core2/1EEF790.h"
#include "core1/1E2B200.h"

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
    u8 pad30[4];      /* 0x30 */
    f32 unk34;        /* 0x34 */
    u8 pad38[4];      /* 0x38 */
    f32 unk3C;        /* 0x3C */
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
void func_80116218(PlayerState *, f32 *);
void func_801107B0(PlayerState *, f32 *);
s32 func_800F1E6C(f32 *, f32 *, f32 *);

s32 func_80115EA0() 
{
    return 0x5C;
}

f32 func_800FF060(f32, f32 *, f32, f32, f32, f32);
f32 mlAbsF(f32);
f32 time_getDelta(void);

void func_80115EA8(f32 arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4, f32 arg5)
{
    f32 diff;
    f32 adiff;
    f32 v;

    diff = arg0 - arg1[0];
    adiff = mlAbsF(diff);
    if (0.001f < adiff) {
        v = func_800FF060(diff, arg2, arg4, arg5, arg3, time_getDelta());
        if (adiff < mlAbsF(v)) {
            arg2[0] = 0.0f;
            arg1[0] = arg0;
        }
        else {
            arg1[0] = arg1[0] + v;
        }
    }
    else {
        arg2[0] = 0.0f;
        arg1[0] = arg0;
    }
}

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

void func_80116024(PlayerState *self, f32 *arg1)
{
    func_80116218(self, arg1);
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

void func_800F2388(f32 *, f32 *, f32 *);
f32 func_800F22EC(f32 *);
f32 func_800FF060(f32, f32 *, f32, f32, f32, f32);
f32 time_getDelta(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEF790/func_80116120.s")
#else
// NONMATCHING: the 0.01f literal is emitted under a .rodata label instead of D_80126624 (right offset, section base vs symbol), and one lw t6,72(sp) is scheduled two instructions earlier; same calls in the order 800F2388, 800F22EC, time_getDelta, 800FF060, same branches and constants.
void func_80116120(f32 *arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4, f32 arg5)
{
    f32 dir[2];
    f32 len;
    f32 ratio;

    func_800F2388(dir, arg0, arg1);
    len = func_800F22EC(dir);
    if (0.01f < len) {
        ratio = func_800FF060(len, arg2, arg4, arg5, arg3, time_getDelta());
        if (len < ratio) {
            arg2[0] = 0.0f;
            ratio = 1.0f;
        }
        else {
            ratio = ratio / len;
        }
        arg1[0] += dir[0] * ratio;
        arg1[1] += dir[1] * ratio;
    }
    else {
        arg2[0] = 0.0f;
    }
}
#endif

void func_80115EA8(f32, f32 *, f32 *, f32, f32, f32);
void func_80116120(f32 *, f32 *, f32 *, f32, f32, f32);
f32 func_800F5F50(s32);
s32 func_80110840(PlayerState *);
f32 ml_normalizeAngle_f(f32);

void func_80116218(PlayerState *self, f32 *arg1)
{
    f32 sp44;
    f32 blend;
    f32 sp3C;
    f32 sp30[3];

    if (CAM(self)->unk2C != 0) {
        sp44 = CAM(self)->unk28;
    } else {
        sp44 = func_800F5F50(func_80110840(self));
    }
    sp44 = ml_normalizeAngle_f((arg1[1] - sp44) + 180.0f);
    if (CAM(self)->unk2E != 0) {
        if (CAM(self)->unk48 != 0) {
            blend = CAM(self)->unk44;
        } else {
            blend = CAM(self)->unk40;
        }
    } else {
        blend = 0.0f;
    }
    func_80115EA8(blend, &CAM(self)->unk34, &CAM(self)->unk3C, 20.0f, 40.0f, -10.0f);
    sp3C = ml_cosf(sp44);
    sp30[0] = -ml_sinf() * CAM(self)->unk34;
    sp30[1] = CAM(self)->unk34 * sp3C;
    func_80116120(sp30, &CAM(self)->unk50, &CAM(self)->unk4C, 20.0f, 40.0f, -10.0f);
    arg1[0] += CAM(self)->unk58 * (CAM(self)->unk54 * 0.5f);
    arg1[1] += CAM(self)->unk58 * CAM(self)->unk50;
    CAM(self)->unk48 = 0;
}

void func_801163A0(PlayerState *self, f32 arg1)
{
    CAM(self)->unk58 = arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEF790/func_801163B0.s")
#else
// NONMATCHING: scale literal lands in .rodata instead of the D_80126630 late_rodata label, so IDO spills f20-f30 to the stack (sdc1) where the original stashes them in $t regs, and schedules the loop differently; same loads, stores, offsets, strides and bgtz guard.
void func_801163B0(s8 *arg0, f32 *arg1, f32 *arg2, s32 arg3)
{
    f32 m0;
    f32 m1;
    f32 m2;
    f32 m3;
    f32 m4;
    f32 m5;
    f32 m6;
    f32 m7;
    f32 m8;
    f32 scale;
    f32 a;
    f32 b;
    f32 c;

    m0 = arg1[0];
    m1 = arg1[1];
    m2 = arg1[2];
    m3 = arg1[4];
    m4 = arg1[5];
    m5 = arg1[6];
    m6 = arg1[8];
    m7 = arg1[9];
    m8 = arg1[10];
    scale = 0.0078740157f;
    do {
        a = (f32)arg0[0] * scale;
        b = (f32)arg0[1] * scale;
        c = (f32)arg0[2] * scale;
        arg2[0] = a * m0 + b * m3 + c * m6;
        arg2[1] = a * m1 + b * m4 + c * m7;
        arg2[2] = a * m2 + b * m5 + c * m8;
        arg0 += 4;
        arg2 += 3;
        arg3--;
    } while (arg3 > 0);
}
#endif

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEF790/func_801164E0.s")
#else
// NONMATCHING: literal 0.0078740157f comes from .rodata instead of the D_80126634 label (it lives in this function's own late_rodata), so the scale needs a callee-saved $f20 and a 16-byte frame the original lacks; FP add association and scheduling differ. Same loads/stores at 0/4/8(a2) and 0(a3), strides 4/12/4, and the do-while guard arg4 > 0.
void func_801164E0(f32 *arg0, u8 *arg1, f32 *arg2, f32 *arg3, s32 arg4) {
    f32 x;
    f32 y;
    f32 z;
    f32 a;
    f32 b;
    f32 c;
    f32 scale;

    x = arg0[0];
    y = arg0[1];
    z = arg0[2];
    scale = 0.0078740157f;
    do {
        a = (f32)(s8)arg1[0] * scale;
        b = (f32)(s8)arg1[1] * scale;
        c = (f32)(s8)arg1[2] * scale;
        arg2[0] = a;
        arg2[1] = b;
        arg2[2] = c;
        arg3[0] = a * x + b * y + c * z;
        arg4--;
        arg1 += 4;
        arg2 += 3;
        arg3 += 1;
    } while (arg4 > 0);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEF790/func_80116568.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EEF790/func_80116684.s")
#else
// NONMATCHING: same conversion (x*65536 then cvt/trunc, hi half stored at +0x20 row) but IDO unrolls my loop twice, keeps the scale in $f0/'li a3,1' and allocates v1/t7 vs the original's f20-f30 pipeline with $t3=1 and $t0=0xFFFF; scheduling only.
void func_80116684(MtxF *arg0, MtxF *arg1, s32 arg2)
{
    f32 *src;
    u16 *dst;
    f32 scale;
    u32 v;

    scale = 65536.0f;
    do {
        src = (f32 *)arg0;
        dst = (u16 *)arg1;
        v = (u32)(s32)(src[0] * scale);
        dst[0x10] = v;
        dst[0] = v >> 16;
        v = (u32)(s32)(src[1] * scale);
        dst[0x11] = v;
        dst[1] = v >> 16;
        v = (u32)(s32)(src[2] * scale);
        dst[0x12] = v;
        dst[2] = v >> 16;
        dst[0x13] = 0;
        dst[3] = 0;
        v = (u32)(s32)(src[4] * scale);
        dst[0x14] = v;
        dst[4] = v >> 16;
        v = (u32)(s32)(src[5] * scale);
        dst[0x15] = v;
        dst[5] = v >> 16;
        v = (u32)(s32)(src[6] * scale);
        dst[0x16] = v;
        dst[6] = v >> 16;
        dst[0x17] = 0;
        dst[7] = 0;
        v = (u32)(s32)(src[8] * scale);
        dst[0x18] = v;
        dst[8] = v >> 16;
        v = (u32)(s32)(src[9] * scale);
        dst[0x19] = v;
        dst[9] = v >> 16;
        v = (u32)(s32)(src[10] * scale);
        dst[0x1A] = v;
        dst[10] = v >> 16;
        dst[0x1B] = 0;
        dst[11] = 0;
        v = (u32)(s32)(src[12] * scale);
        dst[0x1C] = v;
        dst[12] = v >> 16;
        v = (u32)(s32)(src[13] * scale);
        dst[0x1D] = v;
        dst[13] = v >> 16;
        v = (u32)(s32)(src[14] * scale);
        dst[0x1E] = v;
        dst[14] = v >> 16;
        dst[0x1F] = 0;
        dst[15] = 1;
        arg0++;
        arg1++;
        arg2--;
    } while (arg2 != 0);
}
#endif
