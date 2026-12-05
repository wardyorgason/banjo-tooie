#include "common.h"

typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ u32 unkC;
    /* 0x10 */ u32 unk10;
    /* 0x14 */ u8 unk14[0x20];
    /* 0x34 */ u32 unk34;
    /* 0x38 */ u32 unk38;
    /* 0x3C */ u8 pad3C[0x7C];
    /* 0xB8 */ u32 unkB8;
} Unk1E440F0Hdr;

typedef struct {
    /* 0x00 */ Unk1E440F0Hdr *unk0;
    /* 0x04 */ u8 pad4[0x8];
    /* 0x0C */ u32 unkC;
    /* 0x10 */ u32 unk10;
    /* 0x14 */ u32 unk14;
    /* 0x18 */ u32 unk18;
    /* 0x1C */ u32 unk1C;
    /* 0x20 */ Unk1E440F0Hdr *unk20;
    /* 0x24 */ u32 unk24;
    /* 0x28 */ u32 (*unk28)(u32, s32, s32);
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u32 unk30;
    /* 0x34 */ u32 unk34;
    /* 0x38 */ u32 unk38;
    /* 0x3C */ u32 unk3C;
} Unk1E440F0;

u8 *func_8002CE70(u8 *arg0, Unk1E440F0 *arg1, s32 arg2, s32 arg3, u32 arg4, u32 arg5, u32 arg6);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E440F0/func_8002C5C0.s")
#else
// NONMATCHING: -O0 original leaves a dead `b; nop` tail after the zero return and puts `li v0,1` after `jr ra`
s32 func_8002C5C0(u32 *arg0) {
    if (arg0[0] == arg0[1]) {
        return 0;
    }
    return 1;
}
#endif

void func_8002C5F0(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E440F0/func_8002C5F8.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E440F0/func_8002CC9C.s")
#else
// NONMATCHING: -O0 original: args and the object pointer are homed to the stack and reloaded (mine keeps them in
// s0/a3), 0x28 frame vs 0x20, empty delay slots, dead `b; nop` tails. Same calls (func_8002C5C0 then bcopy) in the
// same order and on the same side of the stores, same offsets/widths.
s32 func_8002CC9C(Unk1E440F0 *arg0, s32 arg1, Unk1E440F0Hdr *arg2) {
    if (arg1 == 5) {
        arg0->unk20 = arg2;
        arg0->unk3C = arg2->unk0;
        arg0->unk30 = 0;
        arg2->unk4 = (arg2->unk4 / 9) * 9;
        arg0->unk24 = (arg2->unk34 * 2) * arg2->unkB8 * 8;
        if (func_8002C5C0(&arg2->unk8)) {
            arg0->unk14 = arg2->unk8;
            arg0->unk18 = arg2->unkC;
            arg0->unk1C = arg2->unk10;
            bcopy(&arg2->unk14, (void *)arg0->unk10, 0x20);
        } else {
            arg0->unk1C = 0;
            arg0->unk18 = 0;
            arg0->unk14 = 0;
        }
    } else if (arg1 == 4) {
        arg0->unk34 = 0;
        arg0->unk38 = 1;
        arg0->unk30 = 0;
        if (arg0->unk20 != 0) {
            arg0->unk3C = arg0->unk20->unk0;
            if (func_8002C5C0(&arg0->unk20->unk8)) {
                arg0->unk1C = arg0->unk20->unk10;
            }
        }
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E440F0/func_8002CE70.s")
#else
// NONMATCHING: -O0 original: every argument and local is homed to the stack and reloaded at each use (mine keeps
// arg0/arg1 in s0/s1), 0x30 frame vs 0x20, empty delay slots, dead `b; nop` tails. Same single jalr, same stores,
// same offsets/widths/masks.
u8 *func_8002CE70(u8 *arg0, Unk1E440F0 *arg1, s32 arg2, s32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    u32 sp28;
    u32 sp2C;
    u32 *cmd;

    if (arg3 > 0) {
        sp28 = arg1->unk28(arg1->unk3C, arg3, arg1->unk2C);
        sp2C = sp28 & 7;
        arg3 += sp2C;
        cmd = (u32 *)arg0;
        arg0 += 8;
        cmd[0] = 0x04000000 | ((((arg3 - (arg3 & 7)) + 8) & 0xFFF) << 12) | (arg5 & 0xFFF);
        cmd[1] = sp28 - sp2C;
    } else {
        sp2C = 0;
    }
    if (arg6 & 2) {
        cmd = (u32 *)arg0;
        arg0 += 8;
        cmd[0] = 0x0F000000;
        cmd[1] = arg1->unk10 & 0x1FFFFFFF;
    }
    cmd = (u32 *)arg0;
    arg0 += 8;
    cmd[0] = ((arg1->unkC & 0x1FFFFFFF) & 0xFFFFFF) | 0x01000000;
    cmd[1] = ((arg6 & 0xF) << 28) | (((arg2 * 2) & 0xFFF) << 16) | ((sp2C & 0xF) << 12) | (arg4 & 0xFFF);
    arg1->unk38 = 0;
    return arg0;
}
#endif
