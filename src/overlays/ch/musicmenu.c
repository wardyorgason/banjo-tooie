#include "common.h"
#include "gc/newoption.h"
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
#include "core2/1EC4CC0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED68A0.h"
#include "core2/1ED8C80.h"

void func_80800714_chmusicmenu(Actor* arg0);
void func_800FE8AC(void);
void func_80101870(Actor*, void*);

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

void func_80800714_chmusicmenu(Actor* arg0)
{
    if (arg0->unk64_20) {
        func_800FECB8(5);
        *(u8*)((u8*)arg0 + 0x65) &= 0xFFEF;
        func_800FE8AC();
        func_800FCAE0(((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7, 0, 0x14D);
        func_800FCA90(((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7);
        *(u16*)((u8*)arg0 + 0x76) &= 0x7F;
        flag_setValueFalse(0);
    }
}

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_80800F98_chmusicmenu.s")
#else
// NONMATCHING: register numbers only (lhu/srl pair lands in v0/t7 vs t7/t8)
void func_80800F98_chmusicmenu(Actor* arg0, GraphicsBuffers* arg1)
{
    s32 state;
    OptionState* tmp;

    if (func_800EB854() == 0) {
        state = ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10);
        if (state < 6) {
            func_800DF744(1, 0);
            func_800DF744(2, 1);
        } else {
            func_800DF744(1, 1);
            func_800DF744(2, 0);
        }
        func_80101870(arg0, arg1);
    } else {
        tmp = actor_getAdditionalMem(arg0, 1);
        if (tmp != NULL) {
            _gcnewoption_entrypoint_1(tmp, arg1);
        }
    }
}
#endif

void func_8080079C_chmusicmenu(Actor* arg0, void* arg1, s32 arg2, s32 arg3);
void func_80800930_chmusicmenu(Actor* arg0, s32 arg1);
void* func_80101080(void);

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
