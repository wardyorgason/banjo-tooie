#include "common.h"
#include "core2/1E691A0.h"
#include "core2/1EBA250.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EE5DF0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDFED0.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
} Expression;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 unk4;
    u8 pad5;
} ExpressionInfo;

s32 _suexpressmorph_entrypoint_0(s16);
void _suexpressmorph_entrypoint_2(void *);
void _suexpressmorph_entrypoint_3(void *, s16);
s32 _suexpressjoint_entrypoint_0(s16);
void _suexpressjoint_entrypoint_1(void *, s16);
void _suexpressmorph_entrypoint_5(void *, s16);
void _suexpressmorph_entrypoint_1(void *);
void _suexpressjoint_entrypoint_4(void *, Actor *);
void _suexpressjoint_entrypoint_3(Unk80132ED0 *, void *, s32);
void suexpression_entrypoint_15(Expression *this, Unk80132ED0 *arg1, f32 *arg2);
void suexpression_entrypoint_16(Expression *this, Unk80132ED0 *arg1);
void _suexpressjoint_entrypoint_2(void *, s16);
void _suexpressmorph_entrypoint_4(void *);
ExpressionInfo *func_80800CF4_suexpression(s32 arg0);
extern f32 func_800F0E7C(f32, f32);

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

void suexpression_entrypoint_2(u8 arg0, Unk80132ED0 *arg1, f32 *arg2) {
    Actor *actor;
    ExpressionInfo *info;

    info = func_80800CF4_suexpression(arg0);
    actor = func_80106790(arg1);
    if (info == NULL) {
        func_80103DFC(actor, arg2);
        return;
    }
    if (info->unk2) {
        if (actor->unk7C_12) {
            func_800DBEFC((UNKfunc_800DBEB0_ARG0 *)arg1->unk4, info->unk2, arg2);
            return;
        }
        arg2[0] = actor->position[0];
        arg2[1] = actor->position[1] + info->unk0 * actor->scale;
        arg2[2] = actor->position[2];
    } else {
        arg2[0] = actor->position[0];
        arg2[1] = actor->position[1] + info->unk0 * actor->scale;
        arg2[2] = actor->position[2];
    }
}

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

void suexpression_entrypoint_6(Expression *this, s16 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg3 == 0) {
        this->unk2 = 0;
    } else {
        this->unk2 = arg2;
    }
    if (arg4 == 0) {
        this->unk0 = 0;
    } else {
        this->unk0 = arg2 + arg3;
    }
    if (this->unk2) {
        _suexpressmorph_entrypoint_5((u8 *)this + this->unk2, arg1);
    }
    if (this->unk0) {
        _suexpressjoint_entrypoint_2((u8 *)this + this->unk0, arg1);
    }
    this->unk6 = 0;
    this->unk4 = 0;
    this->unkA = 0;
    this->unk8 = 0;
    this->unk10 = 0x4B;
    this->unk11 = 0x4B;
    this->unk12 = 1;
    this->unkE = 0;
    this->unk13 = 0;
    this->unkC = arg1;
}

void *suexpression_entrypoint_7(Actor *this, s32 arg1, s16 arg2) {
    void *mem;
    s32 morphSize;
    s32 jointSize;
    s32 headerSize;

    suexpression_entrypoint_3(arg2, &morphSize, &jointSize, &headerSize);
    mem = func_80100074(this, arg1, jointSize + morphSize + headerSize);
    suexpression_entrypoint_6(mem, arg2, headerSize, morphSize, jointSize);
    this->pad94_18 = arg1 + 1;
    return mem;
}

void suexpression_entrypoint_8(Actor *this, s32 arg1) {
    if (actor_getAdditionalMem(this, arg1)) {
        func_80100074(this, arg1, 0);
    }
    this->pad94_18 = 0;
}

void suexpression_entrypoint_9(Expression *this) {
    this->unk12 = 0;
}

void suexpression_entrypoint_10(Expression *this, Unk80132ED0 *arg1, f32 *arg2) {
    f32 sp2C[3];
    Actor *actor;

    if (this->unk0) {
        _suexpressjoint_entrypoint_3(arg1, (u8 *)this + this->unk0, this->unk12);
    }
    if (this->unk2) {
        _suexpressmorph_entrypoint_1((u8 *)this + this->unk2);
    }
    if (this->unk4 || this->unk6 || this->unk8 || this->unkA) {
        if (arg2) {
            suexpression_entrypoint_15(this, arg1, arg2);
        } else if (func_8010D23C() && !this->unk13) {
            actor = func_80106790(arg1);
            func_8008FE94(5, sp2C);
            if (!this->unkE || (ml_vec3f_distance_sq(actor->position, sp2C) < this->unkE * this->unkE)) {
                suexpression_entrypoint_15(this, arg1, sp2C);
            } else {
                suexpression_entrypoint_16(this, arg1);
            }
        } else {
            suexpression_entrypoint_16(this, arg1);
        }
        if (this->unk13 == 1) {
            this->unk13 = 0;
        }
    }
    this->unk12 = 1;
}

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

void suexpression_entrypoint_14(Expression *this, f32 arg1, f32 arg2) {
    this->unk10 = (u32)(100.0f * arg1);
    this->unk11 = (u32)(100.0f * arg2);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expression/suexpression_entrypoint_15.s")
#else
// NONMATCHING: local array at sp+0x44 vs 0x3C, f2/f12 register swap, .rodata vs R_ label for the 0.1f/0.97f literals
void suexpression_entrypoint_15(Expression *this, Unk80132ED0 *arg1, f32 *arg2) {
    f32 sp54;
    f32 sp50;
    f32 sp3C[3];
    f32 yaw;
    f32 pitch;
    f32 cur;
    f32 res;

    yaw = arg1->unk28_23;
    pitch = arg1->unk24_7;
    suexpression_entrypoint_2(*((u8 *)this + 0xD), arg1, sp3C);
    func_800F1E6C(sp3C, arg2, &sp54);
    yaw = ml_absNormalizeAngle_f(yaw);
    sp54 = func_800F0E7C(sp54, yaw);
    if (sp54 < (f32)this->unk6 + yaw && yaw - (f32)this->unk6 < sp54 && this->unk6 != 0) {
        cur = (f32)this->unk4 + yaw;
        if (cur < sp54 && this->unk4 < this->unk6) {
            this->unk4 = (f32)this->unk4 + (sp54 - cur) * 0.1f;
            cur = (f32)this->unk4 + yaw;
        }
        if (sp54 < cur && -this->unk6 < this->unk4) {
            this->unk4 = (f32)this->unk4 - (cur - sp54) * 0.1f;
        }
        sp50 = func_800F1828(sp3C, arg2);
        pitch = ml_absNormalizeAngle_f(pitch);
        res = func_800F0E7C(sp50, pitch);
        if (res < (f32)this->unkA + pitch && pitch - (f32)this->unkA < res && this->unkA != 0) {
            cur = (f32)this->unk8 + pitch;
            if (cur < res && this->unk8 < this->unkA) {
                this->unk8 = (f32)this->unk8 + (res - cur) * 0.1f;
                cur = (f32)this->unk8 + pitch;
            }
            if (res < cur && -this->unkA < this->unk8) {
                this->unk8 = (f32)this->unk8 - (cur - res) * 0.1f;
            }
        }
        if ((f32)this->unkA * 1.5f + pitch <= res || res <= pitch - (f32)this->unkA * 1.5f) {
            this->unk8 = (f32)this->unk8 * 0.97f;
        }
    }
    if ((f32)this->unk6 * 1.5f + yaw <= sp54 || sp54 <= yaw - (f32)this->unk6 * 1.5f) {
        this->unk4 = (f32)this->unk4 * 0.97f;
        this->unk8 = (f32)this->unk8 * 0.97f;
    }
}
#endif

void suexpression_entrypoint_16(Expression *this, Unk80132ED0 *arg1) {
    this->unk4 = this->unk4 * 0.97f;
    this->unk8 = this->unk8 * 0.97f;
}

void suexpression_entrypoint_17(Expression *this, s32 arg1) {
    this->unkE = arg1;
}

void suexpression_entrypoint_18(Expression *this, s32 arg1) {
    this->unk13 = arg1;
}

void suexpression_entrypoint_19(Expression *this, Actor *arg1) {
    s32 sp2C;

    sp2C = func_8010262C(arg1->unk0, suexpression_entrypoint_1(this->unkC));
    if (sp2C) {
        if (this->unk0) {
            _suexpressjoint_entrypoint_4((u8 *)this + this->unk0, arg1);
        }
        if (this->unk4 || this->unk6 || this->unk8 || this->unkA) {
            func_800E0AFC((Unkfunc_800E0960_1 *)sp2C, 0x12, 1.0f, (-this->unk8 * this->unk11) * 0.01f, (this->unk4 * this->unk10) * 0.01f, 0.0f);
            func_800E0AFC((Unkfunc_800E0960_1 *)sp2C, 1, 1.0f, (-this->unk8 * (100 - this->unk11)) * 0.01f, (this->unk4 * (100 - this->unk10)) * 0.01f, 0.0f);
        }
    }
}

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
