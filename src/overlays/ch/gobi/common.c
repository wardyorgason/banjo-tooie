#include "common.h"

void _subaddieaudioquick_entrypoint_3(Actor *, f32 *, u32 *, f32);
void _subaddieaudioquick_entrypoint_4(Actor *, f32 *, u32 *, u32 *);
s32 func_800C0638();
s32 func_801022E4(Actor *);

extern u32 D_80800200_chgobicommon[];
extern u32 D_80800210_chgobicommon[];
extern u32 D_8080021C_chgobicommon[];
extern u32 D_8080022C_chgobicommon[];
extern u32 D_80800238_chgobicommon[];
extern u32 D_80800244_chgobicommon[];
extern u32 D_80800254_chgobicommon[];
extern u32 D_80800264_chgobicommon[];
extern u32 D_80800270_chgobicommon[];

void func_80800070_chgobicommon(Actor *this);
void func_808000EC_chgobicommon(Actor *this);
void func_808001AC_chgobicommon(Actor *this);

void chgobicommon_entrypoint_0(Actor *this) {
    switch (func_801022E4(this)) {
        case 0x221:
            func_80800070_chgobicommon(this);
            break;
        case 0x222:
            func_808000EC_chgobicommon(this);
            break;
        case 0x223:
            func_808001AC_chgobicommon(this);
            break;
    }
}

void func_80800070_chgobicommon(Actor *this) {
    _subaddieaudioquick_entrypoint_4(this, this->position, D_8080021C_chgobicommon, D_80800244_chgobicommon);
    _subaddieaudioquick_entrypoint_4(this, this->position, D_8080022C_chgobicommon, D_80800254_chgobicommon);
    if (!func_800C0638()) {
        _subaddieaudioquick_entrypoint_3(this, this->position, D_80800238_chgobicommon, 0.03f);
    }
}

void func_808000EC_chgobicommon(Actor *this) {
    if (!func_800C0638()) {
        _subaddieaudioquick_entrypoint_4(this, this->position, D_80800264_chgobicommon, D_80800270_chgobicommon);
    }
    _subaddieaudioquick_entrypoint_3(this, this->position, D_80800200_chgobicommon, 0.26f);
    _subaddieaudioquick_entrypoint_3(this, this->position, D_80800210_chgobicommon, 0.41f);
    _subaddieaudioquick_entrypoint_3(this, this->position, D_80800200_chgobicommon, 0.55f);
    _subaddieaudioquick_entrypoint_3(this, this->position, D_80800200_chgobicommon, 0.62f);
}

void func_808001AC_chgobicommon(Actor *this) {
    _subaddieaudioquick_entrypoint_3(this, this->position, D_80800200_chgobicommon, 0.65f);
    _subaddieaudioquick_entrypoint_3(this, this->position, D_80800210_chgobicommon, 0.0f);
}
