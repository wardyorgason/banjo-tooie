#include "common.h"
#include "core1/heap.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/twinklecolour/idtwinklecolour_entrypoint_0.s")

typedef struct
{
    /* 0x00 */ u8 pad0[0xE];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ u8 pad14[0x8];
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} IdTwinkleColour;

void idtwinklecolour_entrypoint_1(s32 arg0, s16* arg1, s32 arg2, IdTwinkleColour* arg3)
{
    if (arg3->unk1C == arg3->unk1E)
    {
        arg3->unkE = arg1[0];
        arg3->unk10 = arg1[1];
        arg3->unk12 = arg1[2];
    }
    arg3->unk1C = arg3->unk1C + 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/twinklecolour/idtwinklecolour_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/twinklecolour/func_80800574_idtwinklecolour.s")

void idtwinklecolour_entrypoint_3(void* arg0)
{
    heap_free(*(void**)((u8*)arg0 + 0x24));
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/twinklecolour/idtwinklecolour_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/twinklecolour/idtwinklecolour_entrypoint_5.s")
