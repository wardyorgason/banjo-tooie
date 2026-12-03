#include "common.h"

#include "core1/1E29B60.h"
#include "core2/1E93440.h"

extern s32 D_808009C0_chpowerhut;

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/chpowerhut_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/chpowerhut_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/chpowerhut_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/chpowerhut_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/func_80800400_chpowerhut.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/func_8080047C_chpowerhut.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/func_808005F4_chpowerhut.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/func_80800698_chpowerhut.s")

void func_80800870_chpowerhut(s32 *arg0) {
    f32 *p;

    if (func_8001210C(3) == 0) {
        p = (f32 *)(arg0 + 6);
        func_800BBCB8(p, p, 1.0f, 2, &D_808009C0_chpowerhut);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/chpowerhut_entrypoint_4.s")
