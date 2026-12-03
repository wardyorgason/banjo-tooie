#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/chbounce_entrypoint_0.s")

void chbounce_entrypoint_1(void) {
}

typedef struct {
    u8 pad[0x1C];
    f32 unk1C;
    f32 unk20;
    f32 unk24;
} chbounce_local;

extern chbounce_local D_8012716C;

void chbounce_entrypoint_2(f32 arg0) {
    D_8012716C.unk1C = arg0;
}

void chbounce_entrypoint_3(f32 arg0) {
    D_8012716C.unk24 = arg0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/chbounce_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/func_80800078_chbounce.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/func_80800190_chbounce.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/chbounce_entrypoint_5.s")

extern void func_80800190_chbounce(s32, f32*, s32);

void chbounce_entrypoint_6(s32 arg0, f32* arg1) {
    func_80800190_chbounce(arg0, arg1, 0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/chbounce_entrypoint_7.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/func_808007B8_chbounce.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/chbounce_entrypoint_8.s")

void* chbounce_entrypoint_9(Actor* arg0) {
    return (u8*)actor_getAdditionalMem(arg0, 2) + 0xC;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/chbounce_entrypoint_10.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/func_80800F74_chbounce.s")
