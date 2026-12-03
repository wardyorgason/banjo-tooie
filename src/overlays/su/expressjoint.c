#include "common.h"

typedef struct {
    /* 0x00 */ u8 *unk0;
    /* 0x04 */ u8 *unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
    /* 0x0C */ u8 unkC;
    u8 padD[3];
} SuExpressJoint;

typedef struct {
    u8 pad0[4];
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
} SuExpressJointObj;

extern s16 D_80801820_suexpressjoint;
extern s16 D_80801830_suexpressjoint;
extern SuExpressJoint D_80801838_suexpressjoint[];
extern u8 D_80801824_suexpressjoint[];
extern s32 func_80800000_suexpressjoint(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressjoint/func_80800000_suexpressjoint.s")
#else
// NONMATCHING: register allocation only (limit in $a2 instead of $a1, extra move a1,v0)
s32 func_80800000_suexpressjoint(s32 arg0) {
    SuExpressJoint *e;
    s32 i;
    s32 j;

    if (arg0 == D_80801820_suexpressjoint) {
        return 0;
    }
    if (arg0 == D_80801830_suexpressjoint) {
        return 1;
    }
    e = D_80801838_suexpressjoint;
    for (i = 2; i != 0x16; i += 4, e += 4) {
        for (j = 0; j < 4; j++) {
            if (arg0 == e[j].unk8) {
                return i + j;
            }
        }
    }
    return -1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressjoint/suexpressjoint_entrypoint_0.s")
#else
// NONMATCHING: register allocation only (index in $v1, load result in $v0)
s32 suexpressjoint_entrypoint_0(s16 arg0) {
    s32 idx;

    idx = func_80800000_suexpressjoint(arg0);
    if (idx == -1) {
        return 0;
    }
    return D_80801824_suexpressjoint[idx * 16] + 0x20;
}
#endif

void suexpressjoint_entrypoint_1(SuExpressJointObj *arg0, s16 arg1) {
    arg0->unk4 = arg1;
    arg0->unk6 = func_80800000_suexpressjoint(arg0->unk4);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressjoint/suexpressjoint_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressjoint/suexpressjoint_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressjoint/suexpressjoint_entrypoint_4.s")
