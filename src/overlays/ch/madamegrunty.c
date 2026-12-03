#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1EDB4D0.h"

s32 func_80800898_chmadamegrunty(f32, f32, f32);
void func_8080082C_chmadamegrunty(Actor*, s32);
void func_80800460_chmadamegrunty(Actor*);
void func_80800784_chmadamegrunty(Actor*, s16, s16);

extern ActorData D_80800B50_chmadamegrunty;
ActorData* chmadamegrunty_entrypoint_0()
{
    return &D_80800B50_chmadamegrunty;
}
extern ActorData D_80800B98_chmadamegrunty;
ActorData* chmadamegrunty_entrypoint_1()
{
    return &D_80800B98_chmadamegrunty;
}
void func_80800018_chmadamegrunty(Actor* arg0)
{
    if (flag_getValue(0xA02) != 0)
    {
        func_80101FDC(arg0, 7);
        arg0->unk58 = 20.0f;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_8080005C_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_80800198_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_80800200_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_808002BC_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_808003B0_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_80800460_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_80800564_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_80800670_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_80800784_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_8080082C_chmadamegrunty.s")

s32 func_80800898_chmadamegrunty(f32 arg0, f32 arg1, f32 arg2)
{
    if ((arg0 <= arg2) && (arg2 < arg1)) {
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_808008D4_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_808009AC_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_80800A30_chmadamegrunty.s")
