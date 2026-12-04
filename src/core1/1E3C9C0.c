#include "common.h"

typedef struct {
	/* 0x00 */ s16 unk0;
	/* 0x04 */ void *unk4;
	/* 0x08 */ void *unk8;
	/* 0x0C */ s32 unkC;
} Unk80020C08B;

extern void func_80026500(void *arg0, Unk80020C08B *arg1, s32 arg2, s32 arg3);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3C9C0/func_80024E90.s")
#else
// NONMATCHING: original (unoptimised-style core1) spills its arg and reloads it, schedules move a3,zero after the jal, dead b/nop tail
void func_80024E90(void *arg0)
{
	Unk80020C08B sp18;

	sp18.unk0 = 0x11;
	func_80026500((u8 *)arg0 + 0x48, &sp18, 0, 0);
}
#endif
