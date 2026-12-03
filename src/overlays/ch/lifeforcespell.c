#include "common.h"
#include "core2/1ED8C80.h"

extern ActorData D_80800460_chlifeforcespell;
void _sumumbofx_entrypoint_9(void *, s32);
void _sumumbofx_entrypoint_8(void *, s32);
ActorData* chlifeforcespell_entrypoint_0()
{
    return &D_80800460_chlifeforcespell;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lifeforcespell/func_8080000C_chlifeforcespell.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lifeforcespell/func_808000C8_chlifeforcespell.s")

void func_8080028C_chlifeforcespell(Actor *arg0, s32 arg1)
{
    _sumumbofx_entrypoint_9(actor_getAdditionalMem(arg0, 1), arg1);
    _sumumbofx_entrypoint_8(actor_getAdditionalMem(arg0, 1), arg1);
}

Actor *func_80108528(s32, f32[3], s32, Actor **);
Unk80132ED0 *chlifeforcespell_entrypoint_1(Actor **arg0, f32 *arg1, s32 arg2, f32 arg3, s32 arg4)
{
    Actor *temp_v0;

    temp_v0 = func_80108528(0x45C, arg1, 0, arg0);
    *(f32 *)&temp_v0->actorData[3] = (f32)arg2;
    temp_v0->unk6C_0 = arg4;
    *(f32 *)&temp_v0->actorData[4] = arg3;
    temp_v0->unk58 = 1.85f;
    temp_v0->unk3C = (*arg0)->unk0;
    return temp_v0->unk0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lifeforcespell/chlifeforcespell_entrypoint_2.s")
