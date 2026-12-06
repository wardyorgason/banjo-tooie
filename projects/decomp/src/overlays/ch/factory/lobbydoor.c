#include "common.h"
#include "ch/doormake.h"
#include "ch/mrtannoy.h"
#include "su/baddiedialog.h"
#include "core2/1E78170.h"
#include "core2/1EA9160.h"
#include "core2/1EC3810.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"

extern ActorData D_80800160_chfactorylobbydoor;
ActorData* chfactorylobbydoor_entrypoint_0()
{
    return &D_80800160_chfactorylobbydoor;
}
void func_8080000C_chfactorylobbydoor(Actor *arg0) {
    if (func_800EA090() == 1) {
        if (!collectable_isSpawned(0x35, 1) || func_8009E958() != 1) {
            func_80101FDC(arg0, 1);
        }
    }
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 200.0f, 8, -1)) {
        _chdoormake_entrypoint_5(arg0, 1.5f);
        _chdoormake_entrypoint_8(arg0, 5);
    }
}

void func_808000D0_chfactorylobbydoor();

void func_808000A8_chfactorylobbydoor(s32 arg0)
{
    func_808000D0_chfactorylobbydoor();
    _chdoor_entrypoint_0(arg0);
}
extern s32 D_808001A8_chfactorylobbydoor;

void func_808000D0_chfactorylobbydoor(Actor *arg0) {
    if (_subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, &D_808001A8_chfactorylobbydoor)) {
        _chmrtannoy_entrypoint_0();
    }
}

s32 _chdoor_entrypoint_1(Actor *, s32, s32);

s32 func_80800108_chfactorylobbydoor(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x2E) {
        if (*(s16 *)&arg2 == 0x1370) {
            event_sendToActor(arg0, 7, 0);
        }
        return 1;
    }
    return _chdoor_entrypoint_1(arg0, arg1, arg2);
}
