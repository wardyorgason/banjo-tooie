#include "common.h"

typedef struct {
    u8 pad[0x1C];
    f32 unk1C;
    f32 unk20;
    f32 unk24;
} chbounce_local;

extern chbounce_local D_8012716C;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/chbounce_entrypoint_0.s")
#else
// NONMATCHING: original folds +0x1C into the addiu (base = D_8012716C+0x1C, stores at 0/4/8) and
// materialises 0.0f twice; ours keeps the base at D_8012716C (addiu 0, stores at 0x1C/0x20/0x24) and CSEs 0.0f
void chbounce_entrypoint_0(void) {
    D_8012716C.unk1C = 0.0f;
    D_8012716C.unk20 = 1.0f;
    D_8012716C.unk24 = 0.0f;
}
#endif

void chbounce_entrypoint_1(void) {
}

void chbounce_entrypoint_2(f32 arg0) {
    D_8012716C.unk1C = arg0;
}

void chbounce_entrypoint_3(f32 arg0) {
    D_8012716C.unk24 = arg0;
}

extern void ml_vec3i_to_vec3f(f32 dst[3], s32 src[3]);
extern void chbounce_entrypoint_6(s32, f32*);

void chbounce_entrypoint_4(s32 arg0, s32* arg1) {
    f32 sp1C[3];

    ml_vec3i_to_vec3f(sp1C, arg1);
    chbounce_entrypoint_6(arg0, sp1C);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/func_80800078_chbounce.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/func_80800190_chbounce.s")

extern void func_80800190_chbounce(s32, f32*, s32);
extern f32 D_80801000_chbounce[][9];

void chbounce_entrypoint_5(s32 arg0, s32 arg1) {
    D_80801000_chbounce[arg0][0] = *(f32*)(arg1 + 0x48);
    func_80800190_chbounce(arg0, (f32*)(arg1 + 4), arg1);
}

void chbounce_entrypoint_6(s32 arg0, f32* arg1) {
    func_80800190_chbounce(arg0, arg1, 0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/chbounce_entrypoint_7.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/func_808007B8_chbounce.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/chbounce_entrypoint_8.s")

void* chbounce_entrypoint_9(Actor* arg0) {
    return (u8*)actor_getAdditionalMem(arg0, 2) + 0xC;
}

typedef struct {
    u8 pad[0x24];
    u32 unk24;
} chbounce_mem;

s32 chbounce_entrypoint_10(Actor* arg0) {
    return ((chbounce_mem*)actor_getAdditionalMem(arg0, 2))->unk24 >> 31 == 0;
}

extern void func_80100074(Actor*, s32, s32);

void func_80800F74_chbounce(Actor* arg0) {
    *(u8*)((u8*)arg0 + 0x7B) &= 0xFFF7;
    func_80100074(arg0, 2, 0);
}
