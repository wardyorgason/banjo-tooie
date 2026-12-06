#include "common.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE27C0.h"

void _sucoaster_entrypoint_0(Actor *, s32);

extern ActorData D_808000F8_chlagoonpirate;
ActorData* chlagoonpirate_entrypoint_0()
{
    return &D_808000F8_chlagoonpirate;
}
void func_8080000C_chlagoonpirate(Actor *self) {
    _sucoaster_entrypoint_0(self, 0);
    func_80102FDC(self, self->scale * 1.5f);
    func_8010A3E8(self, 0.8f);
}
