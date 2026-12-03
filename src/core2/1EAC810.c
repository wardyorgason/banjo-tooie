#include "common.h"

extern s32 func_800BDC5C(void);

s32 func_800D2F20(void) {
    return func_800BDC5C() * 4;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D2F44.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D3104.s")

extern u8 D_8011B580[];
extern s8 D_8012B370[];
extern s32 string_length(char *);

void func_800D34A0(void) {
    s32 len;
    s32 i;
    s32 j;

    len = string_length((char *)D_8011B580);
    for (i = 0; i < 0x80; i++) {
        for (j = 0; j < len; j++) {
            if (D_8011B580[j] == i) {
                D_8012B370[i] = j;
                break;
            }
        }
        if (j == len) {
            D_8012B370[i] = -1;
        }
    }
}

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 pad2;
    /* 0x4 */ u32 unk4;
} Struct_8011B560;

extern Struct_8011B560 D_8011B560[];
extern void *asset_load(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D3524.s")
#else
// NONMATCHING: frame is 0x28 where the original has 0x20 (one extra stack slot)
s32 func_800D3524(s32 arg0) {
    Struct_8011B560 *p;
    s32 ret;

    p = &D_8011B560[arg0];
    ret = p->unk4;
    if (ret == 0) {
        ret = asset_load(p->unk0);
        p->unk4 = ret;
    }
    return ret;
}
#endif

extern u8 D_8011B562[];

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D3574.s")

u8 func_800D35BC(s32 arg0) {
    return D_8011B562[arg0 * 8];
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D35D0.s")
#else
// NONMATCHING: branch-likely vs plain branches, `li v1,-1` hoisted, epilogue order
s32 func_800D35D0(s32 arg0, s32 arg1) {
    s32 ret = -1;

    if ((arg0 != 2) && (arg0 != 0) && (arg1 >= 0x61) && (arg1 < 0x7B)) {
        arg1 -= 0x20;
    }
    switch (arg0) {
        case 0:
            if ((arg1 >= 0x21) && (arg1 < 0x7B)) {
                ret = arg1 - 0x21;
            }
            break;
        case 1:
            if (arg1 < 0x80) {
                ret = D_8012B370[arg1];
                if (ret < 0) {
                    ret = -1;
                }
            }
            break;
        case 2:
            if ((arg1 > 0) && (arg1 < 0xFD)) {
                ret = arg1;
            }
            break;
        case 3:
            if ((arg1 >= 0x30) && (arg1 < 0x3B)) {
                ret = arg1 - 0x30;
            } else {
                ret = 0xB;
            }
            break;
    }
    return ret;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC810/func_800D36A8.s")

extern s32 func_800D35D0(s32, s32);
extern s32 func_800D3524(s32);
extern s32 func_800D3574(s32);
extern s32 func_800B0D6C(void *, s32);

s32 func_800D36C4(s32 arg0, s32 arg1) {
    void *p;
    s32 x;

    x = func_800D35D0(arg0, arg1);
    p = (void *)func_800D3524(arg0);
    if ((x < 0) || (p == 0)) {
        return func_800D3574(arg0);
    }
    return ((u8 *)func_800B0D6C(p, x))[2];
}

extern s32 func_800D6C34(s32);

s32 func_800D3724(s32 arg0) {
    s32 ret;

    if (D_8011B560[arg0].unk4 != 0) {
        ret = func_800D6C34(D_8011B560[arg0].unk0);
    } else {
        ret = 1;
    }
    return ret;
}
