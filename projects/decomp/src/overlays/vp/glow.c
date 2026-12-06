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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/glow/vpglow_entrypoint_0.s")
#else
// NONMATCHING: instruction order (end/start computation after the divide) and 0.01f in .rodata, not R_80800410_vpglow
void* vpglow_entrypoint_0(u8* arg0, u8* arg1)
{
    VpGlowData* ret;
    u8* start;
    u8* end;
    u8* p;

    ret = heap_alloc(*(s32*)(arg0 + 0x14) * 2 + 0xC);
    ret->unk8 = 0;
    ret->unk0 = 0.5f;
    start = arg1 + 0x14;
    end = arg1 + *(s32*)(arg0 + 0x14) * 4 + 0x14;
    ret->unk4 = ((f32)(*(s32*)arg1 % 100) + 1.0f) * 0.01f;
    for (p = start; p < end; p += 4) {
        if (*(u16*)(p + 2) != 0) {
            ret->unkC[ret->unk8] = (p - start) >> 2;
            ret->unk8 = ret->unk8 + 1;
        }
    }
    return ret;
}
#endif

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

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
} VpGlowColor;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/glow/vpglow_entrypoint_3.s")
#else
// NONMATCHING: only instruction order (ctc1 $t4 scheduled after sltu instead of before)
void vpglow_entrypoint_3(f32* arg0, u8* arg1, VpGlowColor* arg2, s32 arg3)
{
    VpGlowColor* end;
    f32 scale;

    end = arg2 + arg3;
    scale = arg0[0];
    while (arg2 < end) {
        arg2->unkC = arg2->unkC * scale;
        arg2->unkD = arg2->unkD * scale;
        arg2->unkE = arg2->unkE * scale;
        arg2++;
    }
}
#endif
