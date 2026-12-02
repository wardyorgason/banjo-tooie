#include "common.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE27C0.h"

extern ActorData D_808000F8_chdiggerfly;
ActorData* chdiggerfly_entrypoint_0()
{
    return &D_808000F8_chdiggerfly;
}
extern ActorData D_80800140_chdiggerfly;
ActorData* chdiggerfly_entrypoint_1()
{
    return &D_80800140_chdiggerfly;
}

void _sucoasterfly_entrypoint_1(Actor *, s32);

void func_80800018_chdiggerfly(Actor *arg0) {
    _sucoasterfly_entrypoint_1(arg0, 0);
    func_80102FDC(arg0, arg0->scale * 0.75f);
    func_8010A3E8(arg0, 0.75f);
}
