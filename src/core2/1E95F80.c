#include "common.h"
#include "core2/1ECBCC0.h"
#include "core1/heap.h"

typedef struct {
    u8 pad0[0xD];
    u8 unkD;
    u8 padE[0x2];
    u8 unk10;
} Bcc58;

extern Bcc58 D_801282E0;
extern u8 D_801282ED;
extern MtxF D_801282F4;
extern u8 D_80128338;

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E95F80/func_800BC690.s")

typedef struct {
    u8* unk0;
    u8* unk4;
    u8 pad8[0x4];
    u8 unkC;
    u8 unkD;
} Bcc8A0;

#define REG8A0 ((Bcc8A0*)&D_801282E0)

void func_800BC8A0(void) {
    if (REG8A0->unkD == 0) {
        return;
    }
    heap_free(REG8A0->unk0);
    heap_free(REG8A0->unk4);
    REG8A0->unk4 = 0;
    REG8A0->unk0 = 0;
    REG8A0->unkD = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E95F80/func_800BC8F8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E95F80/func_800BC948.s")

void func_800BCC28(u8* arg0, s32 arg1) {
    func_800F23D0(&D_801282F4, (s32)arg0, arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E95F80/func_800BCC58.s")
#else
// NONMATCHING: D_801282E0 address rematerialised per load instead of one lui/addiu base in v1
int func_800BCC58(void) {
    Bcc58* p = &D_801282E0;

    return p->unkD && p->unk10;
}
#endif

u8 func_800BCC84(void) {
    return D_801282ED;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E95F80/func_800BCC90.s")
#else
// NONMATCHING: ori/addiu order before the two stores swapped
void func_800BCC90(GraphicsBuffers* arg0) {
    Gfx* temp_v1;

    temp_v1 = arg0->gfx;
    arg0->gfx++;
    temp_v1->words.w0 = 0xDA380005;
    temp_v1->words.w1 = (u32)(&D_80128338 - 0x80000000);
}
#endif
