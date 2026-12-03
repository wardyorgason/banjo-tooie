#include "common.h"

s32 _gcnewoption_entrypoint_32();
s32 func_800903D0(f32 *);
s32 func_8080015C_chsilo(Actor *, s32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_80800000_chsilo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_80800104_chsilo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_8080015C_chsilo.s")

s32 func_808001A8_chsilo(Actor *arg0) {
    s32 count;
    s32 i;

    count = 0;
    for (i = 1; i < 8; i++) {
        if (func_8080015C_chsilo(arg0, i) != 0) {
            count++;
        }
    }
    return count;
}

void func_80800210_chsilo(s32 arg0, void *arg1) {
    _gcnewoption_entrypoint_32(arg1, 0x6F);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_80800238_chsilo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_808002E8_chsilo.s")

void func_80800378_chsilo(Actor *arg0) {
    func_800903D0((f32 *)((u8 *)arg0 + 0x18));
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_80800398_chsilo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_80800420_chsilo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_808004C0_chsilo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_8080087C_chsilo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_808009E8_chsilo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_80800A40_chsilo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_80800B80_chsilo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_80801080_chsilo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_808011C8_chsilo.s")

extern ActorData D_80801384_chsilo;
ActorData* chsilo_entrypoint_0()
{
    return &D_80801384_chsilo;
}
