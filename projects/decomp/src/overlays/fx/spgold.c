#include "common.h"

extern u8 D_80127115[];
extern s32 D_80800090_fxspgold[];

s32 func_800B56D0(u8);
s32 func_800B5758(s32);
void func_800B58D4(u8);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);

void fxspgold_entrypoint_0(void) {
    func_800B58D4(D_80127115[0xB]);
}

void fxspgold_entrypoint_1(void) {
    D_80127115[0xB] = func_800B5758(0x14);
}

void fxspgold_entrypoint_2(f32 arg0[3]) {
    func_800BABB8(func_800B56D0(D_80127115[0xB]), arg0, NULL, 1.0f, D_80800090_fxspgold);
}
