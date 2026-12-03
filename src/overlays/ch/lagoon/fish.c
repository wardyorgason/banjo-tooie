#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/fish/func_80800000_chlagoonfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/fish/func_808001A0_chlagoonfish.s")

extern u32* func_80100074(Actor*, u32, u32);

void func_80800240_chlagoonfish(arg0) Actor* arg0;
{
    func_80100074(arg0, 0, 0);
}

void func_80800264_chlagoonfish()
{
    func_80800240_chlagoonfish();
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/fish/func_80800284_chlagoonfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/fish/func_808002F8_chlagoonfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/fish/func_8080038C_chlagoonfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/fish/func_80800908_chlagoonfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/fish/func_808009FC_chlagoonfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/fish/func_80800A44_chlagoonfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/fish/func_80800AE0_chlagoonfish.s")

extern ActorData D_80800B70_chlagoonfish;
ActorData* chlagoonfish_entrypoint_0()
{
    return &D_80800B70_chlagoonfish;
}
