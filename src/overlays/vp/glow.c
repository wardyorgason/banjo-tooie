#include "common.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s16 unkC[1];
} VpGlowData;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ s32 unk1C;
} VpGlowActor;

extern f32 time_getDelta(void);
extern void* heap_alloc(s32 size);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/glow/vpglow_entrypoint_0.s")

void vpglow_entrypoint_1(void* arg0) 
{
    heap_free(arg0);
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/glow/vpglow_entrypoint_2.s")
#else
// NONMATCHING: loop counter/pointer in v1/v0 (original v0/v1); 0.3f from .rodata+4, not R_80800414 (entrypoint_0 floats still pragma)
void vpglow_entrypoint_2(VpGlowData* arg0, VpGlowActor* arg1)
{
    f32 dt;
    f32 f0;

    dt = time_getDelta();
    arg0->unk0 = arg0->unk0 + arg0->unk4 * dt;
    f0 = arg0->unk0;
    if (f0 >= 1.0f) {
        arg0->unk0 = 1.0f;
        arg0->unk4 = -arg0->unk4;
    } else if (f0 < 0.3f) {
        arg0->unk0 = 0.3f;
        arg0->unk4 = -arg0->unk4;
    }
    {
        s32 i;
        s16* p;
        u8* base;

        base = (u8*)arg1 + arg1->unk1C;
        p = arg0->unkC;
        for (i = 0; i < arg0->unk8; i++) {
            base[*p * 0x14 + 3] = 1;
            p++;
        }
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/glow/vpglow_entrypoint_3.s")
