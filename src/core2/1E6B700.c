#include "common.h"

s32 func_80091E10(void)
{
	return 0x4;
}

void func_80091E18(s32 arg0) 
{
}
typedef struct {
    u8 unk0[3];
    u8 unk3;
} Struct_80091E20;

typedef struct {
    u8 pad0[0x48];
    Struct_80091E20 *unk48;
    u8 *unk4C;
} PlayerState_80091E20;

void func_80091E48(PlayerState_80091E20 *arg0, s32 arg1);
s32 func_80091FE4(void);
int func_800DB9B0(void);

void func_80091E20(PlayerState_80091E20 *arg0) {
    arg0->unk48->unk3 = 0;
    func_80091E48(arg0, 0x7F);
}

void func_80091E48(PlayerState_80091E20 *arg0, s32 arg1) {
    arg0->unk48->unk0[arg0->unk48->unk3] = arg1;
    arg0->unk48->unk3++;
}

void func_80091E6C(PlayerState_80091E20 *arg0) {
    arg0->unk48->unk3--;
}

s32 func_80091E80(PlayerState_80091E20 *arg0, s32 arg1) {
    return (arg0->unk48->unk0[arg0->unk48->unk3 - 1] & arg1) == arg1;
}

s32 func_80091EA0(void)
{
	return 0x1;
}

void func_80091EA8(s32 arg0)
{
    func_80091F74(arg0,0);
}

void func_80091EC8(PlayerState_80091E20 *arg0) {
    *arg0->unk4C = 0;
    func_80091F74(arg0, 1);
}

void func_80091EF0(PlayerState_80091E20 *arg0) {
    if (func_80091FE4()) {
        func_80091F74(arg0, 3);
    } else {
        func_80091F74(arg0, 2);
    }
}

void func_80091F30(PlayerState_80091E20 *arg0) {
    if (*arg0->unk4C == 2) {
        if (func_80091FE4()) {
            func_80091F74(arg0, 3);
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E6B700/func_80091F74.s")

s32 func_80091FE4(void) {
    return func_800DB9B0() == 0;
}
