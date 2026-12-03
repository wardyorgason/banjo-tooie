#include "common.h"
#include "ba/playerstate.h"
#include "ba/statetimer.h"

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

typedef struct BaInvisiblePlayerState {
    u8 pad0[0xA8];
    BaInvisibleBlock* unkA8;
} BaInvisiblePlayerState;

void func_80800000_bainvisible(PlayerState* self, void* arg1, s32 arg2);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/invisible/func_80800000_bainvisible.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/invisible/func_808001BC_bainvisible.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/invisible/func_808003AC_bainvisible.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/invisible/bainvisible_entrypoint_7.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/invisible/bainvisible_entrypoint_9.s")
