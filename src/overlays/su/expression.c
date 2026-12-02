#include "common.h"
#include "core2/1ED8C80.h"

typedef struct {
    u8 pad0[2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 padC[2];
    s16 unkE;
    u8 pad10[2];
    u8 unk12;
    u8 unk13;
} Expression;

typedef struct {
    u8 pad0[4];
    u8 unk4;
    u8 pad5;
} ExpressionInfo;

void _suexpressmorph_entrypoint_2(void *);
void _suexpressmorph_entrypoint_4(void *);
ExpressionInfo *func_80800CF4_suexpression(s32 arg0);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expression/suexpression_entrypoint_0.s")

s32 suexpression_entrypoint_1(u8 arg0) {
    ExpressionInfo *info = func_80800CF4_suexpression(arg0);

    if (info == NULL) {
        return 0;
    }
    return info->unk4;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expression/suexpression_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expression/suexpression_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expression/suexpression_entrypoint_4.s")

void suexpression_entrypoint_5(Expression *this) {
    if (this->unk2) {
        _suexpressmorph_entrypoint_4((u8 *)this + this->unk2);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expression/suexpression_entrypoint_6.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expression/suexpression_entrypoint_7.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expression/suexpression_entrypoint_8.s")

void suexpression_entrypoint_9(Expression *this) {
    this->unk12 = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expression/suexpression_entrypoint_10.s")

void suexpression_entrypoint_11(Expression *this) {
    if (this->unk2) {
        _suexpressmorph_entrypoint_2((u8 *)this + this->unk2);
    }
}

void suexpression_entrypoint_12(Expression *this, f32 arg1, f32 arg2) {
    this->unk6 = arg1;
    this->unkA = arg2;
}

void suexpression_entrypoint_13(Expression *this, f32 *arg1, f32 *arg2) {
    *arg1 = this->unk4;
    *arg2 = this->unk8;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expression/suexpression_entrypoint_14.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expression/suexpression_entrypoint_15.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expression/suexpression_entrypoint_16.s")

void suexpression_entrypoint_17(Expression *this, s32 arg1) {
    this->unkE = arg1;
}

void suexpression_entrypoint_18(Expression *this, s32 arg1) {
    this->unk13 = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expression/suexpression_entrypoint_19.s")

void *suexpression_entrypoint_20(Actor *this) {
    if (this->pad94_18) {
        return actor_getAdditionalMem(this, this->pad94_18 - 1);
    }
    return NULL;
}

extern ExpressionInfo D_80800D60_suexpression[];

ExpressionInfo *func_80800CF4_suexpression(s32 arg0) {
    u32 idx = arg0 - 0xC;

    if (idx >= 0xC6) {
        return NULL;
    }
    return &D_80800D60_suexpression[idx];
}
