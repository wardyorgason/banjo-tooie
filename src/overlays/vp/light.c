#include "common.h"

/* --- prototypes and data used by this overlay --- */
extern void* heap_alloc(s32 size);
extern void rare_memset(void* dst, u8 value, int length);
extern s32 func_800C8760(s32 arg0, s32 arg1);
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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/light/vplight_entrypoint_2.s")
#else
// NONMATCHING: frame 0xB0 vs 0xB8, stack slots shifted, register allocation only
void vplight_entrypoint_2(u8* arg0, u8* arg1) {
    f32 p[3];
    f32 coord[2];
    s32 lo[3];
    s32 hi[3];
    u8* end;
    u8* base;
    u8* rec;
    u8* rec2;
    s32 id;
    s32 flag;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 idx;
    s32 v;

    end = arg0 + *(s32*)(arg1 + 0x14) * 16;
    base = arg1 + *(s32*)(arg1 + 0x1C);
    id = func_800C8760(2, 2);
    while (id != 0) {
        flag = func_800C89D8(id);
        for (rec = arg0; rec < end; rec += 16) {
            if (rec[0] != 0 && rec[1] != 0) {
                for (n = 0; n < 0xE; n++) {
                    if (rec[n + 2] == id) {
                        if (flag != 0) {
                            rec[n + 2] = 0;
                            rec[1]--;
                        }
                        base[((rec - arg0) >> 4) * 0x14 + 3] = 1;
                        break;
                    }
                }
            }
        }
        if (flag != 0) {
            func_800C8800(id, p);
            func_800C883C(id, coord);
            func_80800134_vplight(arg1, p, coord[1], lo, hi);
            for (k = lo[2]; k < hi[2]; k++) {
                for (j = lo[1]; j < hi[1]; j++) {
                    for (i = lo[0]; i < hi[0]; i++) {
                        idx = *(u16*)(arg1 + 0xE) * k + i;
                        idx += *(u16*)(arg1 + 0xC) * j;
                        v = *(s16*)(end + idx * 2);
                        if (v >= 0) {
                            rec2 = arg0 + v * 16;
                            if (rec2[0] != 0) {
                                for (n = 0; n < 0xE; n++) {
                                    if (rec2[n + 2] == 0) {
                                        rec2[n + 2] = id;
                                        rec2[1]++;
                                        base[v * 0x14 + 3] = 1;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        id = func_800C878C(id, 2, 2);
    }
}
#endif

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
