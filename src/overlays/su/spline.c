#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/func_80800074_suspline.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/func_808000B4_suspline.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_3.s")

f32 suspline_entrypoint_4(void *arg0, s32 arg1) {
    return *(f32 *)((u8 *)arg0 + (arg1 << 2) + 0x30);
}

extern void ml_vec3f_copy(f32 *, f32 *);

void suspline_entrypoint_5(f32 *arg0, f32 *arg1) {
    ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x3C), arg1);
}

f32 suspline_entrypoint_6(void *arg0) {
    return *(f32 *)((u8 *)arg0 + 0x58);
}

u8 suspline_entrypoint_7(void *arg0) {
    return *(u8 *)((u8 *)arg0 + 0x8B);
}

void suspline_entrypoint_8(void *arg0, f32 arg1) {
    *(f32 *)((u8 *)arg0 + 0x58) = arg1;
}

void suspline_entrypoint_9(void *arg0, f32 arg1) {
    *(f32 *)((u8 *)arg0 + 0x5C) = arg1;
}

s32 suspline_entrypoint_10(void *arg0, s32 arg1) {
    return (s32)((u8 *)arg0 + *(s16 *)((u8 *)arg0 + (arg1 << 1) + 0x68));
}

s32 suspline_entrypoint_11(void *arg0, s32 arg1) {
    return (s32)((u8 *)arg0 + *(s16 *)((u8 *)arg0 + (arg1 << 1) + 0x70));
}

void suspline_entrypoint_12(void *arg0, s8 arg1) {
    *(u8 *)((u8 *)arg0 + 0x8A) = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/func_80800224_suspline.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_13.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_14.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_15.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_16.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_17.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/func_80800C8C_suspline.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_18.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_19.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_20.s")
