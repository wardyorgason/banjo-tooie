#include "common.h"

/* --- prototypes and data used by this overlay --- */
extern void* heap_alloc(s32 size);
extern void rare_memset(void* dst, u8 value, int length);
extern void func_800C8760(s32 arg0, s32 arg1);
extern s32 func_800C878C(s32 arg0, s32 arg1, s32 arg2);
extern void func_800C8800(s32 arg0, f32* arg1);
extern void func_800C883C(s32 arg0, f32* arg1);
extern void func_800C8898(s32 arg0, f32* arg1);
extern void func_800C8900(s32 arg0, s32* arg1);
extern u8 func_800C89D8(s32 arg0);
extern f32 sqrtf(f32);

u8* vplight_entrypoint_0(u8* arg0, u8* arg1);
void func_80800134_vplight(u8* arg0, f32* arg1, f32 arg2, s32* arg3, s32* arg4);
void vplight_entrypoint_2(u8* arg0, u8* arg1);
void func_808004B0_vplight(s32 arg0, s32* arg1);
void func_80800518_vplight(s32 arg0, s32* arg1);
void vplight_entrypoint_3(u8* arg0, s32 arg1, u8* arg2, s32 arg3);
void vplight_entrypoint_4(u8* arg0, s32 arg1);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/light/vplight_entrypoint_0.s")
#else
// NONMATCHING: register choice ($t8/$t7 swapped) and one commutative addu operand order
u8* vplight_entrypoint_0(u8* arg0, u8* arg1) {
    u8* alloc;
    u8* verts;
    u8* p;
    u8* end;
    u8* info;
    u8* src;
    u8* srcEnd;
    u8* base;
    u8* start;
    s32 size;
    s32 idx;

    size = *(s32*)(arg0 + 0x14) * 16 + *(u16*)(arg0 + 0x10) * 2;
    alloc = heap_alloc(size);
    rare_memset(alloc, 0, size);
    verts = alloc + *(s32*)(arg0 + 0x14) * 16;
    end = verts + *(u16*)(arg0 + 0x10) * 2;
    for (p = verts; p < end; p += 2) {
        *(s16*)p = -1;
    }
    base = *(s32*)(arg0 + 0x1C) + arg0;
    info = alloc;
    start = arg1 + 0x14;
    srcEnd = *(s32*)(arg0 + 0x14) * 4 + arg1 + 0x14;
    for (src = start; src < srcEnd; src += 4) {
        if (*(u16*)(src + 2) != 0) {
            info[0] = 1;
            info[1] = 0;
            idx = (src - start) >> 2;
            *(s16*)(verts + *(s32*)(idx * 0x14 + base + 0x10) * 2) = idx;
        }
        info += 16;
    }
    return alloc;
}
#endif

void vplight_entrypoint_1(void* arg0) 
{
    heap_free(arg0);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/light/func_80800134_vplight.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/light/vplight_entrypoint_2.s")

void func_808004B0_vplight(s32 arg0, s32* arg1) {
    f32 sp1C[3];

    func_800C8800(arg0, sp1C);
    arg1[0] = sp1C[0];
    arg1[1] = sp1C[1];
    arg1[2] = sp1C[2];
}

void func_80800518_vplight(s32 arg0, s32* arg1) {
    f32 sp1C[3];

    func_800C8898(arg0, sp1C);
    arg1[0] = sp1C[0] * 256.0f;
    arg1[1] = sp1C[1] * sp1C[1];
    arg1[2] = sp1C[2] * 16384.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/light/vplight_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/light/vplight_entrypoint_4.s")
