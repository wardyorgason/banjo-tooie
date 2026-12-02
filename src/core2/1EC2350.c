#include "core2/1EC2350.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    s32 unk10[0x10];
} Struct1EC2350;

extern FreeList* D_8012D680;
extern s32 D_80123500[];

f32 time_getDelta(void);
void *asset_load(s32 a0);
f32 func_800F3780(f32, s32[], s32);
Struct1EC2350 *func_800E8CB0(u8 arg0);
void func_800E8CDC(u8 arg0);
void func_800E8DE4(Struct1EC2350 *arg0, f32 arg1);
void func_800E8E3C(Struct1EC2350 *arg0);

void func_800E8A60(void) {
}

void func_800E8A68(void) {
    f32 dt;
    s32 i;

    dt = time_getDelta();
    if (D_8012D680 != NULL) {
        for (i = 1; i < freelist_capacity(D_8012D680); i++) {
            if (freelist_is_element_alive(D_8012D680, i)) {
                func_800E8DE4(func_800E8CB0(i), dt);
            }
        }
    }
}

void func_800E8B04(void) {
    if (D_8012D680 != NULL) {
        freelist_free(D_8012D680);
        D_8012D680 = NULL;
    }
}

void func_800E8B3C()
{
    if(D_8012D680)
    {
       D_8012D680 = freelist_defrag(D_8012D680);
    }
}
u8 func_800E8B74(u32 arg0) {
    Struct1EC2350 *e;
    s32 idx;
    s32 pad[2];

    if (D_8012D680 == NULL) {
        D_8012D680 = freelist_new(0x50, 2);
    }
    e = freelist_next(&D_8012D680, &idx);
    if (arg0) {
        e->unk0 = *(s16 *)asset_load(arg0);
    } else {
        bzero(e, 0x50);
    }
    func_800E8CDC(idx);
    return idx;
}

void func_800E8C08(u8 arg0) {
    freelist_erase(D_8012D680, arg0);
    if (freelist_used_count(D_8012D680) == 0) {
        freelist_free(D_8012D680);
        D_8012D680 = NULL;
    }
}

s32 func_800E8C58(u8 arg0) {
    Struct1EC2350 *e;
    s32 v;

    e = func_800E8CB0(arg0);
    v = e->unkC * e->unk0;
    if (v >= e->unk0) {
        v = e->unk0 - 1;
    }
    return v;
}

Struct1EC2350 *func_800E8CB0(u8 arg0) {
    return freelist_at(D_8012D680, arg0);
}

void func_800E8CDC(u8 arg0) {
    func_800E8CB0(arg0)->unk4 = 0.0f;
    func_800E8D28(arg0, 1.0f);
    func_800E8D5C(arg0, D_80123500, 2);
}

void func_800E8D28(u8 arg0, f32 arg1) {
    func_800E8CB0(arg0)->unk8 = arg1;
}

void func_800E8D5C(u8 arg0, void *arg1, s16 arg2) {
    Struct1EC2350 *e;

    e = func_800E8CB0(arg0);
    e->unk2 = arg2;
    rare_memcpy(e->unk10, arg1, arg2 * 8);
    func_800E8E3C(e);
}

void func_800E8DB0(u8 arg0, s32 arg1) {
    func_800E8CB0(arg0)->unk0 = arg1;
}

void func_800E8DE4(Struct1EC2350 *arg0, f32 arg1) {
    f32 t;

    t = arg1 / arg0->unk8;
    arg0->unk4 += t;
    arg0->unk4 -= (s32)arg0->unk4;
    func_800E8E3C(arg0);
}

void func_800E8E3C(Struct1EC2350 *arg0) {
    arg0->unkC = func_800F3780(arg0->unk4, arg0->unk10, arg0->unk2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E8E70.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E8F68.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E8F8C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E9048.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E9054.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E9070.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E90A4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E90D8.s")

void func_800E9300(s32 arg0,s32 arg1)
{
    func_800E90D8(arg0,arg1,0x1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E9320.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E9340.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E93AC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E93CC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E9438.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E94E4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E9574.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E95AC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E96B0.s")
