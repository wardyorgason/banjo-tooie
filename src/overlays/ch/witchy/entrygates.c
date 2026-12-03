#include "ch/witchyentrygates.h"

extern ActorData D_808001F0_chwitchyentrygates;

void func_80800000_chwitchyentrygates(Actor* arg0)
{
    f32 var_f0;
    s32 var_a3;
    if (_sujiggy_entrypoint_20(2U) != 0)
    {
        flag_setValueTrue(FLAG_394_PROGRESS_OPENED_WORLD_WW);
    }
    if ((cheat_isActive(0xB) != 0) && (_glcutDll_entrypoint_19(0x7CU) == 0))
    {
        var_a3 = -1;
        func_80101FDC(arg0, 4);
    }
    else
    {
        var_a3 = 0x394;
    }
    if (arg0->unk74_7 == 0x33)
    {
        var_f0 = 75.0f;
    }
    else
    {
        var_f0 = -75.0f;
    }
    _chdoormake_entrypoint_0(arg0, var_f0, 0, var_a3);
    _chdoormake_entrypoint_5(arg0, 0.0f);
}

extern void func_800C3F48(u32);
extern s32 timer_reachedZero_dupe(f32 *);
void _chdoor_entrypoint_0(Actor *);

void func_808000B8_chwitchyentrygates(Actor *arg0) {
    if (arg0->unk70_10 == 3) {
        if (!arg0->unk64_20) {
            func_800C3F48(0x66509D6D);
            *(f32 *)&arg0->actorData[7] = 1.5f;
            arg0->unk64_20 = 1;
        } else if (timer_reachedZero_dupe((f32 *)&arg0->actorData[7])) {
            func_800C3F48(0x66509CA1);
            *(f32 *)&arg0->actorData[7] = 1.0f;
        }
    }
    _chdoor_entrypoint_0(arg0);
}

void func_80103140(Actor *, u32, u16);
void _chdoor_entrypoint_1(Actor *, s32, s32);

void func_80800168_chwitchyentrygates(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x95) {
        func_80103140(arg0, (u16)((arg0->unk74_7 == 0x33) ? 0x96C : 0x96D), arg0->unk0->unk16);
    }
    _chdoor_entrypoint_1(arg0, arg1, arg2);
}

ActorData* chwitchyentrygates_entrypoint_0(void) {
    return &D_808001F0_chwitchyentrygates;
}
