#include "common.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ f32 unk8[1];
} SuExpressMorph;

s32 func_80800000_suexpressmorph(s16);
extern u8 D_80801327_suexpressmorph[];

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressmorph/func_80800000_suexpressmorph.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressmorph/suexpressmorph_entrypoint_0.s")
#else
// NONMATCHING: temp register choice and addiu/add order in the size expression
s32 suexpressmorph_entrypoint_0(s16 arg0) {
    s32 idx;
    s32 size;

    idx = func_80800000_suexpressmorph(arg0);
    if (idx == -1) {
        return 0;
    }
    size = D_80801327_suexpressmorph[idx * 12] * 4;
    return (size + 8) + size;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressmorph/func_808000EC_suexpressmorph.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressmorph/func_808002BC_suexpressmorph.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressmorph/suexpressmorph_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressmorph/suexpressmorph_entrypoint_2.s")

void suexpressmorph_entrypoint_3(SuExpressMorph *arg0, s16 arg1) {
    arg0->unk0 = arg1;
    arg0->unk2 = func_80800000_suexpressmorph(arg0->unk0);
}

void suexpressmorph_entrypoint_4(SuExpressMorph *arg0, s32 arg1) {
    arg0->unk6 = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressmorph/suexpressmorph_entrypoint_5.s")
