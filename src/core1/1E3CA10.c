#include "common.h"

typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ s32 unk8[32];
} Struct1E3CA10_0;

typedef struct {
    /* 0x000 */ Struct1E3CA10_0 *unk0;
    /* 0x004 */ u32 unk4;
    /* 0x008 */ f32 unk8;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ u8 *unk18[32];
    /* 0x098 */ u8 *unk98[32];
    /* 0x118 */ u8 unk118[32];
    /* 0x138 */ u8 unk138[32];
    /* 0x158 */ s32 unk158[32];
} Struct1E3CA10;

typedef struct {
    /* 0x000 */ u32 unk0;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ s32 unk8;
    /* 0x00C */ u8 *unkC[32];
    /* 0x08C */ u8 *unk8C[32];
    /* 0x10C */ u8 unk10C[32];
    /* 0x12C */ u8 unk12C[32];
    /* 0x14C */ s32 unk14C[32];
} Struct1E3CA10_2;

void func_80024EE0(Struct1E3CA10 *arg0, u8 *arg1);
void func_80025084(Struct1E3CA10 *arg0, void *arg1, s32 arg2);
s32 func_80025224(Struct1E3CA10 *arg0, s32 arg1, void *arg2, s32 arg3);
s32 func_80025668(void *arg0);
void func_80025680(Struct1E3CA10 *arg0, Struct1E3CA10_2 *arg1);
void func_80025750(Struct1E3CA10 *arg0, Struct1E3CA10_2 *arg1);
void func_80025820(Struct1E3CA10 *arg0, Struct1E3CA10_2 *arg1, u32 arg2);
void func_8002597C(Struct1E3CA10 *arg0, void *arg1, void *arg2, s32 arg3);
u8 func_80025BF0(Struct1E3CA10 *arg0, s32 arg1);
s32 func_80025DE4(Struct1E3CA10 *arg0, s32 arg1);

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3CA10/func_80024EE0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3CA10/func_80025084.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3CA10/func_80025224.s")

s32 func_80025668(void *arg0) {
    return *(s32 *)((u8 *)arg0 + 0xC);
}

void func_80025670(void) {
}

void func_80025678(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3CA10/func_80025680.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3CA10/func_80025750.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3CA10/func_80025820.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3CA10/func_8002597C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3CA10/func_80025BF0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3CA10/func_80025DE4.s")
