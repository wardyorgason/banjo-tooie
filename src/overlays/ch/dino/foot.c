#include "common.h"
#include "su/baddiefade.h"

void func_80101870(Actor*, void*);

extern ActorData D_80800818_chdinofoot;
ActorData* chdinofoot_entrypoint_0()
{
    return &D_80800818_chdinofoot;
}
s32 _glcutDll_entrypoint_20();
void func_80102424(Actor*, s32);
void func_80102FDC(Actor*, f32);

void func_8080000C_chdinofoot(Actor* arg0)
{
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 5);
        arg0->unk58 = 1.4f;
    }
    _subaddiefade_entrypoint_12(arg0, 0x60, 0x80, 0x60);
    func_80102FDC(arg0, arg0->scale * 4.0f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/foot/func_80800084_chdinofoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/foot/func_808002A8_chdinofoot.s")

void func_80800310_chdinofoot(Actor* arg0, s32 arg1)
{
    s32 v = _subaddiefade_entrypoint_0(arg0);

    _subaddiefade_entrypoint_1(arg0, 0xFF);
    func_80101870(arg0, arg1);
    _subaddiefade_entrypoint_1(arg0, v);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/foot/func_8080035C_chdinofoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/foot/func_80800408_chdinofoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/foot/func_80800480_chdinofoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/foot/func_8080055C_chdinofoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/foot/func_808005C4_chdinofoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/foot/func_808006BC_chdinofoot.s")
