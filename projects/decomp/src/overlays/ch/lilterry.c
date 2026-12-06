#include "common.h"

extern ActorData D_808000C8_chlilterry;
ActorData* chlilterry_entrypoint_0()
{
    return &D_808000C8_chlilterry;
}
void _sucoasterfly_entrypoint_1(Actor *, s32);
void func_8010A3E8(Actor *, f32);

void func_8080000C_chlilterry(Actor *arg0)
{
    _sucoasterfly_entrypoint_1(arg0, 0);
    func_8010A3E8(arg0, 0.5f);
}
