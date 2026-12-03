#include "common.h"
#include "core2/1E97EF0.h"
#include "id/wibble.h"
#include "id/world.h"
#include "id/worldmake.h"
#include "gl/id.h"

extern void _chfactorytoxicpools_entrypoint_3();

extern ActorData D_80800940_chfactorytoxicpools;
ActorData* chfactorytoxicpools_entrypoint_0()
{
    return &D_80800940_chfactorytoxicpools;
}
extern ActorData D_80800988_chfactorytoxicpools;
ActorData* chfactorytoxicpools_entrypoint_1()
{
    return &D_80800988_chfactorytoxicpools;
}
extern ActorData D_808009D0_chfactorytoxicpools;
ActorData* chfactorytoxicpools_entrypoint_2()
{
    return &D_808009D0_chfactorytoxicpools;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxicpools/func_80800024_chfactorytoxicpools.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxicpools/func_808000D0_chfactorytoxicpools.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxicpools/func_80800190_chfactorytoxicpools.s")

void func_80800270_chfactorytoxicpools(Actor* arg0)
{
    s16* p;

    p = actor_getAdditionalMem(arg0, 1);
    _idwibble_entrypoint_5(_idworld_entrypoint_4(func_800BEA88(1), 1), p[0]);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxicpools/func_808002B8_chfactorytoxicpools.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxicpools/func_80800338_chfactorytoxicpools.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxicpools/func_808003DC_chfactorytoxicpools.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxicpools/func_808004A4_chfactorytoxicpools.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxicpools/chfactorytoxicpools_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxicpools/func_8080057C_chfactorytoxicpools.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxicpools/func_80800670_chfactorytoxicpools.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxicpools/func_80800898_chfactorytoxicpools.s")
