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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lifeforcespell/chlifeforcespell_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lifeforcespell/chlifeforcespell_entrypoint_2.s")
