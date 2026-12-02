#include "core2/1E88E90.h"

s32 func_800AF5A0(ImageStruct *arg0) {
    return arg0->unk0;
}

s32 func_800AF5A8(ImageStruct *arg0) {
    return arg0->unk2;
}

void func_800AF5B0(ImageStruct *arg0, s32 *arg1, s32 *arg2) {
    *arg1 = arg0->unk4;
    *arg2 = arg0->unk6;
}

void func_800AF5C4(ImageStruct *arg0, s32 *arg1, s32 *arg2) {
    *arg1 = arg0->unk8;
    *arg2 = arg0->unkA;
}

void *func_800AF5D8(ImageStruct *arg0) {
    return (u8 *)arg0 + arg0->unk12;
}

void *func_800AF5E4(ImageStruct *arg0) {
    return (u8 *)arg0 + arg0->unk14;
}

void *func_800AF5F0(ImageStruct *arg0) {
    return (u8 *)arg0 + arg0->unk18;
}

s16* func_800AF5FC(ImageStruct* arg0, s32 arg1) {
    return arg0->unk1C[arg1];
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E88E90/func_800AF614.s")

s32 func_800B0CFC(ImageStruct *arg0) {
    s32 n;
    if (arg0 == NULL) {
        return 1;
    }
    n = (arg0->unkE < arg0->unkC) ? arg0->unkC : arg0->unkE;
    return (n <= 0) ? 1 : n;
}
