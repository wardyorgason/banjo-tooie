#include "common.h"

extern void *actor_getAdditionalMem(void *, void *);
extern void func_80100074(void *, void *, s32);

void suflamefx_entrypoint_0(void *arg0, void *arg1, s32 arg2, s16 arg3) {
    void *temp_v0;

    func_80100074(arg0, arg1, (arg2 * 0x30) + 0x20);
    temp_v0 = actor_getAdditionalMem(arg0, arg1);
    *(s16 *)((u8 *)temp_v0 + 0x18) = arg3;
    *((u8 *)temp_v0 + 0x1B) = (s8)arg2;
}

extern void func_80100074(void *, void *, s32);

void suflamefx_entrypoint_1(void *arg0, void *arg1) {
    func_80100074(arg0, arg1, 0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/flamefx/suflamefx_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/flamefx/suflamefx_entrypoint_3.s")

void suflamefx_entrypoint_4(void *arg0) {
    *((u8 *)arg0 + 0x1C) = 1;
}

void suflamefx_entrypoint_5(void *arg0, f32 arg1, f32 arg2) {
    *(s16 *)((u8 *)arg0 + 0xC) = (s16)(s32)arg1;
    *(s16 *)((u8 *)arg0 + 0xE) = (s16)(s32)arg2;
}

void suflamefx_entrypoint_6(void *arg0, f32 arg1) {
    *(f32 *)((u8 *)arg0 + 0x14) = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/flamefx/suflamefx_entrypoint_7.s")

extern void func_800E3980(f32 *);
extern void func_800EFCD8(f32 *, f32, f32);
extern f32 func_800F1DF4(f32 *, f32 *);
extern void ml_vec3f_copy(f32 *, f32 *);
extern f32 rand_fBounded(f32, f32);
extern s32 rand_iBounded(s32, s32);

void func_80800428_suflamefx(void *arg0, void *arg1, f32 *arg2) {
    f32 sp2C[3];
    f32 sp28;

    *(f32 *)((u8 *)arg1 + 0x10) = rand_fBounded(0.0f, 20.0f);
    *(f32 *)((u8 *)arg1 + 0x24) = rand_fBounded((f32)*(s16 *)((u8 *)arg0 + 0xC), (f32)*(s16 *)((u8 *)arg0 + 0xE));
    *(f32 *)((u8 *)arg1 + 0x28) = rand_fBounded(*(f32 *)((u8 *)arg0 + 8), *(f32 *)((u8 *)arg0 + 4));
    if (*((u8 *)arg0 + 0x1A) == 0xFF) {
        *((u8 *)arg1 + 0x2C) = rand_iBounded(0, *((u8 *)arg0 + 0x1D));
    } else {
        *((u8 *)arg1 + 0x2C) = *((u8 *)arg0 + 0x1A);
    }
    ml_vec3f_copy((f32 *)arg1, arg2);
    func_800E3980(sp2C);
    sp28 = func_800F1DF4((f32 *)arg1, sp2C);
    func_800EFCD8((f32 *)((u8 *)arg1 + 0xC), rand_fBounded(-90.0f, 90.0f) + sp28, *(f32 *)arg0);
}
