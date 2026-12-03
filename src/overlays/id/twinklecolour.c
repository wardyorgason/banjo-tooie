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

typedef struct
{
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ u32 unk14;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ void* unk24;
} IdTwinkleColour2;

void _idtwinklecolour_entrypoint_0();
void _idtwinklecolour_entrypoint_1();
void _glid_entrypoint_2(s32, s32, void*, void*);
s32 rand2_iBounded(s32, s32);

void func_80800574_idtwinklecolour(IdTwinkleColour2* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 r;

    r = rand2_iBounded(0, arg0->unkC);
    arg0->unk1E = r;
    arg0->unk1C = 0;
    arg0->unk20 = arg3;
    _glid_entrypoint_2(arg1, arg2, _idtwinklecolour_entrypoint_1, arg0);
    r = rand2_iBounded(arg0->unk18, arg0->unk1A);
    arg0->unk14 = (u32)r * (u32)r;
    _glid_entrypoint_2(arg1, arg2, _idtwinklecolour_entrypoint_0, arg0);
}

void idtwinklecolour_entrypoint_3(void* arg0)
{
    heap_free(*(void**)((u8*)arg0 + 0x24));
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/twinklecolour/idtwinklecolour_entrypoint_4.s")

typedef struct
{
    /* 0x00 */ f32 unk0;
    /* 0x04 */ u8 pad4[0x7];
    /* 0x0B */ s8 unkB;
    /* 0x0C */ u8 padC[0x1];
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 padE[0x6];
} IdTwinkleColourElem;

void _idtwinklecolour_entrypoint_2();
void _glid_entrypoint_0(s32, s32, void*, void*);
s32 func_800E3DC0(s16*, s16*);
f32 time_getDelta(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/twinklecolour/idtwinklecolour_entrypoint_5.s")
#else
// NONMATCHING: float registers only (f4/f6/f8/f10 rotated in the brightness add)
void idtwinklecolour_entrypoint_5(IdTwinkleColour2* arg0, s32 arg1, s32 arg2)
{
    f32 delta;
    s32 i;

    delta = time_getDelta();
    if (func_800E3DC0((s16*)arg0, (s16*)((u8*)arg0 + 6)))
    {
        for (i = 0; i < arg0->unk22; i++)
        {
            ((IdTwinkleColourElem*)arg0->unk24)[i].unk0 =
                ((IdTwinkleColourElem*)arg0->unk24)[i].unk0 + (f32)((IdTwinkleColourElem*)arg0->unk24)[i].unkB * delta;
            if (1.0f <= ((IdTwinkleColourElem*)arg0->unk24)[i].unk0)
            {
                ((IdTwinkleColourElem*)arg0->unk24)[i].unk0 = 1.0f;
                ((IdTwinkleColourElem*)arg0->unk24)[i].unkB = -((IdTwinkleColourElem*)arg0->unk24)[i].unkB;
            }
            else if (((IdTwinkleColourElem*)arg0->unk24)[i].unk0 < 0.0f)
            {
                ((IdTwinkleColourElem*)arg0->unk24)[i].unk0 = 0.0f;
                ((IdTwinkleColourElem*)arg0->unk24)[i].unkD = 1;
            }
        }
        _glid_entrypoint_0(arg1, arg2, _idtwinklecolour_entrypoint_2, arg0);
        for (i = 0; i < arg0->unk22; i++)
        {
            if (((IdTwinkleColourElem*)arg0->unk24)[i].unkD != 0)
            {
                func_80800574_idtwinklecolour(arg0, arg1, arg2, i);
            }
        }
    }
}
#endif
