#include "common.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE27C0.h"

typedef struct {
    u8 pad0[0x78];
    u32 pad78_6 : 26;
    u32 unk78_5 : 1;
    u32 pad78_0 : 5;
} ChWarriorBaddyLocal;

s32 _sucoaster_entrypoint_0(Actor *, s32);
void _sucoaster_entrypoint_10(Actor *, s32);

extern ActorData D_80800128_chwarriorbaddy;
ActorData* chwarriorbaddy_entrypoint_0()
{
    return &D_80800128_chwarriorbaddy;
}
void func_8080000C_chwarriorbaddy(Actor *arg0) {
    if (_sucoaster_entrypoint_0(arg0, 0)) {
        func_80102FDC(arg0, arg0->scale * 1.5f);
        func_8010A3E8(arg0, 0.4f);
        if (!((ChWarriorBaddyLocal *)arg0)->unk78_5) {
            _sucoaster_entrypoint_10(arg0, 2);
        }
    }
}
