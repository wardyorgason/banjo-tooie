#include "common.h"

typedef struct {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ f32 rot[3];
    /* 0x18 */ Unk80132ED0 *unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ f32 unk20[3];
    /* 0x2C */ s16 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ s16 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ u8 unk40;
    /* 0x41 */ u8 unk41;
    /* 0x42 */ u8 unk42;
} NcPodFixPos;

s16 func_8001B668(s32, s32);
void func_8001B754(s16);
void *func_8001B798(s16);
void ml_vec3f_clear(f32 vec[3]);
s32 func_800A5800(s32);
void _cadbfunc_entrypoint_0(s32 *);
void _cadbfunc_entrypoint_2(s32 *);

NcPodFixPos *ncpodfixpos_entrypoint_2(s16 arg0);
void func_80800118_ncpodfixpos(NcPodFixPos *this, s32 arg1, s32 arg2);

s32 func_80800000_ncpodfixpos(Unk80132ED0 *arg0, s32 arg1) {
    return (arg1 == -1) ? 0 : (arg1 == arg0->unk12_1);
}

s16 ncpodfixpos_entrypoint_0(void) {
    s16 id;
    NcPodFixPos *this;

    id = func_8001B668(0, 0x44);
    this = ncpodfixpos_entrypoint_2(id);
    this->unk18 = NULL;
    ml_vec3f_clear(this->unk20);
    ml_vec3f_clear(this->pos);
    ml_vec3f_clear(this->rot);
    this->unk2C = 0;
    this->unk38 = -1;
    this->unk40 = 0;
    this->unk41 = 0;
    this->unk42 = 0;
    this->unk3C = 0;
    this->unk18 = NULL;
    this->unk1C = -1;
    this->unk30 = 40.0f;
    this->unk34 = 1.0f;
    return id;
}

void ncpodfixpos_entrypoint_1(s16 arg0) {
    func_8001B754(arg0);
}

NcPodFixPos *ncpodfixpos_entrypoint_2(s16 arg0) {
    return func_8001B798(arg0);
}

void func_80800118_ncpodfixpos(NcPodFixPos *this, s32 arg1, s32 arg2) {
    this->unk3C = arg2;
    if (arg2 == 1) {
        func_800A5800(this->unk38);
        _cadbfunc_entrypoint_0((s32 *)this->pos);
        _cadbfunc_entrypoint_2((s32 *)this->rot);
        this->unk42 = 0;
    }
}

void ncpodfixpos_entrypoint_3(NcPodFixPos *this, s32 arg1, s32 arg2) {
    this->unk38 = arg2;
    func_80800118_ncpodfixpos(this, arg1, 1);
}

void ncpodfixpos_entrypoint_4(NcPodFixPos *this, Unk80132ED0 *arg1) {
    this->unk18 = arg1;
    this->unk1C = arg1->unk12_1;
}

void ncpodfixpos_entrypoint_5(NcPodFixPos *this, s32 arg1) {
    this->unk2C = arg1;
}

void ml_vec3f_copy(f32 dst[3], f32 src[3]);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
void func_80103DFC(Actor *, f32 *);
Actor *func_80106790(Unk80132ED0 *);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_apply_scale(f32 vec[3], f32 scale);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void func_800F5BC4(s32, f32 *);

s32 func_808001A8_ncpodfixpos(NcPodFixPos *this) {
    f32 sp54[3];
    s32 pad50;
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];

    if (this->unk2C & 1) {
        if (func_80800000_ncpodfixpos(this->unk18, this->unk1C)) {
            func_80103DFC(func_80106790(this->unk18), sp54);
            if ((this->unk2C & 0x400) && this->unk42) {
                ml_getdiff_vec3f(sp44, sp54, this->unk20);
                ml_vec3f_apply_scale(sp44, 0.3f);
                ml_vec3f_add(this->unk20, sp44);
            } else {
                ml_vec3f_copy(this->unk20, sp54);
                this->unk42 = 1;
            }
        }
        return 1;
    }
    if (this->unk2C & 0x40) {
        func_800F5BC4(character_getActiveIndex(), sp38);
        character_getCoords(character_getActiveIndex(), sp54);
        ml_vec3f_add(sp54, sp38);
        if ((this->unk2C & 0x400) && this->unk42) {
            ml_getdiff_vec3f(sp2C, sp54, this->unk20);
            ml_vec3f_apply_scale(sp2C, 0.3f);
            ml_vec3f_add(this->unk20, sp2C);
        } else {
            this->unk42 = 1;
            ml_vec3f_copy(this->unk20, sp54);
        }
        return 1;
    }
    if (this->unk2C & 0x80) {
        return 1;
    }
    return 0;
}

s32 func_80110024(s32);
void func_800F18FC(f32 *, f32 *, f32 *);
f32 ml_normalizeAngle_f(f32);
void _ncpod_entrypoint_8(s32, NcPodFixPos *, f32 *);
void _ncpod_entrypoint_9(s32, f32);
void _ncpod_entrypoint_11(s32, f32);

s32 ncpodfixpos_entrypoint_6(s16 arg0, s32 arg1) {
    NcPodFixPos *this;
    s32 pad2C;
    s32 sp24;

    this = ncpodfixpos_entrypoint_2(arg0);
    switch (this->unk3C) {
        case 0:
            break;
        case 1:
            sp24 = func_80110024(arg1);
            if (func_808001A8_ncpodfixpos(this)) {
                func_800F18FC(this->unk20, this->pos, this->rot);
                this->rot[0] = ml_normalizeAngle_f(-this->rot[0]);
            }
            _ncpod_entrypoint_8(sp24, this, this->rot);
            _ncpod_entrypoint_9(sp24, this->unk30);
            if (this->unk30 == 40.0f) {
                _ncpod_entrypoint_11(sp24, this->unk34);
            }
            break;
    }
    return 3;
}
