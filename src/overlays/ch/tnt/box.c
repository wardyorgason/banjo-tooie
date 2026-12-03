#include "common.h"

extern ActorData D_80800988_chtntbox;
ActorData* chtntbox_entrypoint_0()
{
    return &D_80800988_chtntbox;
}
extern ActorData D_808009D0_chtntbox;
ActorData* chtntbox_entrypoint_1()
{
    return &D_808009D0_chtntbox;
}
void func_80800018_chtntbox(Actor *arg0)
{
    arg0->unk7C = arg0->unk74_7 * 10 + 800;
    arg0->unk94_16 = 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/box/func_80800044_chtntbox.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/box/func_8080015C_chtntbox.s")

void func_8080015C_chtntbox(Actor *, s32);
void func_808004F8_chtntbox(Actor *);

s32 func_808002FC_chtntbox(Actor *arg0, s32 arg1, f32 arg2)
{
    switch (arg1) {
    case 0x40:
        func_8080015C_chtntbox(arg0, *(s32 *)&arg2);
        break;
    case 0x3D:
        func_808004F8_chtntbox(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/box/func_80800358_chtntbox.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/box/func_808003F0_chtntbox.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/box/func_808004F8_chtntbox.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/box/func_80800624_chtntbox.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/box/func_808007B0_chtntbox.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/box/func_80800824_chtntbox.s")
