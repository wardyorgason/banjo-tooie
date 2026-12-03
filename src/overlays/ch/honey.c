#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800000_chhoney.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_808000C4_chhoney.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800244_chhoney.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800328_chhoney.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_8080046C_chhoney.s")

extern s32 D_80127194;
void func_8010DCB4(s32);

void func_80800634_chhoney(Actor *arg0)
{
    D_80127194 -= 1;
    if (arg0->unk64_19 != 0)
    {
        func_8010DCB4(arg0->unk64_20 ? 2 : 3);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800688_chhoney.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800754_chhoney.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800870_chhoney.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_808008F8_chhoney.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_808009BC_chhoney.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800A5C_chhoney.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800EB0_chhoney.s")

extern ActorData D_80801048_chhoney;
ActorData* chhoney_entrypoint_0()
{
    return &D_80801048_chhoney;
}
extern ActorData D_80801090_chhoney;
ActorData* chhoney_entrypoint_1()
{
    return &D_80801090_chhoney;
}
extern ActorData D_808010D8_chhoney;
ActorData* chhoney_entrypoint_2()
{
    return &D_808010D8_chhoney;
}
