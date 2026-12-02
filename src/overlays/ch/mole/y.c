#include "common.h"
#include "su/expression.h"
#include "core2/1ED8C80.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mole/y/func_80800000_chmoley.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mole/y/func_808000AC_chmoley.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mole/y/func_80800190_chmoley.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mole/y/func_80800274_chmoley.s")

void func_8080088C_chmoley(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
extern void* actor_getAdditionalMem(Actor*, u32);

void func_808008C0_chmoley(Actor* arg0)
{
    arg0->scale = 0.5f;
    _suexpression_entrypoint_7(arg0, 1, 0x6F);
    _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 0.0f, 0.0f);
}


extern void _chmoley_entrypoint_0(Actor*, s32);
void chmoley_entrypoint_0(Actor* arg0, s32 arg1)
{
    arg0->unk79_4 = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mole/y/chmoley_entrypoint_1.s")

extern ActorData D_80800C10_chmoley;
ActorData* chmoley_entrypoint_2()
{
    return &D_80800C10_chmoley;
}
