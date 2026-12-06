#include "common.h"

extern s32 D_80800230_chstatictorch;

void func_8008FB10(f32 *, f32, f32, f32);
s32 func_800C2FDC(u8 id);
void func_800DBEFC(void *, s32, f32 *);
void *actor_getAdditionalMem(Actor *, u32);
void func_80101870(Actor *arg0, void *arg1);
s32 func_80104130();
s32 _subaddieaudioloop_entrypoint_4(Actor *, f32 *, u32, s32 *);
void _suflamefx_entrypoint_0(Actor *, s32, s32, s32);
void _suflamefx_entrypoint_1(Actor *, s32);
void _suflamefx_entrypoint_2(void *, void *);
void _suflamefx_entrypoint_3(void *, void *);
void _suflamefx_entrypoint_7(void *, f32 *, f32, f32, f32, s32, f32);
void func_80800140_chstatictorch(Actor *this);

void func_80800000_chstatictorch(Actor *this, void *arg1) {
    func_80101870(this, arg1);
    if (this->unk7C_12) {
        func_800DBEFC((void *)func_80104130(), 5, (f32 *)this->actorData);
        ((f32 *)this->actorData)[1] += 10.0f;
        if (actor_getAdditionalMem(this, 1)) {
            _suflamefx_entrypoint_3(actor_getAdditionalMem(this, 1), arg1);
        }
    }
}

void func_80800090_chstatictorch(Actor *this) {
    func_8008FB10(this->position, 40.0f, 0.0f, 1.0f);
    _suflamefx_entrypoint_2(actor_getAdditionalMem(this, 1), this->actorData);
    func_80800140_chstatictorch(this);
}

void func_808000E4_chstatictorch(s32 arg0) 
{
}
void func_808000EC_chstatictorch(Actor *this) {
    if (actor_getAdditionalMem(this, 1)) {
        _suflamefx_entrypoint_1(this, 1);
    }
    if (this->unk5F) {
        func_800C2FDC(this->unk5F);
        this->unk5F = 0;
    }
}

void func_80800140_chstatictorch(Actor *this) {
    _subaddieaudioloop_entrypoint_4(this, this->unk7C_12 ? (f32 *)this->actorData : this->position, 1, &D_80800230_chstatictorch);
}

s32 func_80800180_chstatictorch(Actor *this, s32 arg1, s32 arg2) {
    if (arg1 == 0x95) {
        _suflamefx_entrypoint_0(this, 1, 0xF, 0x9EB);
        _suflamefx_entrypoint_7(actor_getAdditionalMem(this, 1), this->position, 0.4f, 0.5f, 11.0f, 3, 0.95f);
    } else {
        return 0;
    }
    return 1;
}

extern ActorData D_80800248_chstatictorch;
ActorData* chstatictorch_entrypoint_0()
{
    return &D_80800248_chstatictorch;
}
