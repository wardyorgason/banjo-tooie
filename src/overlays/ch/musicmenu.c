#include "common.h"
#include "gc/newoption.h"

void func_80800714_chmusicmenu(Actor* arg0);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_80800000_chmusicmenu.s")

s32 func_808000B4_chmusicmenu(s32 arg0)
{
    if (arg0 < 9) {
        return arg0 + 0x1851;
    }
    return arg0 + 0x1860;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_808000D0_chmusicmenu.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_8080021C_chmusicmenu.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_80800400_chmusicmenu.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_80800560_chmusicmenu.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_80800610_chmusicmenu.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_80800714_chmusicmenu.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_8080079C_chmusicmenu.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_80800930_chmusicmenu.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_80800CBC_chmusicmenu.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_80800DA4_chmusicmenu.s")

void func_80800F50_chmusicmenu(Actor* arg0)
{
    func_80800714_chmusicmenu(arg0);
    if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 1 || ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 2) {
        _gcnewoption_entrypoint_6((OptionState*)arg0, 1);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_80800F98_chmusicmenu.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_80801040_chmusicmenu.s")

extern ActorData D_8080157C_chmusicmenu;
ActorData* chmusicmenu_entrypoint_0()
{
    return &D_8080157C_chmusicmenu;
}
extern ActorData D_808015C4_chmusicmenu;
ActorData* chmusicmenu_entrypoint_1()
{
    return &D_808015C4_chmusicmenu;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_808010C4_chmusicmenu.s")

extern ActorData D_8080160C_chmusicmenu;
ActorData* chmusicmenu_entrypoint_2()
{
    return &D_8080160C_chmusicmenu;
}
