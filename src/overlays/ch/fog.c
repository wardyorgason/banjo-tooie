#include "common.h"

void func_800CF494();
void _subaddiefade_entrypoint_3(Actor*);

void func_80800000_chfog(Actor *arg0)
{
    func_800CF494();
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fog/func_80800020_chfog.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fog/func_80800174_chfog.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fog/func_8080032C_chfog.s")

s32 func_808009F0_chfog(Actor *arg0, s32 arg1, f32 arg2)
{
    switch (arg1) {
    case 0x4F:
        _subaddiefade_entrypoint_3(arg0);
        func_800CF494();
        break;
    default:
        return 0;
    }
    return 1;
}

extern ActorData D_80800A90_chfog;
ActorData* chfog_entrypoint_0()
{
    return &D_80800A90_chfog;
}
