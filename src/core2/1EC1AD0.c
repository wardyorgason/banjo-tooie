#include "core2/1EC1AD0.h"
#include "core2/1E80A70.h"
#include "core2/1EC8070.h"
#include "freelist.h"

extern FreeList* D_8012D600;

void func_800E8918(u8, s32, s32, s32);

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC1AD0/func_800E81E0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC1AD0/func_800E829C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC1AD0/func_800E82EC.s")

void func_800E86DC(void) {
    if (D_8012D600 != NULL) {
        freelist_free(D_8012D600);
        D_8012D600 = NULL;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC1AD0/func_800E8714.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC1AD0/func_800E87E0.s")
#else
// NONMATCHING: the u8 mask of arg0 lands in a1 after the D_8012D600 load (mine spills a0/moves a2)
void func_800E87E0(s32 arg0) {
    freelist_erase(D_8012D600, (u8)arg0);
    if (freelist_used_count(D_8012D600) == 0) {
        freelist_free(D_8012D600);
        D_8012D600 = NULL;
    }
}
#endif

void func_800E8830(u8 arg0, f32* arg1) {
    ml_vec3f_copy(freelist_at(D_8012D600, arg0), arg1);
}

void func_800E8870(u8 arg0, f32 arg1) {
    *(f32*)((u8*)freelist_at(D_8012D600, arg0) + 0xC) = arg1;
}

void func_800E88AC(u8 arg0, s32 arg1) {
    func_800E8918(arg0, func_800A89F8(), 0, arg1);
}

void func_800E88E4(u8 arg0) {
    func_800E8918(arg0, func_800A89F8(), 0, 0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC1AD0/func_800E8918.s")

void func_800E8A20(void) {
    if (D_8012D600 != NULL) {
        D_8012D600 = freelist_defrag(D_8012D600);
    }
}
