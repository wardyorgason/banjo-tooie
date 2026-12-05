#include "common.h"

typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ s32 unk4;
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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E440F0/func_8002C5F8.s")
#else
// NONMATCHING: -O0 original: every argument and local homed to the stack and reloaded at each use (mine keeps them in
// s0-s5), 0x80 frame vs 0x90, empty delay slots, dead `b; nop` tails, `beqzl` vs `beqz`+`nop`. Same 3 jal func_8002CE70
// in the same order, every store present on the same side of each call, same offsets/widths/masks/constants.
u8 *func_8002C5F8(Unk1E440F0 *arg0, s16 *arg1, s32 arg2, u8 *arg3) {
    s16 sp7A;
    u32 sp4C;
    u32 sp48;
    s32 sp5C;
    s32 sp54;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    s32 sp50;
    s32 sp58;
    s32 sp68;
    s32 sp60;
    s32 sp64;
    u32 *cmd;
    u8 *ret;

    ret = arg3;
    sp4C = 0;
    sp48 = 0;
    if (arg2 == 0) {
        return ret;
    }
    sp7A = 0;
    cmd = (u32 *)ret;
    ret += 8;
    cmd[0] = 0x0B000000 | (arg0->unk24 & 0xFFFFFF);
    cmd[1] = ((u32)arg0->unk20 + 0x38) & 0x1FFFFFFF;
    if (arg0->unk18 < arg0->unk30 + arg2) {
        if (arg0->unk1C != 0) {
            sp48 = 1;
        }
    }
    if (sp48 != 0) {
        sp5C = arg0->unk18 - arg0->unk30;
    } else {
        sp5C = arg2;
    }
    if (arg0->unk34 != 0) {
        sp54 = 0x10 - arg0->unk34;
    } else {
        sp54 = 0;
    }
    sp74 = sp5C - sp54;
    if (sp74 < 0) {
        sp74 = 0;
    }
    sp70 = (sp74 + 0xF) >> 4;
    sp6C = sp70 * 9;
    if (sp48 != 0) {
        ret = func_8002CE70(ret, arg0, sp74, sp6C, *arg1, sp7A, arg0->unk38);
        if (arg0->unk34 != 0) {
            *arg1 = *arg1 + arg0->unk34 * 2;
        } else {
            *arg1 = *arg1 + 0x20;
        }
        arg0->unk34 = arg0->unk14 & 0xF;
        arg0->unk3C = arg0->unk20->unk0 + (arg0->unk14 >> 4) * 9 + 9;
        arg0->unk30 = arg0->unk14;
        sp50 = *arg1;
        while (sp5C < arg2) {
            arg2 -= sp5C;
            sp58 = (((sp70 + 1) << 5) + sp50 + 0x10) & ~0x1F;
            sp50 = sp50 + sp5C * 2;
            if (arg0->unk1C != 0 && arg0->unk1C != (u32)-1) {
                arg0->unk1C--;
            }
            if (arg2 < arg0->unk18 - arg0->unk14) {
                sp5C = arg2;
            } else {
                sp5C = arg0->unk18 - arg0->unk14;
            }
            sp74 = sp5C + arg0->unk34 - 0x10;
            if (sp74 < 0) {
                sp74 = 0;
            }
            sp70 = (sp74 + 0xF) >> 4;
            sp6C = sp70 * 9;
            ret = func_8002CE70(ret, arg0, sp74, sp6C, sp58, sp7A, arg0->unk38 | 2);
            cmd = (u32 *)ret;
            ret += 8;
            cmd[0] = ((arg0->unk34 * 2 + sp58) & 0xFFFFFF) | 0x0A000000;
            cmd[1] = ((sp50 & 0xFFFF) << 16) | ((sp5C * 2) & 0xFFFF);
        }
        arg0->unk34 = (arg0->unk34 + arg2) & 0xF;
        arg0->unk30 += arg2;
        arg0->unk3C += sp70 * 9;
        return ret;
    }
    sp5C = sp70 << 4;
    sp68 = (arg0->unk3C + sp6C) - (arg0->unk20->unk0 + arg0->unk20->unk4);
    if (sp68 < 0) {
        sp68 = 0;
    }
    sp60 = (sp68 / 9) << 4;
    if (sp5C + sp54 < sp60) {
        sp60 = sp5C + sp54;
    }
    sp6C -= sp68;
    if (sp60 - (sp60 & 0xF) < arg2) {
        sp4C = 1;
        ret = func_8002CE70(ret, arg0, sp5C - sp60, sp6C, *arg1, sp7A, arg0->unk38);
        if (arg0->unk34 != 0) {
            *arg1 = *arg1 + arg0->unk34 * 2;
        } else {
            *arg1 = *arg1 + 0x20;
        }
        arg0->unk34 = (arg0->unk34 + arg2) & 0xF;
        arg0->unk30 += arg2;
        arg0->unk3C += sp70 * 9;
    } else {
        arg0->unk34 = 0;
        arg0->unk3C += sp70 * 9;
    }
    if (sp60 != 0) {
        arg0->unk34 = 0;
        if (sp4C != 0) {
            sp64 = (sp54 + sp5C - sp60) * 2;
        } else {
            sp64 = 0;
        }
        cmd = (u32 *)ret;
        ret += 8;
        cmd[0] = ((*arg1 + sp64) & 0xFFFFFF) | 0x02000000;
        cmd[1] = sp60 * 2;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E440F0/func_8002CC9C.s")
#else
// NONMATCHING: -O0 original: args and the object pointer are homed to the stack and reloaded (mine keeps them in
// s0/a3), 0x28 frame vs 0x20, empty delay slots, dead `b; nop` tails. Same calls (func_8002C5C0 then bcopy) in the
// same order and on the same side of the stores, same offsets/widths, same signed `div` by 9.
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
