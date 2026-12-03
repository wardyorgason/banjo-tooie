#include "common.h"
#include "ba/playerstate.h"

s32 ncbadolly_entrypoint_0() 
{
    return 0x2C;
}

typedef struct {
    u8 pad0[0x18];
    f32 unk18;
    f32 unk1C;
    u8 unk20;
    u8 unk21;
    u8 pad22[0x2];
    f32 unk24;
    f32 unk28;
} DollyData;

#define DOLLY(p) ((DollyData*)(p)->bee)

void func_801124D0(PlayerState*, s32);

void ncbadolly_entrypoint_1(PlayerState* arg0) {
    DOLLY(arg0)->unk21 = 1;
    func_801124D0(arg0, 1);
}

void ncbadolly_entrypoint_2(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/dolly/ncbadolly_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/dolly/ncbadolly_entrypoint_4.s")
