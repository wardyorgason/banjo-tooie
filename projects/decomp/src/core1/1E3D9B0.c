#include "common.h"

typedef struct {
	/* 0x00 */ s16 unk0;
	/* 0x04 */ void *unk4;
} Unk80020C08B;

extern void func_80026500(void *arg0, Unk80020C08B *arg1, s32 arg2, s32 arg3);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3D9B0/func_80025E80.s")
#else
// NONMATCHING: original (unoptimised-style core1) spills both args and reloads them, 40-byte frame; build keeps them in registers, 32 bytes
void func_80025E80(void *arg0, void *arg1)
{
	Unk80020C08B sp18;

	sp18.unk0 = 0xD;
	sp18.unk4 = arg1;
	func_80026500((u8 *)arg0 + 0x48, &sp18, 0, 0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3D9B0/func_80025ED0.s")
#else
// NONMATCHING: original (unoptimised-style core1) spills both args and reloads them, 40-byte frame; build keeps them in registers, 32 bytes
void func_80025ED0(void *arg0, s32 arg1)
{
	Unk80020C08B sp18;

	sp18.unk0 = 0xA;
	*(s16 *)((u8 *)&sp18 + 4) = arg1;
	func_80026500((u8 *)arg0 + 0x48, &sp18, 0, 0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3D9B0/func_80025F20.s")
#else
// NONMATCHING: original (unoptimised-style core1) spills its arg and reloads it, 40-byte frame, dead b/nop tail; build keeps it in a register, 32 bytes
void func_80025F20(void *arg0)
{
	Unk80020C08B sp18;

	sp18.unk0 = 0xF;
	func_80026500((u8 *)arg0 + 0x48, &sp18, 0, 0);
}
#endif
