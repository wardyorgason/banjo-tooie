#include "common.h"

typedef struct {
    union {
        s32 w;
        s16 h;
    } unk0;
    u8 pad4[0x270];
} Struct274;

typedef struct {
    u8 pad0[0x1E0];
    u8 unk1E0[0x94];
} Struct274b;

extern u16 D_8003F600[];
extern Struct274b D_80079FA0[];
extern Struct274 D_8007A1AC[];
extern Struct274 D_8007A1B0[];
extern Struct274 D_8007A20C[];

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80016C00.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80016DA0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80016DF8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80016E7C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80016ED0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80017070.s")

s32 func_800170D4(u8 arg0) {
    return D_8007A1B0[arg0].unk0.w;
}

s32 func_80017108(u8 arg0) {
    return D_8007A20C[arg0].unk0.h;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_8001713C.s")

s32 func_80017210(u8 arg0) {
    return D_8007A1AC[arg0].unk0.w;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80017244.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_800172D4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80017330.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_800173B0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80017404.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_800174C0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80017534.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_800175A0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_800175F0.s")

s32 func_80017764(s32 arg0) {
    return D_8003F600[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80017778.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_800177C4.s")

void *func_80017810(s32 arg0) {
    return D_80079FA0[arg0].unk1E0;
}

void func_80017840(void) {
}
