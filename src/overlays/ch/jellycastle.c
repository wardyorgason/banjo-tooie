#include "common.h"

#include "pl/su.h"
#include "core2/1E9A960.h"
#include "core2/1EB2840.h"

void func_80800000_chjellycastle(Actor *arg0)
{
    s32 sp24;

    sp24 = _plsu_entrypoint_3(arg0->unk0);
    if (!sp24 && timer_reachedZero_dupe(&arg0->unk58) && !arg0->unk64_20) {
        func_800C3F48(0x599C5699);
        arg0->unk58 = 0.5f;
    }
    arg0->unk64_20 = !sp24;
}

extern ActorData D_808000A0_chjellycastle;
ActorData* chjellycastle_entrypoint_0()
{
    return &D_808000A0_chjellycastle;
}
