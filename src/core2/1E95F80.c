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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E95F80/func_800BC690.s")
#else
// NONMATCHING: FP temporaries spilled differently (3 spills vs 2), e->pos pointer not spilled, scheduling/registers, loop end address re-materialised
void ml_vec3f_getNormalized(f32*, f32*);
f32 ml_vec3f_dot_product(f32[3], f32[3]);
void ml_getScaledVec3f(f32*, f32*, f32);
void ml_vec3f_copy(f32[3], f32[3]);
s32 map_getCurrent(void);

void func_800BC690(void) {
    s32 map = map_getCurrent();
    DbgEntry* e = D_8011A760;
    f32 v[3];
    f32 nx;
    f32 ny;
    f32 nz;
    f32 f;

    do {
        if (e->map == map) break;
        e++;
    } while (e != &D_8011A7C0);
    if (e == &D_8011A7C0) return;

    if (e->unk6 != 0) {
        func_800B5680((s32)e->pos[1]);
    }

    D_801282E0.unkD = 1;
    D_801282E0.unk10 = 1;
    D_801282E0.unkE = 0;
    D_801282E0.unkF = 0;
    D_801282E0.unk12 = e->unk2;
    D_801282E0.unk11 = e->unk4;
    D_801282E0.unk0 = heap_alloc(0x5DC0);
    D_801282E0.unk4 = heap_alloc(0x5DC0);

    ml_vec3f_getNormalized(v, e->dir);
    nx = -v[0];
    ny = -v[1];
    nz = -v[2];

    D_801282E0.mtx[0][0] = 1.0f - (v[0] + v[0]) * v[0];
    D_801282E0.mtx[1][0] = v[0] * (ny + ny);
    D_801282E0.mtx[2][0] = v[0] * (nz + nz);
    D_801282E0.mtx[0][1] = v[1] * (nx + nx);
    D_801282E0.mtx[1][1] = 1.0f - (v[1] + v[1]) * v[1];
    D_801282E0.mtx[2][1] = v[1] * (nz + nz);
    D_801282E0.mtx[0][2] = v[2] * (nx + nx);
    D_801282E0.mtx[1][2] = v[2] * (ny + ny);
    D_801282E0.mtx[2][2] = 1.0f - (v[2] + v[2]) * v[2];
    D_801282E0.mtx[2][3] = 0.0f;
    D_801282E0.mtx[0][3] = D_801282E0.mtx[2][3];
    D_801282E0.mtx[1][3] = D_801282E0.mtx[2][3];

    f = ml_vec3f_dot_product(v, v);
    f = f + f;
    ml_getScaledVec3f(&D_80128324, v, f);
    D_801282E0.unk50 = 1.0f;
    guMtxF2L((void*)&D_801282F4, (void*)&D_80128338);
    ml_vec3f_copy(D_80128384, v);
    ml_vec3f_copy(D_80128378, e->pos);
}
#endif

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
