#include "common.h"


extern ActorData D_80800070_chjiggybeam;
ActorData* chjiggybeam_entrypoint_0()
{
    return &D_80800070_chjiggybeam;
}
void func_8080000C_chjiggybeam(Actor* arg0) {
    *(f32*)&arg0->actorData[0] = 1.0f;
}

void func_8080001C_chjiggybeam(void) {
}

void func_80800024_chjiggybeam(Actor* arg0, void* arg1) {
    Vec3f sp1C;

    func_800E3A58(&sp1C);
    func_80101870(arg0, arg1);
}

s32 func_80800058_chjiggybeam(s32 arg0, u32 arg1, u32 arg2) {
    return 0;
}
