#include "core2/1EB2130.h"

extern FreeList* D_8012C020;
extern s16 D_8012C030[];

typedef struct {
    u8 unk0;
    u8 pad1[7];
} Struct_8011B961;
extern Struct_8011B961 D_8011B961[];

typedef struct {
    f32 unk0;
    u32 unk4;
} Struct_8011B964;
extern Struct_8011B964 D_8011B964[];

f32 func_800D8840(s32 arg0) {
    return D_8011B964[arg0].unk0;
}

s32 func_800D8854(s32 arg0) {
    return D_8011B961[arg0].unk0 & 1;
}

void func_800D8870(void) {
    D_8012C020 = freelist_new(0x70, 0);
}

void func_800D8898(void) {
    freelist_free(D_8012C020);
    D_8012C020 = NULL;
}

void func_800D88C0(void) {
    if (D_8012C020 != 0) {
        D_8012C020 = freelist_defrag(D_8012C020);
    }
}

typedef struct {
    u8 pad0[0x1A];
    u8 unk1A;
} Struct_800D8988;

void *func_800D8988(s16 arg0, s32 arg1);

s16 func_800D88F8(void) {
    s32 idx;
    s32 i;

    idx = 0;
    freelist_next(&D_8012C020, &idx);
    for (i = 0; i < 4; i++) {
        ((Struct_800D8988 *)func_800D8988(idx, i))->unk1A = 0;
    }
    return idx;
}

void func_800D8954(s16 arg0) {
    freelist_erase(D_8012C020, arg0);
}

void *func_800D8988(s16 arg0, s32 arg1) {
    return (u8 *)freelist_at(D_8012C020, arg0) + arg1 * 0x1C;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB2130/func_800D89C8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB2130/func_800D8B80.s")

s16 *func_800D8F40(void) {
    return D_8012C030;
}
