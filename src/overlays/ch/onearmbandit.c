#include "common.h"
#include "core2/1E93440.h"

extern ActorData D_808012BC_chonearmbandit;
ActorData* chonearmbandit_entrypoint_0()
{
    return &D_808012BC_chonearmbandit;
}
extern ActorData D_80801304_chonearmbandit;
ActorData* chonearmbandit_entrypoint_1()
{
    return &D_80801304_chonearmbandit;
}
extern void func_80800040_chonearmbandit(Actor*);

void func_80800018_chonearmbandit(Actor* arg0) {
    *(f32 *)((u8 *)arg0 + 0x24) = 400.0f;
    func_80800040_chonearmbandit(arg0);
}

extern void* actor_getAdditionalMem(Actor*, u32);
extern void _subaddierouteDll_entrypoint_3(Actor*, void*, f32*);
extern void _subaddierouteDll_entrypoint_1(Actor*);

void func_80800040_chonearmbandit(Actor* arg0) {
    void* mem;

    mem = actor_getAdditionalMem(arg0, 1);
    _subaddierouteDll_entrypoint_3(arg0, mem, arg0->position);
    _subaddierouteDll_entrypoint_1(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_8080007C_chonearmbandit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_80800520_chonearmbandit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_8080063C_chonearmbandit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_80800680_chonearmbandit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_808006F8_chonearmbandit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_80800740_chonearmbandit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_808008E0_chonearmbandit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_80800A14_chonearmbandit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_80800AB8_chonearmbandit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_80800D00_chonearmbandit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_80800E78_chonearmbandit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_80800EBC_chonearmbandit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_80800F80_chonearmbandit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_80801008_chonearmbandit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_80801040_chonearmbandit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_808010AC_chonearmbandit.s")

extern s32 D_808013E8_chonearmbandit;

void func_80801114_chonearmbandit(Actor* arg0) {
    func_800BBCB8((f32 *)((u8 *)arg0 + 4), NULL, arg0->scale, 1, &D_808013E8_chonearmbandit);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_80801154_chonearmbandit.s")
