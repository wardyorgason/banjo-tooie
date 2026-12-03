#include "common.h"
#include "ba/playerstate.h"
#include "ba/statetimer.h"
#include "core2/1EC8070.h"

typedef struct BaInvisibleBlock {
    u8 pad0[0x10];
    f32 unk10;
    f32 unk14;
    f32 unk18;
    u8 unk1C;
    u8 pad1D[0xB];
    f32 unk28;
    u8 pad2C[0x4];
} BaInvisibleBlock; /* size 0x30 */

typedef struct BaInvisibleBase {
    u8 pad0[0x1C];
    BaInvisibleBlock blk[2];
} BaInvisibleBase;

typedef struct BaInvisibleEntry {
    u8 unk0;
    u8 pad1[3];
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    u8 unk1C;
    u8 pad1D[3];
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
} BaInvisibleEntry; /* 0x30 */

typedef struct BaInvisiblePlayerState {
    u8 pad0[0xA8];
    BaInvisibleBase* unkA8;
} BaInvisiblePlayerState;

void func_80800000_bainvisible(PlayerState* self, void* arg1, s32 arg2);
f32 func_800F214C(f32 arg0, f32 arg1);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/invisible/func_80800000_bainvisible.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/invisible/func_808001BC_bainvisible.s")

s32 func_808003AC_bainvisible(BaInvisibleEntry* arg0)
{
    f32 temp;

    temp = arg0->unk8 - arg0->unkC;
    arg0->unkC += temp * 0.25f;
    return func_800F214C(temp, 0.01f) == 0.0f;
}

s32 bainvisible_entrypoint_0() 
{
    return 0x7C;
}

void bainvisible_entrypoint_1(PlayerState* self, f32 arg1, f32 arg2)
{
    ((BaInvisibleBlock*)((BaInvisiblePlayerState*)self)->unkA8)->unk14 = arg1;
    ((BaInvisibleBlock*)((BaInvisiblePlayerState*)self)->unkA8)->unk18 = arg2;
}

f32 bainvisible_entrypoint_2(PlayerState* self, s32 arg1)
{
    return ((BaInvisibleBlock*)((BaInvisiblePlayerState*)self)->unkA8)[arg1].unk28;
}

void bainvisible_entrypoint_3(PlayerState* self)
{
    u8* p;

    p = (u8*)((BaInvisiblePlayerState*)self)->unkA8 + 0x1C;
    func_80800000_bainvisible(self, p, 1);
    p += 0x30;
    func_80800000_bainvisible(self, p, 1);
    bastatetimer_clear(self, 9);
}

void bainvisible_entrypoint_4(PlayerState* self)
{
    u8* p;

    p = (u8*)((BaInvisiblePlayerState*)self)->unkA8 + 0x1C;
    func_80800000_bainvisible(self, p, 0);
    p += 0x30;
    func_80800000_bainvisible(self, p, 0);
    bastatetimer_clear(self, 9);
}

void bainvisible_entrypoint_5(PlayerState* self, f32 arg1)
{
    u8* p;

    p = (u8*)((BaInvisiblePlayerState*)self)->unkA8 + 0x1C;
    func_80800000_bainvisible(self, p, 2);
    p += 0x30;
    func_80800000_bainvisible(self, p, 2);
    bastatetimer_set(self, 9, arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/invisible/bainvisible_entrypoint_6.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/invisible/bainvisible_entrypoint_7.s")
#else
// NONMATCHING: extra b (with the li in its delay slot) instead of a straight li; addiu+swc1 vs swc1 48(...)
void bainvisible_entrypoint_7(PlayerState* self, s32 arg1, f32 arg2, f32 arg3, f32 arg4)
{
    u8* base;
    s32 ret;

    ret = 0;
    if (arg4 != 0.0f) {
        ret = 1;
    }
    if (arg1 & 1) {
        base = (u8*)((BaInvisiblePlayerState*)self)->unkA8;
        *(u8*)(base + 0x38) = ret;
        *(f32*)(base + 0x34) = arg4;
        *(f32*)(base + 0x2C) = arg2;
        *(f32*)(base + 0x30) = arg3;
    }
    if (arg1 & 2) {
        base = (u8*)((BaInvisiblePlayerState*)self)->unkA8;
        *(u8*)(base + 0x68) = ret;
        *(f32*)(base + 0x64) = arg4;
        *(f32*)(base + 0x5C) = arg2;
        *(f32*)(base + 0x60) = arg3;
    }
}
#endif

void func_808007CC_bainvisible(PlayerState* self, void* arg1, f32 arg2, f32 arg3)
{
    func_80800000_bainvisible(self, arg1, 4);
    *(f32*)((u8*)arg1 + 0x20) = arg2;
    *(f32*)((u8*)arg1 + 0x2C) = arg3;
}

void bainvisible_entrypoint_8(PlayerState* self, s32 arg1, f32 arg2, f32 arg3)
{
    if (arg1 & 1) {
        func_808007CC_bainvisible(self, (u8*)((BaInvisiblePlayerState*)self)->unkA8 + 0x1C, arg2, arg3);
    }
    if (arg1 & 2) {
        func_808007CC_bainvisible(self, (u8*)((BaInvisiblePlayerState*)self)->unkA8 + 0x4C, arg2, arg3);
    }
}

void bainvisible_entrypoint_9(PlayerState** arg0, s32 arg1, f32* arg2)
{
    f32 sp7C[3];
    f32 sp5C[8];
    s32 i;
    s32 j;
    PlayerState* cur;
    f32 f;

    for (i = 0; i < arg1; i++) {
        func_8009BC08(arg0[i], sp7C);
        f = func_800EFC7C(sp7C, arg2);
        cur = arg0[i];
        j = i;
        while (j > 0 && sp5C[j - 1] < f) {
            arg0[j] = arg0[j - 1];
            sp5C[j] = sp5C[j - 1];
            j--;
        }
        arg0[j] = cur;
        sp5C[j] = f;
    }
}
