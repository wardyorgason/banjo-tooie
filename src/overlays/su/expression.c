#include "common.h"
#include "core2/1ED8C80.h"

typedef struct {
    s16 unk0;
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
    s16 unk0;
    u8 pad2[2];
    u8 unk4;
    u8 pad5;
} ExpressionInfo;

s32 _suexpressmorph_entrypoint_0(s16);
void _suexpressmorph_entrypoint_2(void *);
void _suexpressmorph_entrypoint_3(void *, s16);
s32 _suexpressjoint_entrypoint_0(s16);
void _suexpressjoint_entrypoint_1(void *, s16);
void _suexpressmorph_entrypoint_4(void *);
ExpressionInfo *func_80800CF4_suexpression(s32 arg0);

f32 suexpression_entrypoint_0(u8 arg0) {
    ExpressionInfo *info = func_80800CF4_suexpression(arg0);

    if (info == NULL) {
        return 0.0f;
    }
    return info->unk0;
}

s32 suexpression_entrypoint_1(u8 arg0) {
    ExpressionInfo *info = func_80800CF4_suexpression(arg0);

    if (info == NULL) {
        return 0;
    }
    return info->unk4;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expression/suexpression_entrypoint_2.s")

void suexpression_entrypoint_3(s16 arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    *arg3 = 0x14;
    *arg1 = _suexpressmorph_entrypoint_0(arg0);
    *arg2 = _suexpressjoint_entrypoint_0(arg0);
    *arg3 = (*arg3 + 3) & 0x7FFFFFFC;
    *arg1 = (*arg1 + 3) & 0x7FFFFFFC;
    *arg2 = (*arg2 + 3) & 0x7FFFFFFC;
}

void suexpression_entrypoint_4(Expression *this, s16 arg1) {
    if (this->unk2) {
        _suexpressmorph_entrypoint_3((u8 *)this + this->unk2, arg1);
    }
    if (this->unk0) {
        _suexpressjoint_entrypoint_1((u8 *)this + this->unk0, arg1);
    }
}

void suexpression_entrypoint_5(Expression *this) {
    if (this->unk2) {
        _suexpressmorph_entrypoint_4((u8 *)this + this->unk2);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expression/suexpression_entrypoint_6.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expression/suexpression_entrypoint_7.s")

void suexpression_entrypoint_8(Actor *this, s32 arg1) {
    if (actor_getAdditionalMem(this, arg1)) {
        func_80100074(this, arg1, 0);
    }
    this->pad94_18 = 0;
}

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

void suexpression_entrypoint_16(Expression *this, s32 arg1) {
    this->unk4 = this->unk4 * 0.97f;
    this->unk8 = this->unk8 * 0.97f;
}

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
