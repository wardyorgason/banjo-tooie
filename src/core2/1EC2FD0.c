#include "core2/1EC2FD0.h"

typedef struct {
    u8 pad0[0xC];
} Unk800E9E88;

extern void *D_80132DB0;
extern void *D_80132DB4;

void *func_800BE5C4(s16 *);
void func_800B3CDC(void **, s16 *);
void *func_800B42A0(void *, s16 *);
void func_800B4290(s16 *);
s32 _gccubesearch_entrypoint_17(s16 *, s32 *);
void func_800E9B74(s32, s32);
Unk800E9E88 *func_800E9E88(s16 *);

void func_800E96E0()
{
    func_800EA3A0();
    func_800EBB6C();
}

void func_800E9708()
{
    func_800EA370();
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2FD0/func_800E9728.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2FD0/func_800E9774.s")

void func_800E97C0(void)
{
	if (func_800EA09C() != 1)
	{
		func_800EA45C();
		func_800A5CFC();
		func_800EA51C();
	}
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2FD0/func_800E9804.s")

void func_800E9898(s16 *arg0) {
    func_800B3CDC(&D_80132DB0, arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2FD0/func_800E98C0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2FD0/func_800E99E0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2FD0/func_800E9A24.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2FD0/func_800E9AC0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2FD0/func_800E9B74.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2FD0/func_800E9BF4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2FD0/func_800E9C44.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2FD0/func_800E9CF4.s")

Prop *func_800E9D68(s16 *arg0) {
    return func_800B42A0(D_80132DB0, arg0);
}

u32 func_800E9D90(s16 *arg0) {
    return (u32)(arg0[1] + func_800E9D68(arg0));
}

s32 func_800E9DC4(s16 *arg0) {
    return arg0[1];
}

s32 func_800E9DCC(s16 *arg0) {
    return arg0[3];
}

u8 func_800E9DD4(s16 *arg0) {
    return *(u8 *)func_800BE5C4(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2FD0/func_800E9DF8.s")

void func_800E9E4C(s16 *arg0, s32 arg1) {
    func_800B4290(arg0 + 2);
    func_800B4290(arg0);
    *(u8 *)func_800BE5C4(arg0) = 0;
}

Unk800E9E88 *func_800E9E88(s16 *arg0) {
    return func_800B42A0(D_80132DB4, arg0 + 2);
}

Unk800E9E88 *func_800E9EB4(s16 *arg0) {
    return arg0[3] + func_800E9E88(arg0);
}

void func_800E9EE8(s16 *arg0) {
    s32 v;
    s32 sp18;

    v = _gccubesearch_entrypoint_17(arg0, &sp18);
    if (v) {
        func_800E9B74(sp18, v);
    }
}
