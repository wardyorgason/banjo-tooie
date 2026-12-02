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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/stationdoors/func_80800054_chfactorystationdoors.s")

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
