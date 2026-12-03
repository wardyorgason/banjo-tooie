#include "common.h"
#include "core2/1E93440.h"
#include "core2/1ED8C80.h"
#include "su/baddierouteDll.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/drums/func_80800000_chfactorydrums.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/drums/func_80800130_chfactorydrums.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/drums/func_808002B8_chfactorydrums.s")

void func_808003A8_chfactorydrums(Actor *arg0)
{
    _subaddierouteDll_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 0), (f32 *)((u8 *)arg0 + 4));
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/drums/func_808003DC_chfactorydrums.s")

extern s32 D_808011CC_chfactorydrums;
extern s32 D_80801208_chfactorydrums;

void chfactorydrums_entrypoint_0(Actor *arg0, f32 *arg1)
{
    func_800BBCB8(arg1, 0, 1.0f, 1, &D_808011CC_chfactorydrums);
}

void chfactorydrums_entrypoint_1(Actor *arg0, f32 *arg1)
{
    func_800BBCB8(arg1, 0, 1.0f, 1, &D_80801208_chfactorydrums);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/drums/func_80800CD0_chfactorydrums.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/drums/func_80800D90_chfactorydrums.s")

extern ActorData D_8080125C_chfactorydrums;
ActorData* chfactorydrums_entrypoint_2()
{
    return &D_8080125C_chfactorydrums;
}
