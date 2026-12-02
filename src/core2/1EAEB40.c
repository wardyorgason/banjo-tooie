#include "common.h"

void func_800D52B0(void);

void func_800D5250()
{
    func_800D52B0();
}

extern u8 D_8012B431;
extern s16 D_8012B432;
typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
} Struct_8012B430;
extern Struct_8012B430 D_8012B430;

void func_800D5270(void) {
    D_8012B431 = 0;
}

void func_800D527C(s32 arg0) {
    D_8012B430.unk0 = arg0 + 1;
    D_8012B430.unk1 = 1;
}

u8 func_800D5298(void) {
    return D_8012B431;
}

u8 func_800D52A4(void) {
    return D_8012B430.unk0;
}

void func_800D52B0(void) {
    D_8012B430.unk1 = 0;
    D_8012B430.unk2 = -1;
    D_8012B430.unk0 = 0;
}

void func_800D52CC(s32 arg0) {
    func_800D52B0();
    D_8012B432 = arg0;
}

s32 func_800D52F4(void) {
    return D_8012B432;
}

void func_800D5300(s32 arg0, s32 arg1) {
}
void func_800D530C(s32 arg0, s32 arg1) {
}
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAEB40/func_800D5318.s")

s32 func_800D5424(s32 arg0) {
    return arg0 - 0x16;
}

s32 func_800D542C(s32 arg0) {
    return arg0 + 0x9A;
}
