#include "common.h"
#include "core2/1ECBCC0.h"
#include "core1/heap.h"

typedef struct {
    /* 0x00 */ void* unk0;
    /* 0x04 */ void* unk4;
    /* 0x08 */ void* unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ f32 mtx[3][4];
    /* 0x44 */ u8 pad44[0xC];
    /* 0x50 */ f32 unk50;
} Bcc58;

typedef struct {
    /* 0x00 */ s16 map;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ f32 pos[3];
    /* 0x14 */ f32 dir[3];
} DbgEntry;

extern DbgEntry D_8011A760[];
extern DbgEntry D_8011A7C0;

extern Bcc58 D_801282E0;

typedef struct {
    u8* unk0;
    u8* unk4;
    u8 pad8[0x4];
    u8 unkC;
    u8 unkD;
} Bcc8A0;
extern u8 D_801282ED;
extern MtxF D_801282F4;
extern u8 D_80128338;

void func_800E42E4(s32 arg0);
void func_800B5680(s32 arg0);
void func_800E7FF8(Gfx** gfx, u32 geometry_mode);
void func_800E46E0(Gfx** gfx, void* addr);
f32* func_800E42A8(void);
s32 func_800CAA24(f32*, f32*, f32*);
void func_800B21CC(s16*, f32*, f32*);
void func_800DF440(s32);
void func_800DF830(s32);
void func_800DF410(s32);
void* func_800DE498(GraphicsBuffers*, f32*, f32*, f32, f32*, s32);

extern f32 D_80128324;
extern f32 D_80128378[];
extern f32 D_80128384[];
extern f32 D_80128390[];
extern f32 D_8012839C[];

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E95F80/func_800BC690.s")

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

void func_800BC8F8(u32* arg0) {
    if (D_801282E0.unkD) {
        D_801282E0.unk8 = (void*)*arg0;
        *arg0 = ((u32*)&D_801282E0)[D_801282E0.unkC];
        func_800E42E4(1);
    }
}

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
