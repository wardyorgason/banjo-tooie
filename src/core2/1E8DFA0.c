#include "common.h"

extern s32 *D_80127F10;
extern f32 D_80127F14;
extern s16 D_80127F18;
extern s16 D_80127F1A;
extern u8 D_80127F1C;
extern u8 D_80127F1D;

void *heap_alloc(s32 size);
void *defrag(void *mem);
void heap_free(void *mem);
void func_800BC358(s32, s32, s32);
void func_800BA2C4(s32);
void *heap_realloc(void *mem, s32 size);
s32 func_800BA2E8(s32);
s32 func_800BEF00(f32[3], f32[3], f32[3], s32);
void func_800B4790(s32);
void func_800B5450(s32);
f32 time_getDelta(void);

typedef struct {
    u16 unk0;
    u8 pad2[0xAA];
    s16 unkAC;
    s16 unkAE;
} Struct_800B46B0;

typedef struct {
    u8 pad0[0x8C];
    u8 *unk8C;
    u8 *unk90;
    u8 *unk94;
} Struct_800B5548;

s32 func_800B46B0(Struct_800B46B0 *arg0, s32 arg1, f32 *arg2, f32 *arg3) {
    f32 sp2C[3];

    if (arg0->unkAC == -0x8000 && arg0->unkAE == 0x7FFF) {
        return func_800BEF00(arg2, arg3, sp2C, (arg0->unk0 & 0x100) ? 0x420021 : 0x400000);
    }
    if (arg0->unkAE != 0x7FFF && arg0->unkAE < arg3[1]) {
        arg3[1] = arg0->unkAE;
        return 1;
    }
    if (arg0->unkAC != -0x8000 && arg3[1] < arg0->unkAC) {
        arg3[1] = arg0->unkAC;
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8DFA0/func_800B4790.s")

void func_800B5028(void) {
    D_80127F10 = heap_alloc(0);
    D_80127F18 = 0;
}

void func_800B5054(void) {
    s32 i;

    for (i = 0; i < D_80127F18; i++) {
        func_800BA2C4(D_80127F10[i]);
    }
    heap_free(D_80127F10);
    D_80127F10 = NULL;
    D_80127F18 = 0;
    D_80127F1D = 0;
}

void func_800B50F0(void) {
    s32 i;
    u8 *p;

    if (D_80127F14 < time_getDelta()) {
        D_80127F14 = 0.0f;
    } else {
        D_80127F14 -= time_getDelta();
    }
    if (D_80127F10 != NULL) {
        for (i = 0; i < D_80127F18; i++) {
            p = (u8 *)D_80127F10[i];
            func_800B4790((s32)p);
            if (p[9] && p[7] == 2 && *(s32 *)(p + 0x8C) == *(s32 *)(p + 0x90)) {
                p[8] = 1;
            } else {
                p[8] = 0;
            }
        }
        for (i = 0; i < D_80127F18;) {
            if (((u8 *)D_80127F10[i])[8]) {
                func_800B5450(D_80127F10[i]);
            } else {
                i++;
            }
        }
    }
}

void func_800B525C(arg0)
s32 arg0;
{
    s32 i;

    for (i = 0; i < D_80127F18; i++) {
        func_800BC358(D_80127F10[i], arg0, 4);
    }
}

void func_800B52EC(arg0)
s32 arg0;
{
    s32 i;

    for (i = 0; i < D_80127F18; i++) {
        func_800BC358(D_80127F10[i], arg0, 0);
    }
}

void func_800B537C(s32 arg0)
{
    func_800B525C();
    func_800B52EC(arg0);
}
s32 func_800B53A4(s32 arg0) {
    D_80127F10 = heap_realloc(D_80127F10, ++D_80127F18 * sizeof(s32));
    D_80127F10[D_80127F18 - 1] = func_800BA2E8(arg0);
    ((u8 *)D_80127F10[D_80127F18 - 1])[9] = 1;
    return D_80127F10[D_80127F18 - 1];
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8DFA0/func_800B5450.s")

void func_800B5534(s32 arg0) {
    ((u8 *)arg0)[9] = 0;
}

void func_800B553C(s32 arg0) {
    ((u8 *)arg0)[9] = 1;
}

s32 func_800B5548(Struct_800B5548 *arg0) {
    s32 i;
    u8 *old;

    if (arg0 != NULL) {
        old = (u8 *)arg0;
        for (i = 0; D_80127F10[i] != (s32)arg0 && i < D_80127F18; i++);
        arg0 = defrag(arg0);
        arg0->unk8C = (u8 *)arg0 + (arg0->unk8C - old);
        arg0->unk90 = (u8 *)arg0 + (arg0->unk90 - old);
        arg0->unk94 = (u8 *)arg0 + (arg0->unk94 - old);
        if (i < D_80127F18) {
            D_80127F10[i] = (s32)arg0;
        }
    }
    return (s32)arg0;
}

void func_800B562C(void) {
    D_80127F10 = defrag(D_80127F10);
}

void func_800B5654(s32 arg0, s32 arg1) {
    if (arg1 == 2) {
        D_80127F1C = 1;
    } else {
        D_80127F1C = 0;
    }
}

void func_800B5680(s32 arg0) {
    D_80127F1D = 1;
    D_80127F1A = arg0;
}

s32 func_800B5698(s16 *arg0) {
    if (D_80127F1D) {
        *arg0 = D_80127F1A;
        return 1;
    }
    return 0;
}
