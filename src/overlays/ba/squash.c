#include "ba/squash.h"
#include "ba/physics.h"
#include "core2/1EB2840.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 pad3;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
} BaSquash;

typedef struct {
    u8 pad0[0x11C];
    /* 0x11C */ BaSquash* unk11C;
} BaSquashPlayerState;

#define SQUASH(self) (((BaSquashPlayerState *)(self))->unk11C)

f32 R_80800630_basquash = 1.7f;

s32 basquash_entrypoint_0() 
{
    return 0xC;
}

void func_80800008_basquash(PlayerState* self, s32 arg1)
{
    switch (arg1) {
    case 1:
        SQUASH(self)->unk4 = 0.0f;
        SQUASH(self)->unk8 = 0;
        func_8009ADF0(self, 0xA, 0);
        break;
    case 2:
        SQUASH(self)->unk0 = 0;
        SQUASH(self)->unk4 = 5.0f;
        SQUASH(self)->unk8 = 1.0f;
        func_8009ADF0(self, 0xA, 1);
        break;
    case 3:
        SQUASH(self)->unk4 = 1.7f;
        break;
    }
    SQUASH(self)->unk1 = arg1;
}

void basquash_entrypoint_1(s32 arg0) {}

void basquash_entrypoint_2(PlayerState* self)
{
    SQUASH(self)->unk2 = 0;
    SQUASH(self)->unk1 = 0;
    func_80800008_basquash(self, 1);
}

void basquash_entrypoint_3(PlayerState* self, s32 arg1)
{
    SQUASH(self)->unk2 = arg1;
    func_80800008_basquash(self, 2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/squash/func_80800140_basquash.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/squash/func_80800260_basquash.s")

void basquash_entrypoint_4(PlayerState* self)
{
    f32* sq;

    timer_reachedZero(&SQUASH(self)->unk4);
    switch (SQUASH(self)->unk1) {
    case 1:
        break;
    case 2:
        func_80800260_basquash(self);
        if (SQUASH(self)->unk4 == 0.0f) {
            func_80800008_basquash(self, 3);
        }
        break;
    case 3:
        func_80800140_basquash(self);
        func_80800260_basquash(self);
        if (SQUASH(self)->unk4 == 0.0f) {
            func_80800008_basquash(self, 1);
        }
        break;
    }
}
