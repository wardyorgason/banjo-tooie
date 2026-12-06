#include "common.h"

#include "ch/doormake.h"

void func_80800000_chlavaslab(Actor *arg0)
{
    if (_chdoormake_entrypoint_3(arg0, arg0->rotation[1] + 90.0f, 0.0f, arg0->scale * 430.0f, 0, 0x38F)) {
        if (arg0->unk74_7 == 0x33) {
            _chdoormake_entrypoint_6(arg0, 6.0f);
        }
        _chdoormake_entrypoint_8(arg0, 10);
    }
}

extern ActorData D_808000A0_chlavaslab;
ActorData* chlavaslab_entrypoint_0()
{
    return &D_808000A0_chlavaslab;
}
