#include "core2/1EEEC40.h"
#include "core2/1EC8070.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
} Struct_1EEEC40;

#define SELF_1EEEC40(ps) ((Struct_1EEEC40 *)(ps)->backpack)

void func_801107F0(PlayerState *, f32 *);
void func_80115428(PlayerState *arg0, f32 arg1, f32 arg2);
void func_80115484(PlayerState *arg0, f32 *arg1);

s32 func_80115350() 
{
    return 0x1C;
}

f32 func_80115358(PlayerState *arg0, f32 arg1) {
    Struct_1EEEC40 *self = SELF_1EEEC40(arg0);

    if (arg1 < self->unkC) {
        arg1 = self->unkC;
    } else if (self->unk10 < arg1) {
        arg1 = self->unk10;
    }
    return arg1;
}

void func_8011539C(PlayerState *arg0, f32 arg1, f32 arg2, f32 arg3) {
    SELF_1EEEC40(arg0)->unk0 = arg1;
    SELF_1EEEC40(arg0)->unk4 = arg2;
    SELF_1EEEC40(arg0)->unk8 = arg3;
    func_80115428(arg0, sqrtf(arg1 * arg1 + arg3 * arg3), sqrtf(arg2 * arg2 + arg3 * arg3));
}

void func_80115428(PlayerState *arg0, f32 arg1, f32 arg2) {
    SELF_1EEEC40(arg0)->unk14 = arg1;
    SELF_1EEEC40(arg0)->unk18 = arg2;
}

void func_80115444(PlayerState *arg0, f32 *arg1, f32 *arg2) {
    *arg1 = SELF_1EEEC40(arg0)->unkC;
    *arg2 = SELF_1EEEC40(arg0)->unk10;
}

f32 func_80115460(PlayerState *arg0) {
    return SELF_1EEEC40(arg0)->unk8;
}

f32 func_8011546C(PlayerState *arg0) {
    return SELF_1EEEC40(arg0)->unk0;
}

f32 func_80115478(PlayerState *arg0) {
    return SELF_1EEEC40(arg0)->unk4;
}

void func_80115484(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void func_801154A4(PlayerState *arg0) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 mag;

    if (SELF_1EEEC40(arg0)->unkC < SELF_1EEEC40(arg0)->unk14) {
        func_80115484(arg0, sp38);
        func_801107F0(arg0, sp44);
        ml_getdiff_vec3f(sp2C, sp44, sp38);
        mag = ml_vec3f_magnitude(sp2C);
        if (SELF_1EEEC40(arg0)->unk14 < mag) {
            SELF_1EEEC40(arg0)->unkC = SELF_1EEEC40(arg0)->unk14;
        } else if (SELF_1EEEC40(arg0)->unkC < mag) {
            SELF_1EEEC40(arg0)->unkC = mag;
        }
    } else {
        SELF_1EEEC40(arg0)->unkC = SELF_1EEEC40(arg0)->unk14;
    }
    SELF_1EEEC40(arg0)->unk10 = SELF_1EEEC40(arg0)->unk18;
}

void func_80115564(PlayerState *arg0) {
    SELF_1EEEC40(arg0)->unkC = SELF_1EEEC40(arg0)->unk14;
    SELF_1EEEC40(arg0)->unk10 = SELF_1EEEC40(arg0)->unk18;
}

s32 func_80115580(PlayerState *arg0, f32 *arg1) {
    f32 sp1C[3];
    f32 dist;

    func_801107F0(arg0, sp1C);
    dist = ml_vec3f_distance_sq(sp1C, arg1);
    return (SELF_1EEEC40(arg0)->unk10 * 1.5f) * (SELF_1EEEC40(arg0)->unk10 * 1.5f) < dist;
}

f32 func_801155E8(PlayerState *arg0) {
    return SELF_1EEEC40(arg0)->unk10 * 1.5f;
}
