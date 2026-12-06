#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1EB2840.h"
#include "core2/1ECA640.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"

void func_80800000_chquizexitdoor(Actor* arg0)
{
    switch (arg0->unk70_10) {
    case 1:
        func_80103110(arg0, 0);
        break;
    case 2:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            flag_setValueTrue(0x440);
            actor_mark_delete(arg0);
        }
        *(u8*)((u8*)arg0 + 0x9B) = (u32)ml_map_f(arg0->unk58, 2.0f, 0.0f, 255.0f, 0.0f);
        break;
    }
}

void func_80800124_chquizexitdoor(s32 arg0) 
{
}
s32 func_8080012C_chquizexitdoor(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 7) {
        arg0->unk58 = 2.0f;
        func_80101FDC(arg0, 2);
        func_80103110(arg0, 1);
        return 1;
    }
    return 0;
}

extern ActorData D_80800190_chquizexitdoor;
ActorData* chquizexitdoor_entrypoint_0()
{
    return &D_80800190_chquizexitdoor;
}
