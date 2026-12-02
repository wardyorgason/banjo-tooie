#include "common.h"

s32 _sucoaster_entrypoint_0(Actor *, s32);
void _sucoaster_entrypoint_2(Actor *);
s32 _sucoaster_entrypoint_21(Actor *, s32, s32);
void _chbadshad_entrypoint_3(Actor *, f32 *, s32, f32, s32 *);
void func_80102FDC(Actor *, f32);
void func_8010A3E8(Actor *, f32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void func_8080013C_chfairgroundworker(Actor *this);

extern s32 D_80800428_chfairgroundworker[];
extern s32 D_80800430_chfairgroundworker[];

extern ActorData D_80800308_chfairgroundworker;
ActorData* chfairgroundworker_entrypoint_0()
{
    return &D_80800308_chfairgroundworker;
}
extern ActorData D_80800350_chfairgroundworker;
ActorData* chfairgroundworker_entrypoint_1()
{
    return &D_80800350_chfairgroundworker;
}
extern ActorData D_80800398_chfairgroundworker;
ActorData* chfairgroundworker_entrypoint_2()
{
    return &D_80800398_chfairgroundworker;
}
extern ActorData D_808003E0_chfairgroundworker;
ActorData* chfairgroundworker_entrypoint_3()
{
    return &D_808003E0_chfairgroundworker;
}
void func_80800030_chfairgroundworker(Actor *this)
{
    _sucoaster_entrypoint_0(this, 0);
    func_80102FDC(this, this->scale * 0.85f);
    func_8010A3E8(this, 0.7f);
    this->unk94_16 = 1;
}

void func_80800098_chfairgroundworker(Actor *this)
{
    _sucoaster_entrypoint_2(this);
    if (this->unk7C_12) {
        _chbadshad_entrypoint_3(this, this->position, 3, this->scale * 1.5294117f, D_80800428_chfairgroundworker);
    }
}

s32 func_808000FC_chfairgroundworker(Actor *this, s32 arg1, s32 arg2)
{
    if (arg1 == 0xB6) {
        func_8080013C_chfairgroundworker(this);
    }
    return _sucoaster_entrypoint_21(this, arg1, arg2);
}

void func_8080013C_chfairgroundworker(Actor *this)
{
    s32 i;
    f32 sp60[3];
    f32 sp54[3];
    s32 id;

    ml_vec3f_copy(sp54, this->position);
    ml_translateAngleDist(sp54, this->rotation[1], this->scale * 300.0f);
    id = func_800B53A4(5);
    for (i = 0; i < 5; i++) {
        ml_vec3f_getVecFromYaw(sp60, i * 72.0f, 5.0f);
        ml_vec3f_add(sp60, sp54);
        func_800BABB8(id, sp60, sp54, 1.0f, D_80800430_chfairgroundworker);
    }
}
