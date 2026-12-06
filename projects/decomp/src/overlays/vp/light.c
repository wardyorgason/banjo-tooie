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
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/light/func_80800134_vplight.s")
#else
// NONMATCHING: uses s0 and a frame, registers differ; compiler folds (f-arg2)<0 to f<arg2 (same value)
void func_80800134_vplight(u8* arg0, f32* arg1, f32 arg2, s32* arg3, s32* arg4) {
    s16* q;
    s32 i;
    f32 f;
    f32 s;
    f32 d0;
    f32 d1;
    s32 a;
    s32 b;
    s32 lo;
    s32 hi;

    q = (s16*)arg0;
    i = 0;
    do {
        f = *arg1;
        arg1++;
        s = *(f32*)(arg0 + 0x18);
        d0 = f - arg2;
        d1 = f + arg2;
        a = (s32)(s * d0);
        b = (s32)(s * d1);
        if (d0 < 0.0f) {
            a--;
        }
        if (d1 < 0.0f) {
            b--;
        }
        lo = q[0];
        q++;
        hi = q[2];
        if (a < lo) {
            a = lo;
        }
        if (hi < a) {
            a = hi;
        }
        if (b < lo) {
            b = lo;
        }
        if (hi < b) {
            b = hi;
        }
        *arg3 = a - lo;
        arg3++;
        *arg4 = b - lo;
        arg4++;
        i += 2;
    } while (i != 6);
}
#endif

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
            for (k = lo[2]; k <= hi[2]; k++) {
                for (j = lo[1]; j <= hi[1]; j++) {
                    for (i = lo[0]; i <= hi[0]; i++) {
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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/light/vplight_entrypoint_3.s")
#else
// NONMATCHING: registers/frame (0xA8 vs 0xB0), pointer-walk vs indexed rec[i+2], 0x10000 const not hoisted
void vplight_entrypoint_3(u8* arg0, s32 arg1, u8* arg2, s32 arg3) {
    s32 pos[3];
    s32 scale[3];
    s32 coord[3];
    u8* end;
    u8* rec;
    u8* p;
    s32 i;
    s32 id;
    s32 dw;
    s32 dh;
    s32 dv;
    s32 d2;
    s32 amt;
    s32 t;
    s32 v;

    rec = arg0 + arg1 * 16;
    if (rec[1] == 0) {
        return;
    }
    end = arg2 + arg3 * 16;
    i = 0;
    do {
        if (rec[i + 2] != 0) {
            break;
        }
        i++;
    } while (i != 0xE);
    if (i >= 0xE) {
        return;
    }
    for (; i < 0xE; i++) {
        id = rec[i + 2];
        if (id != 0) {
            func_808004B0_vplight(id, pos);
            func_80800518_vplight(id, scale);
            func_800C8900(id, coord);
            for (p = arg2; p < end; p += 16) {
                dw = pos[0] - *(s16*)(p + 0);
                dh = pos[1] - *(s16*)(p + 2);
                dv = pos[2] - *(s16*)(p + 4);
                d2 = (u32)dw * dw + (u32)dh * dh + (u32)dv * dv;
                if (d2 < scale[1]) {
                    amt = d2;
                    if (d2 != 0) {
                        amt = (s32)(sqrtf((f32)d2) * 256.0f);
                    }
                    t = 0x10000;
                    if (scale[0] < amt) {
                        t = (0x4000 - ((s32)((u32)scale[2] * (amt - scale[0])) >> 8)) << 2;
                    }
                    v = *(u8*)(p + 0xC) + ((s32)((u32)coord[0] * t) >> 16);
                    if (v >= 0x100) {
                        v = 0xFF;
                    }
                    *(u8*)(p + 0xC) = v;
                    v = *(u8*)(p + 0xD) + ((s32)((u32)coord[1] * t) >> 16);
                    if (v >= 0x100) {
                        v = 0xFF;
                    }
                    *(u8*)(p + 0xD) = v;
                    v = *(u8*)(p + 0xE) + ((s32)((u32)coord[2] * t) >> 16);
                    if (v >= 0x100) {
                        v = 0xFF;
                    }
                    *(u8*)(p + 0xE) = v;
                }
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/light/vplight_entrypoint_4.s")
#else
// NONMATCHING: register choice, stack slots and hoisting/scheduling of constants only
void vplight_entrypoint_4(u8* arg0, s32 arg1) {
    s32 pos[3];
    s32 scale[3];
    s32 coord[3];
    u8* end;
    u8* p;
    s32 id;
    s32 r;
    s32 g;
    s32 b;
    s32 dw;
    s32 dh;
    s32 dv;
    s32 d2;
    s32 amt;
    s32 t;

    end = arg0 + arg1 * 16;
    for (p = arg0; p < end; p += 16) {
        r = *(u8*)(p + 0xC);
        g = *(u8*)(p + 0xD);
        b = *(u8*)(p + 0xE);
        id = func_800C8760(0, 4);
        if (id != 0) {
            do {
                func_808004B0_vplight(id, pos);
                func_80800518_vplight(id, scale);
                func_800C8900(id, coord);
                dw = pos[0] - *(s16*)(p + 0);
                dh = pos[1] - *(s16*)(p + 2);
                dv = pos[2] - *(s16*)(p + 4);
                d2 = (u32)dw * dw + (u32)dh * dh + (u32)dv * dv;
                if (d2 < scale[1]) {
                    amt = d2;
                    if (d2 != 0) {
                        amt = (s32)(sqrtf((f32)d2) * 256.0f);
                    }
                    t = 0x10000;
                    if (scale[0] < amt) {
                        t = (0x4000 - ((s32)((u32)scale[2] * (amt - scale[0])) >> 8)) << 2;
                    }
                    r += (s32)((u32)coord[0] * t) >> 16;
                    g += (s32)((u32)coord[1] * t) >> 16;
                    b += (s32)((u32)coord[2] * t) >> 16;
                }
                id = func_800C878C(id, 0, 4);
            } while (id != 0);
        }
        if (r >= 0x100) {
            r = 0xFF;
        }
        if (g >= 0x100) {
            g = 0xFF;
        }
        if (b >= 0x100) {
            b = 0xFF;
        }
        *(u8*)(p + 0xC) = r;
        *(u8*)(p + 0xD) = g;
        *(u8*)(p + 0xE) = b;
    }
}
#endif

