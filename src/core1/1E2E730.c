#include "common.h"

typedef struct {
    union {
        s32 w;
        s16 h;
    } unk0;
    u8 pad4[0x270];
} Struct274;

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4;
    u8 unk5;
    u8 pad6[2];
    u8 unk8[0x1D8];
    u8 unk1E0[0x2C];
    s32 unk20C;
    u8 pad210[0x5C];
    s16 unk26C;
    s16 unk26E;
    u8 pad270[4];
} Struct274b;

extern u16 D_8007AE78;

void func_80016DF8(s32);
void func_80025668(void *);
s32 func_800D73CC(s32);
void func_800D5B24(void);
void *asset_load(s32 a0);
void func_800D70D0(s32);
void func_800D71F4(s32);

extern u16 D_8003F600[];
extern Struct274b D_80079FA0[];
extern Struct274 D_8007A1AC[];
extern Struct274 D_8007A1B0[];
extern Struct274 D_8007A20C[];

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80016C00.s")

void func_80016DA0(s32 arg0, s32 arg1) {
    s32 id = arg0 + 0x1DDD;

    if (!func_800D73CC(id)) {
        if (arg1) {
            func_800D5B24();
        }
        asset_load(id);
        func_800D70D0(1);
        func_800D71F4(1);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80016DF8.s")

void func_80016E7C(void) {
    s32 i;

    for (i = 0; i < D_8007AE78; i++) {
        func_80016DF8(i);
    }
}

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

void func_800173B0(u8 arg0, s16 arg1) {
    Struct274b *p = &D_80079FA0[arg0];

    p->unk3 = 1;
    p->unk2 = 1;
    p->unk5 = 1;
    p->unk0 = arg1;
    p->unk26E = p->unk26C;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80017404.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_800174C0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80017534.s")

void func_800175A0(u8 arg0) {
    func_80025668(D_80079FA0[arg0].unk8);
}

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
