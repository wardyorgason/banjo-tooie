#include "common.h"

#include "ch/doormake.h"
#include "core2/1EB3750.h"
#include "core2/1ED4E30.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"

void _chdoormake_entrypoint_9(Actor *, s32, s32, s32);

void func_80800000_chplatuegrill(Actor *this) {
    _chdoormake_entrypoint_3(this, this->rotation[1], 90.0f, func_80103EF4(this) * 1.1f, 1, 0x3EA);
    _chdoormake_entrypoint_5(this, 2.0f);
    _chdoormake_entrypoint_6(this, 0x40800000);
    _chdoormake_entrypoint_8(this, 2);
    _chdoormake_entrypoint_9(this, 0, 0x10, 0x10);
}

extern ActorData D_808001D0_chplatuegrill;
ActorData* chplatuegrill_entrypoint_0()
{
    return &D_808001D0_chplatuegrill;
}
void func_808000A0_chplatuegrill(Actor *this) {
    if (flag_getValue(0x3EA)) {
        this->unk58 = 0.0f;
        func_80102424(this, 2);
    }
}

void func_808000DC_chplatuegrill(Actor *this) {
    switch (this->unk70_10) {
        case 3:
            if (func_80101DDC(this)) {
                func_80102424(this, 2);
                event_sendToActorsOfType(0x518, 7, 0);
            }
            break;
        case 2:
            func_80103110(this, 0);
            break;
    }
}

s32 func_80800148_chplatuegrill(Actor *this, s32 arg1, s32 arg2) {
    if (arg1 == 0x40) {
        if (this->unk70_10 == 1) {
            func_80103110(this, 1);
            func_80102424(this, 3);
            func_800FC660(0xE);
        }
        return 1;
    }
    return 0;
}

extern ActorData D_80800238_chplatuegrill;
ActorData* chplatuegrill_entrypoint_1()
{
    return &D_80800238_chplatuegrill;
}
