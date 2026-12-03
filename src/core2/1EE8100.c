#include "common.h"

typedef struct SpawnSlot {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18[3];
    /* 0x24 */ f32 unk24;
} SpawnSlot;

typedef struct SpawnData {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 pad12[2];
    /* 0x14 */ SpawnSlot *unk14;
    /* 0x18 */ SpawnSlot *unk18;
} SpawnData;

extern SpawnData D_80137080;
extern s32 D_80137084[];
extern SpawnSlot D_8013709C[];

s32 func_800DF8D4(s32);
void func_800C87B8(s32 *);
s32 func_800DF8B4(s32 *);
s32 func_800DF8CC(s32 *);
s32 func_800DF8BC(s32 *);
f32 func_800DF8C4(f32 *);
void func_800B237C(s32, f32 *, f32 *);
void func_80019224(f32 *, f32 *);
void func_800193C4(f32 *, f32 *);
void func_800DF900(s32 *);
s32 func_800C8760(s32, s32);
s32 func_800C878C(s32, s32, s32);
void func_800C8800(s32, f32 *);
void func_800C883C(s32, f32 *);
void func_800C8900(s32, s32 *);
s32 func_800B2344(s32);
void mlMtxPop(void);
f32 sqrtf(f32);

void *func_8010E810(void);
void *func_8010E81C(f32);
void *func_8010E924(s32, f32 *, f32, f32);
void func_8010EACC(s32, s32, s32);
void func_8010EBE4(s32, s32, s32);

void *func_8010E810(void) {
    return &D_80137080;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE8100/func_8010E81C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE8100/func_8010E924.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE8100/func_8010EACC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE8100/func_8010EBE4.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE8100/func_8010EECC.s")
#else
// NONMATCHING: frame 0x28 vs 0x30 (one dead local slot), all else identical
void func_8010EECC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp28;
    s32 sp24;

    D_80137080.unk0 = arg0;
    D_80137080.unk10 = func_800DF8D4(arg0);
    D_80137080.unk14 = D_8013709C;
    func_8010EACC(arg0, arg1, arg3);
    func_800C87B8(&D_80137084);
    sp24 = func_800DF8B4((s32 *)arg0);
    sp28 = func_800DF8CC((s32 *)arg0);
    func_8010EBE4(sp24, sp28, func_800DF8BC((s32 *)arg0));
}
#endif
