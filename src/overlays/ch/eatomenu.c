#include "common.h"
#include "core2/1ED8C80.h"
#include "gc/newoption.h"
#include "ca/pod.h"

void func_80101870(Actor*, void*);

extern ActorData D_8080089C_chcheatomenu;
ActorData* chcheatomenu_entrypoint_0()
{
    return &D_8080089C_chcheatomenu;
}
void func_8080000C_chcheatomenu(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eatomenu/func_80800014_chcheatomenu.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eatomenu/func_808000D4_chcheatomenu.s")

void func_80800150_chcheatomenu(Actor *arg0, void *arg1) {
    if (arg0->unk70_10 == 4) {
        _gcnewoption_entrypoint_1(actor_getAdditionalMem(arg0, 0), arg1);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eatomenu/func_80800194_chcheatomenu.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eatomenu/func_80800364_chcheatomenu.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eatomenu/func_80800428_chcheatomenu.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eatomenu/func_8080052C_chcheatomenu.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eatomenu/func_8080058C_chcheatomenu.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eatomenu/func_80800668_chcheatomenu.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eatomenu/func_80800720_chcheatomenu.s")

void func_808007B8_chcheatomenu(Actor *arg0) {
    if (arg0->unk6C_0) {
        _capod_entrypoint_3(0);
        arg0->unk6C_0 = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eatomenu/func_80800800_chcheatomenu.s")
