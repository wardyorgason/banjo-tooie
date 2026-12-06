#include "common.h"

typedef struct {
    u8 pad0[0x1C];
    f32 unk1C;
} ChFactoryStationDoorsLocal;

void _capod_entrypoint_13(Unk80132ED0 *, Unk80132ED0 *, u32, u32);
void func_800DF500(f32, f32, f32);
void func_80101870(Actor *arg0, void *arg1);
void func_80101FDC(Actor *, u32);
s32 _glcutDll_entrypoint_19(u32);
s32 flag_getValue(s32);
void actor_mark_delete(Actor *);
s32 timer_reachedZero_dupe(f32 *);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
void func_80103110(Actor *, u32);
f32 func_80103EF4(Actor *);
void _subaddieaudioloop_entrypoint_2(Actor *);
s32 _subaddieaudioloop_entrypoint_4(Actor *, f32 *, u32, u32 *);
void _subaddieaudioquick_entrypoint_2(Actor *, f32[3], s32 *);

extern u32 D_80800250_chfactorystationdoors[];
extern s32 D_8080025C_chfactorystationdoors[];

void func_80800000_chfactorystationdoors(Actor *this)
{
    if (!_glcutDll_entrypoint_19(0x44)) {
        if (flag_getValue(0x163)) {
            actor_mark_delete(this);
        } else {
            func_80101FDC(this, 1);
        }
    }
}

void func_80800054_chfactorystationdoors(Actor *this)
{
    switch (this->unk70_10) {
    case 1:
        func_80103110(this, 0);
        break;
    case 2:
        if (timer_reachedZero_dupe(&this->unk58)) {
            _subaddieaudioloop_entrypoint_2(this);
            _subaddieaudioquick_entrypoint_2(this, this->position, D_8080025C_chfactorystationdoors);
            func_80101FDC(this, 3);
        } else {
            _subaddieaudioloop_entrypoint_4(this, this->position, 1, D_80800250_chfactorystationdoors);
        }
        this->position[1] = ml_map_f(this->unk58, 9.0f, 0.0f, 0.0f, func_80103EF4(this) * 1.65f)
                            + ((ChFactoryStationDoorsLocal *)this->actorData)->unk1C;
        break;
    case 3:
        func_80103110(this, 0);
        break;
    }
}

void func_80800158_chfactorystationdoors(Actor *this, void *arg1)
{
    func_800DF500(1.07f, 1.65f, 1.0f);
    func_80101870(this, arg1);
}

s32 func_8080019C_chfactorystationdoors(Actor *this, s32 arg1, s32 arg2)
{
    if (arg1 == 0x49 && _glcutDll_entrypoint_19(0x44)) {
        ((ChFactoryStationDoorsLocal *)this->actorData)->unk1C = this->position[1];
        func_80101FDC(this, 2);
        this->unk58 = 9.0f;
        if (this->rotation[1] == 90.0f) {
            _capod_entrypoint_13(this->unk0, NULL, 5, 0x900);
        }
        return 1;
    }
    return 0;
}

extern ActorData D_80800268_chfactorystationdoors;
ActorData* chfactorystationdoors_entrypoint_0()
{
    return &D_80800268_chfactorystationdoors;
}
