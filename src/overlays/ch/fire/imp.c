#include "common.h"

extern ActorData D_808001F8_chfireimp;
ActorData* chfireimp_entrypoint_0()
{
    return &D_808001F8_chfireimp;
}
s32 _sucoasterfly_entrypoint_1(Actor *, s32);
f32 *_sucoasterfly_entrypoint_5(Actor *);
void func_8010A3E8(Actor *, f32);

void func_8080000C_chfireimp(Actor *arg0)
{
    if (_sucoasterfly_entrypoint_1(arg0, 4)) {
        *_sucoasterfly_entrypoint_5(arg0) = 3.4f;
    }
    func_8010A3E8(arg0, 0.65f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/imp/func_8080005C_chfireimp.s")
