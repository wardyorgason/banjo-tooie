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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/fixpos/func_808001A8_ncpodfixpos.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/fixpos/ncpodfixpos_entrypoint_6.s")
