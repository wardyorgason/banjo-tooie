#include "common.h"

typedef struct {
    f32 unk0[3][3];
    f32 unk24[3];
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36[4];
    s16 unk3E[3];
    f32 unk44;
    f32 unk48;
    s16 unk4C;
    s16 unk4E;
    u8 unk50[4];
    s32 unk54;
    u8 unk58;
} SplineT;

void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void func_80800D3C_susplinet(SplineT *arg0, f32 arg1);
u32 func_808011B8_susplinet(s32 arg0, s32 arg1);

void susplinet_entrypoint_0(SplineT *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 *p = (s16 *)((u8 *)arg0 + arg0->unk32);
    if (arg3) {
        p[arg1] |= arg2;
    } else if (p[arg1] & arg2) {
        p[arg1] -= arg2;
    }
}

s32 func_80800048_susplinet(SplineT *arg0, s32 arg1) {
    s16 *p = (s16 *)((u8 *)arg0 + arg0->unk32);
    return p[arg1] & 4;
}

s32 func_80800068_susplinet(SplineT *arg0, s32 arg1) {
    s16 *p = (s16 *)((u8 *)arg0 + arg0->unk32);
    return p[arg1] & 2;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/splinet/susplinet_entrypoint_1.s")

s32 func_808000FC_susplinet(SplineT *arg0, s32 arg1) {
    return (arg0->unk50[arg1 / 8] & (1 << (arg1 & 7))) ? 1 : 0;
}

s32 susplinet_entrypoint_2(SplineT *arg0) {
    s16 *p = (s16 *)((u8 *)arg0 + arg0->unk30);
    return (f32)p[arg0->unk4E - 1] <= arg0->unk44;
}

s32 susplinet_entrypoint_3(SplineT *arg0) {
    s16 *p = (s16 *)((u8 *)arg0 + arg0->unk30);
    return p[arg0->unk4E - 1];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/splinet/susplinet_entrypoint_4.s")

s32 susplinet_entrypoint_5(SplineT *arg0, f32 arg1) {
    if (arg0->unk48 <= arg1 && arg1 < arg0->unk44) {
        return 1;
    }
    return 0;
}

s32 susplinet_entrypoint_6(SplineT *arg0) {
    return arg0->unk50[3];
}

void susplinet_entrypoint_7(SplineT *arg0, s32 arg1, f32 *arg2) {
    ml_vec3f_copy(arg2, arg0->unk0[arg1]);
}

f32 susplinet_entrypoint_8(SplineT *arg0, s32 arg1) {
    return arg0->unk24[arg1];
}

f32 susplinet_entrypoint_9(SplineT *arg0) {
    return arg0->unk44;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/splinet/susplinet_entrypoint_10.s")

void susplinet_entrypoint_11(SplineT *arg0, f32 arg1) {
    arg0->unk48 = arg1;
}

s16 *susplinet_entrypoint_12(SplineT *arg0) {
    return (s16 *)((u8 *)arg0 + arg0->unk30);
}

s16 *susplinet_entrypoint_13(SplineT *arg0) {
    return (s16 *)((u8 *)arg0 + arg0->unk34);
}

f32 *susplinet_entrypoint_14(SplineT *arg0, s32 arg1) {
    return (f32 *)((u8 *)arg0 + arg0->unk36[arg1]);
}

f32 *susplinet_entrypoint_15(SplineT *arg0, s32 arg1) {
    return (f32 *)((u8 *)arg0 + arg0->unk3E[arg1]);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/splinet/func_80800384_susplinet.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/splinet/susplinet_entrypoint_16.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/splinet/func_80800620_susplinet.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/splinet/func_808007D0_susplinet.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/splinet/func_80800D3C_susplinet.s")

void susplinet_entrypoint_17(SplineT *arg0) {
    arg0->unk58 = 1;
    func_80800D3C_susplinet(arg0, arg0->unk44);
    arg0->unk58 = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/splinet/func_8080111C_susplinet.s")

u32 func_808011B8_susplinet(s32 arg0, s32 arg1) {
    return arg0 * 12 + arg1 * 4 + 6;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/splinet/susplinet_entrypoint_18.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/splinet/susplinet_entrypoint_19.s")
