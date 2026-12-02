#include "common.h"

extern s32 *D_80127F10;
extern s16 D_80127F18;
extern s16 D_80127F1A;
extern u8 D_80127F1C;
extern u8 D_80127F1D;

void *heap_alloc(s32 size);
void *defrag(void *mem);
void heap_free(void *mem);
void func_800BC358(s32, s32, s32);
void func_800BA2C4(s32);

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8DFA0/func_800B46B0.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8DFA0/func_800B50F0.s")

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
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8DFA0/func_800B53A4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8DFA0/func_800B5450.s")

void func_800B5534(s32 arg0) {
    ((u8 *)arg0)[9] = 0;
}

void func_800B553C(s32 arg0) {
    ((u8 *)arg0)[9] = 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8DFA0/func_800B5548.s")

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
