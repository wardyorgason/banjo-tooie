#include "common.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 unkE;
    u8 unkF;
} TwinkleElem;

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    u32 unk14;
    s16 unk18;
    s16 unk1A;
    f32 unk1C;
    f32 unk20;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    u8 pad2A[2];
    TwinkleElem *unk2C;
} Twinkle;

void _idtwinkle_entrypoint_0();
void _idtwinkle_entrypoint_1(s16 *, s16 *, s32, Twinkle *);
void _idtwinkle_entrypoint_2(s32, s32, s32, s32, s32);
void _idtwinkle_entrypoint_6(s32, s32 *, s32 *);
void _glid_entrypoint_0(s32, s32, void *, Twinkle *);
void _glid_entrypoint_2(s32, s32, void *, Twinkle *);
void _glidmake_entrypoint_2(s32, s32, s16 *, s16 *);
s16 _glidmake_entrypoint_3(s32, s32);
s32 rand2_iBounded(s32, s32);
f32 rand2_fBounded(f32, f32);
f32 time_getDelta(void);
f32 sqrtf(f32);
void *heap_alloc(s32);
void heap_free(void *);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/twinkle/idtwinkle_entrypoint_0.s")

void idtwinkle_entrypoint_1(s32 arg0, s16 *arg1, s32 arg2, Twinkle *arg3)
{
    if (arg3->unk24 == arg3->unk26) {
        arg3->unkE = arg1[0];
        arg3->unk10 = arg1[1];
        arg3->unk12 = arg1[2];
    }
    arg3->unk24 = arg3->unk24 + 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/twinkle/idtwinkle_entrypoint_2.s")

void func_80800478_idtwinkle(Twinkle *arg0, s32 arg1, s32 arg2)
{
    s32 i;
    s32 r;

    r = rand2_iBounded(0, arg0->unkC);
    arg0->unk26 = r;
    arg0->unk24 = 0;
    _glid_entrypoint_2(arg1, arg2, _idtwinkle_entrypoint_1, arg0);
    r = rand2_iBounded(arg0->unk18, arg0->unk1A);
    arg0->unk28 = 0;
    arg0->unk14 = (u32)r * (u32)r;
    _glid_entrypoint_2(arg1, arg2, _idtwinkle_entrypoint_0, arg0);
    for (i = 0; i < arg0->unk28; i++) {
        arg0->unk2C[i].unk0 = 0.0f;
        arg0->unk2C[i].unkF = 10;
        arg0->unk2C[i].unkE = 0;
        arg0->unk2C[i].unk4 = rand2_fBounded(0.0f, 1.0f);
    }
}

void idtwinkle_entrypoint_3(Twinkle *arg0)
{
    heap_free(arg0->unk2C);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/twinkle/idtwinkle_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/twinkle/idtwinkle_entrypoint_5.s")

void idtwinkle_entrypoint_6(Twinkle *arg0, TwinkleElem **arg1, TwinkleElem **arg2)
{
    *arg1 = arg0->unk2C;
    *arg2 = &arg0->unk2C[arg0->unk28];
}
