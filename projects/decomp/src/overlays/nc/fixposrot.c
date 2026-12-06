#include "common.h"

typedef struct {
    f32 pos[3];
    f32 rot[3];
    s16 unk18;
} NcFixPosRot;

void* heap_alloc(s32 size);
void ml_vec3f_clear(f32 vec[3]);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
f32 ml_normalizeAngle_f(f32);
void func_800F18FC(f32*, f32*, f32*);
void func_8010FE14(s32, f32*, f32*);
void func_800A5800(s32);
void _cadbfunc_entrypoint_0(s32*);
void _cadbfunc_entrypoint_2(s32*);
void func_800C52F4(s32, s32);
void func_800C53EC(s32, s32);
void func_8010F9C0(s32, s32);
NcFixPosRot* func_8011001C(s32);

NcFixPosRot* ncfixposrot_entrypoint_0(void)
{
    NcFixPosRot* this;

    this = heap_alloc(sizeof(NcFixPosRot));
    ml_vec3f_clear(this->pos);
    ml_vec3f_clear(this->rot);
    this->unk18 = 0;
    return this;
}

void ncfixposrot_entrypoint_1(void* arg0) 
{
    heap_free(arg0);
}
void ncfixposrot_entrypoint_2(NcFixPosRot* this, f32* arg1)
{
    func_800F18FC(arg1, this->pos, this->rot);
    this->rot[0] = ml_normalizeAngle_f(-this->rot[0]);
    this->rot[2] = 0.0f;
}

void ncfixposrot_entrypoint_3(NcFixPosRot* this, f32 arg1)
{
    this->rot[2] = ml_normalizeAngle_f(arg1);
}

void ncfixposrot_entrypoint_4(NcFixPosRot* this, f32* arg1)
{
    ml_vec3f_copy(this->rot, arg1);
}

void ncfixposrot_entrypoint_5(f32* dst, f32* src)
{
    ml_vec3f_copy(dst,src);
}

void ncfixposrot_entrypoint_6(NcFixPosRot* this, s32 arg1)
{
    func_8010FE14(arg1, this->pos, this->rot);
}

void ncfixposrot_entrypoint_7(NcFixPosRot* this, s32 arg1)
{
    func_800A5800(arg1);
    _cadbfunc_entrypoint_0((s32*)this->pos);
    _cadbfunc_entrypoint_2((s32*)this->rot);
}

void ncfixposrot_entrypoint_8(s32 arg0, s32 arg1)
{
    func_8010F9C0(arg0, 3);
    ncfixposrot_entrypoint_7(func_8011001C(arg0), arg1);
}

void ncfixposrot_entrypoint_9(s32 arg0)
{
    NcFixPosRot* this;

    this = func_8011001C(arg0);
    if (this->unk18 != 0) {
        func_800C53EC(0, 0);
        this->unk18 = 0;
    }
    func_8010F9C0(arg0, 2);
}

void ncfixposrot_entrypoint_10(s32 arg0, f32* arg1, f32* arg2)
{
    NcFixPosRot* this;

    func_8010F9C0(arg0, 3);
    this = func_8011001C(arg0);
    ml_vec3f_copy(this->pos, arg1);
    ml_vec3f_copy(this->rot, arg2);
}

void ncfixposrot_entrypoint_11(s32 arg0, f32* arg1, f32* arg2)
{
    NcFixPosRot* this;

    func_8010F9C0(arg0, 3);
    this = func_8011001C(arg0);
    ml_vec3f_copy(this->pos, arg1);
    ncfixposrot_entrypoint_2(this, arg2);
}

void ncfixposrot_entrypoint_12(NcFixPosRot* this, f32* arg1)
{
    ml_vec3f_copy(arg1, this->pos);
}

void ncfixposrot_entrypoint_13(NcFixPosRot* this, f32* arg1)
{
    ml_vec3f_copy(arg1, this->rot);
}

void ncfixposrot_entrypoint_14(NcFixPosRot* this)
{
    func_800C52F4(0, 0);
    this->unk18 = 1;
}
