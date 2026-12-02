#include "common.h"
#include "core2/1EA1DA0.h"
#include "core2/1EB3750.h"

#define JRINNLIGHT_LIGHT(a) (*(s32 *)&(a)->unk58)

void func_80800000_chjrinnlight(Actor *arg0)
{
    if (JRINNLIGHT_LIGHT(arg0))
    {
        func_800C8B84(JRINNLIGHT_LIGHT(arg0));
        JRINNLIGHT_LIGHT(arg0) = 0;
    }
}

s32 func_80800038_chjrinnlight(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x95:
        if (flag_getValue(0x3A9))
        {
            JRINNLIGHT_LIGHT(arg0) = func_800C8A98();
            func_800C8CB8(JRINNLIGHT_LIGHT(arg0), arg0->position);
            func_800C8E54(JRINNLIGHT_LIGHT(arg0), 500.0f, 700.0f);
            func_800C8FB0(JRINNLIGHT_LIGHT(arg0), 0xFF, 0xFF, 0xFF);
            func_800C8F64(JRINNLIGHT_LIGHT(arg0), 0xB);
        }
        else
        {
            JRINNLIGHT_LIGHT(arg0) = 0;
        }
        break;
    default:
        return 0;
    }
    return 1;
}

extern ActorData D_808000F0_chjrinnlight;
ActorData* chjrinnlight_entrypoint_0()
{
    return &D_808000F0_chjrinnlight;
}
