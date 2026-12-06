#include "core2/1EA3AA0.h"

#define FOFF(p, off) (*(f32 *)((u8 *)(p) + (off)))

/* prototypes for this unit's functions and the symbols they call */
extern void func_800CA218(void *, f32);
extern void func_800CA2A8(void *, f32);
extern void func_800CA5F8(f32 *, f32, f32, f32);
extern void func_800CA688(void *, f32, f32, f32);
extern void func_800CA6C0(void *, f32, f32);
extern void func_800CA6F0(void *, f32);
extern void func_800CA440(void *);
extern void func_800CA934(f32 *, s16 *);
extern s32 func_800CAA24(f32 *, f32 *, f32 *);
extern s32 func_800CAB70(f32 *, s16 *, s16 *);
extern s32 func_800CACEC(f32 *, f32 *, f32);
extern s32 func_800CAD9C(f32 *, f32, f32, f32);
extern void func_800CAF34(f32 *);
extern void func_800F274C(MtxF *);
extern void func_800D9624(f32[4], f32[4]);
extern void func_800D965C(f32[4], f32[4]);
extern void func_80019224(f32 *, f32 *);
extern void func_80019480(f32 *, f32, f32, f32);
extern f32 func_800139F8(f32);

void func_800CA1B0(void *arg0)
{
    ml_vec3f_assign_value(&FOFF(arg0, 0xF8), -1.0f, 0.0f, 0.0f);
    func_800EF934(&FOFF(arg0, 0xF8), &FOFF(arg0, 0xF8), FOFF(arg0, 0xE8) * (FOFF(arg0, 0xE4) * 0.5f));
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CA218.s")
#else
// NONMATCHING: spilled pointer at sp+0x18 instead of sp+0x1C (frame and all else identical)
void func_800CA218(void *arg0, f32 arg1)
{
    f32 *ptr;

    ptr = (f32 *)((u8 *)arg0 + 0x104);
    ml_vec3f_assign_value(ptr, 0.0f, 1.0f, 0.0f);
    func_800EF8BC(ptr, ptr, arg1);
    ptr = (f32 *)((u8 *)arg0 + 0xF8);
    ml_vec3f_assign_value(ptr, -1.0f, 0.0f, 0.0f);
    func_800EF934(ptr, ptr, FOFF(arg0, 0xE8) * arg1);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CA2A8.s")
#else
// NONMATCHING: frame 0x20 not 0x18, cos() runs before the sin stores; everything else identical
void func_800CA2A8(void *arg0, f32 arg1)
{
    f32 s;
    f32 c;

    FOFF(arg0, 0x110) = 0.0f;
    s = ml_sin2f(arg1);
    c = ml_cos2f();
    FOFF(arg0, 0x120) = s;
    FOFF(arg0, 0x114) = -s;
    FOFF(arg0, 0x124) = -c;
    FOFF(arg0, 0x118) = -c;
    FOFF(arg0, 0x11C) = s * FOFF(arg0, 0xE8);
    ml_vec3f_normalizeMagnitude((f32 *)((u8 *)arg0 + 0x11C));
}
#endif

void func_800CA314(void* arg0, void* arg1)
{
    aligned4_memcpy(arg0, arg1, 0x168);
}

extern void func_800CA440(void *);

s32 func_800CA334(void)
{
    void *sp1C;

    sp1C = heap_alloc(0x168);
    func_800CA440(sp1C);
    return (s32)sp1C;
}

void func_800CA364(void* arg0) 
{
    heap_free(arg0);
}

void* func_800CA384(void* arg0) 
{
    return defrag(arg0);
}

void func_800CA3A4(void *arg0, f32 arg1)
{
    f32 sp24[3];

    func_800EF4E4(sp24, FOFF(arg0, 0x18), FOFF(arg0, 0x1C), 0.0f, 0.0f, arg1);
    ml_vec3f_add((f32 *)arg0, sp24);
}

void func_800CA3F4(f32 *arg0, f32 *arg1, f32 arg2)
{
    f32 sp1C[3];

    ml_getdiff_vec3f(sp1C, arg0, arg1);
    ml_vec3f_set_length(sp1C, arg2);
    ml_vec3f_add(arg1, sp1C);
}

void func_800CA440(void *arg0)
{
    f32 v;

    func_800CA5F8(arg0, 0.0f, 0.0f, 0.0f);
    func_800CA688(arg0, 0.0f, 0.0f, 0.0f);
    func_800CA6C0(arg0, 1.0f, 10000.0f);
    func_800CA6F0(arg0, 1.0f);
    FOFF(arg0, 0xE4) = 40.0f;
    v = FOFF(arg0, 0xE4) * 0.5f;
    FOFF(arg0, 0xF4) = 1.0f / func_800139F8(v);
    FOFF(arg0, 0xE8) = 1.3333334f;
    func_800CA218(arg0, v);
    func_800CA2A8(arg0, v);
    func_800CAF34(arg0);
}

extern void func_800CA2A8(void *, f32);
extern void func_800CA218(void *, f32);

void func_800CA510(void *arg0, f32 arg1)
{
    FOFF(arg0, 0xE8) = arg1;
    func_800CA1B0(arg0);
    func_800CA2A8(arg0, FOFF(arg0, 0xE4) * 0.5f);
}

extern f32 func_800139F8(f32);

void func_800CA558(void *arg0, f32 arg1)
{
    f32 v;

    v = arg1 * 0.5f;
    FOFF(arg0, 0xE4) = arg1;
    FOFF(arg0, 0xF4) = 1.0f / func_800139F8(v);
    func_800CA218(arg0, v);
    func_800CA2A8(arg0, v);
}

//dupe
void func_800CA5B8(f32* dst, f32* src)
{
    ml_vec3f_copy(dst,src);
}

//dupe
void func_800CA5D8(f32* dst, s32* src)
{
    ml_vec3i_to_vec3f(dst,src);
}

void func_800CA5F8(f32 *arg0, f32 arg1, f32 arg2, f32 arg3)
{
    ml_vec3f_assign_value(arg0, arg1, arg2, arg3);
}

void func_800CA628(f32 *arg0, s32 *arg1, s32 *arg2)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        arg0[i] = ((f32 *)arg1)[i];
        arg0[i + 6] = ((f32 *)arg2)[i];
    }
}

void func_800CA668(void *arg0, f32 *arg1) {
    ml_vec3f_copy(&FOFF(arg0, 0x18), arg1);
}

void func_800CA688(void *arg0, f32 arg1, f32 arg2, f32 arg3)
{
    ml_vec3f_assign_value((f32 *)((u8 *)arg0 + 0x18), arg1, arg2, arg3);
}

void func_800CA6C0(void *arg0, f32 arg1, f32 arg2) {
    FOFF(arg0, 0xEC) = arg1;
    FOFF(arg0, 0xF0) = arg2;
}

void func_800CA6D4(void *arg0, f32 *arg1, f32 *arg2) {
    *arg1 = FOFF(arg0, 0xEC);
    *arg2 = FOFF(arg0, 0xF0);
}

f32 func_800CA6E8(f32 *arg0) {
    return arg0[0x164 / 4];
}

void func_800CA6F0(void *arg0, f32 arg1) {
    FOFF(arg0, 0x164) = arg1;
}

f32 func_800CA6FC(void *arg0) {
    return FOFF(arg0, 0xE8);
}

f32 func_800CA704(f32 *arg0, f32 *arg1, f32 *arg2)
{
    ml_getdiff_vec3f(arg2, arg1, arg0);
    return ml_vec3f_dot_product(arg0 + 3, arg2);
}

void func_800CA740(f32 *arg0, f32 *arg1) {
    ml_vec3f_copy(arg1, arg0 + 3);
}

f32 func_800CA768(f32 *arg0, f32 *arg1)
{
    return ml_vec3f_distance(arg1, arg0);
}

f32 func_800CA794(void *arg0) {
    return FOFF(arg0, 0xE4);
}

f32 func_800CA79C(void *arg0) {
    return FOFF(arg0, 0xF4);
}

void *func_800CA7A4(void *arg0) {
    return (u8 *)arg0 + 0x64;
}

MtxF *func_800CA7AC(s32 arg0) {
    return (MtxF *)(arg0 + 0xA4);
}

f32 func_800CA7B4(void *arg0) {
    return FOFF(arg0, 0xEC);
}

void func_800CA7BC(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    *arg1 = FOFF(arg0, 0xE4);
    *arg2 = FOFF(arg0, 0xE8);
    *arg3 = FOFF(arg0, 0xEC);
    *arg4 = FOFF(arg0, 0xF0);
}

f32 func_800CA7E4(s32 arg0, f32 *arg1)
{
    ml_vec3f_copy(arg1, (f32 *)arg0);
}

void func_800CA810(void *arg0, s32 arg1)
{
    f32 *src;
    s32 *dst;

    src = (f32 *)arg0;
    dst = (s32 *)arg1;
    dst[0] = (s32)((f32)(s32)(src[0] * 500.0f) / 500.0f);
    dst[1] = (s32)((f32)(s32)(src[1] * 500.0f) / 500.0f);
    dst[2] = (s32)((f32)(s32)(src[2] * 500.0f) / 500.0f);
}

void func_800CA8B4(f32 *arg0, f32 *arg1, f32 *arg2)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        arg1[i] = arg0[i];
        arg2[i] = arg0[i + 6];
    }
}

void func_800CA8F4(f32 *arg0, f32 *arg1, f32 *arg2)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        arg1[i] = arg0[i];
        arg2[i] = arg0[i + 3];
    }
}

void func_800CA934(f32 *arg0, s16 *arg1)
{
    arg1[0] = (s16)((f32)(s32)(arg0[0] * 500.0f) / 500.0f);
    arg1[1] = (s16)((f32)(s32)(arg0[1] * 500.0f) / 500.0f);
    arg1[2] = (s16)((f32)(s32)(arg0[2] * 500.0f) / 500.0f);
}

void func_800CA9D8(f32 *arg0, s32 *arg1)
{
    ml_vec3f_copy((f32 *)arg1, arg0 + 6);
}

void func_800CAA00(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = FOFF(arg0, 0x18);
    *arg2 = FOFF(arg0, 0x1C);
    *arg3 = FOFF(arg0, 0x20);
}

f32 func_800CAA1C(s32 arg0) {
    return FOFF(arg0, 0x1C);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CAA24.s")
#else
// NONMATCHING: zero constant spills to the frame ($f20) and other float temp registers; same operations
s32 func_800CAA24(f32 *arg0, f32 *arg1, f32 *arg2)
{
    f32 *p;
    f32 x;
    f32 y;
    f32 z;
    s32 i;

    p = arg0;
    i = 0;
    do {
        x = p[9];
        y = p[10];
        z = p[11];
        if (p[12] + (x * (x >= 0.0f ? arg1[0] : arg2[0]) + y * (y >= 0.0f ? arg1[1] : arg2[1]) + z * (z >= 0.0f ? arg1[2] : arg2[2])) >= 0.0f) {
            return 0;
        }
        x = p[13];
        y = p[14];
        z = p[15];
        if (p[16] + (x * (x >= 0.0f ? arg1[0] : arg2[0]) + y * (y >= 0.0f ? arg1[1] : arg2[1]) + z * (z >= 0.0f ? arg1[2] : arg2[2])) >= 0.0f) {
            return 0;
        }
        i += 0x20;
        p += 8;
    } while (i != 0x40);
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CAB70.s")
#else
// NONMATCHING: plane pointer in $v0 and 0.0f in $f14 instead of $a3/$f18; same operations
s32 func_800CAB70(f32 *arg0, s16 *arg1, s16 *arg2)
{
    f32 *p;
    f32 x;
    f32 y;
    f32 z;
    s32 i;

    p = arg0;
    i = 0;
    do {
        x = p[9];
        y = p[10];
        z = p[11];
        if (p[12] + (x * (f32)(x >= 0.0f ? arg1[0] : arg2[0]) + y * (f32)(y >= 0.0f ? arg1[1] : arg2[1]) + z * (f32)(z >= 0.0f ? arg1[2] : arg2[2])) >= 0.0f) {
            return 0;
        }
        x = p[13];
        y = p[14];
        z = p[15];
        if (p[16] + (x * (f32)(x >= 0.0f ? arg1[0] : arg2[0]) + y * (f32)(y >= 0.0f ? arg1[1] : arg2[1]) + z * (f32)(z >= 0.0f ? arg1[2] : arg2[2])) >= 0.0f) {
            return 0;
        }
        i += 0x20;
        p += 8;
    } while (i != 0x40);
    return 1;
}
#endif

s32 func_800CACEC(f32 *arg0, f32 *arg1, f32 arg2)
{
    f32 sp3C[3];
    f32 *p;
    s32 i;

    sp3C[0] = arg1[0] - arg0[0];
    sp3C[1] = arg1[1] - arg0[1];
    sp3C[2] = arg1[2] - arg0[2];
    i = 0;
    p = arg0 + 9;
    do {
        if (arg2 <= ml_vec3f_dot_product(sp3C, p)) {
            return 0;
        }
        i += 0x10;
        p += 4;
    } while (i != 0x40);
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CAD9C.s")
#else
// NONMATCHING: result accumulates in $v1 with a trailing move v0,v1 (original uses $v0)
s32 func_800CAD9C(f32 *arg0, f32 arg1, f32 arg2, f32 arg3)
{
    s32 ret;

    ret = 0;
    if (arg0[9] * arg1 + arg0[10] * arg2 + arg0[11] * arg3 + arg0[12] <= 0.0f) {
        if (arg0[13] * arg1 + arg0[14] * arg2 + arg0[15] * arg3 + arg0[16] <= 0.0f) {
            if (arg0[17] * arg1 + arg0[18] * arg2 + arg0[19] * arg3 + arg0[20] <= 0.0f) {
                if (arg0[21] * arg1 + arg0[22] * arg2 + arg0[23] * arg3 + arg0[24] <= 0.0f) {
                    ret = 1;
                }
            }
        }
    }
    return ret;
}
#endif

s32 func_800CAEA4(void *arg0, f32 arg1, f32 arg2, f32 arg3)
{
    return FOFF(arg0, 0x44) * arg1 + FOFF(arg0, 0x48) * arg2 + FOFF(arg0, 0x4C) * arg3 + FOFF(arg0, 0x50) <= 0.0f;
}

f32 func_800CAF00(f32 *arg0, f32 arg1)
{
    return ml_normalizeAngle_f(arg0[7] + arg1 + 90.0f);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CAF34.s")
#else
// NONMATCHING: frame 0x60 not 0x50 and the temp arrays sit 0x10 higher (compiler
// spills the arg0+9 pointer to the frame instead of reusing sp+0x2C); same calls and stores

void func_800CAF34(f32 *arg0)
{
    f32 *p2C;
    f32 *p28;
    f32 *p24;
    f32 *p20;
    f32 sp30[4];
    f32 sp40[4];

    func_800D93A0(sp40, arg0 + 6);
    p2C = arg0 + 25;
    func_800D965C(sp40, arg0 + 25);
    func_800D9624(sp30, sp40);
    func_800D965C(sp30, arg0 + 41);
    mlMtxSet((MtxF *)p2C);
    p2C = arg0 + 3;
    ml_vec3f_assign_value(p2C, 0.0f, 0.0f, -1.0f);
    func_80019224(p2C, p2C);
    p2C = arg0 + 9;
    func_80019224(p2C, arg0 + 62);
    p28 = arg0 + 13;
    func_80019480(p28, -arg0[62], arg0[63], arg0[64]);
    p24 = arg0 + 17;
    func_80019224(p24, arg0 + 65);
    p20 = arg0 + 21;
    func_80019480(p20, arg0[65], -arg0[66], arg0[67]);
    arg0[12] = -ml_vec3f_dot_product(arg0, p2C);
    arg0[16] = -ml_vec3f_dot_product(arg0, p28);
    arg0[20] = -ml_vec3f_dot_product(arg0, p24);
    arg0[24] = -ml_vec3f_dot_product(arg0, p20);
    func_80019480(arg0 + 74, -arg0[71], -arg0[72], arg0[73]);
    func_80019224(arg0 + 77, arg0 + 71);
    func_80019224(arg0 + 80, arg0 + 68);
    func_80019480(arg0 + 83, -arg0[71], arg0[72], arg0[73]);
    func_80019480(arg0 + 86, arg0[71], -arg0[72], arg0[73]);
}
#endif

void func_800CB0E8(void *arg0, f32 *arg1, s32 arg2)
{
    ml_vec3f_copy(arg1, (f32 *)((u8 *)arg0 + 0x128 + arg2 * 12));
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CB124.s")
#else
// NONMATCHING: frame 0x40 vs 0x38 (compiler CSEs 2*near*far into a stack spill; original recomputes (near+near)*far and multiplies by a loaded 2.0), registers f16/f18 vs f14/f16, loop counter steps by 4 to 16 instead of 1 to 4
u16 func_800CB124(s32 arg0, MtxF *arg1)
{
    f32 near;
    f32 far;
    f32 diff;
    f32 scale;
    f32 sum;
    f32 *m;
    s32 i;
    u32 r;

    near = FOFF((u8 *)arg0, 0xEC);
    far = FOFF((u8 *)arg0, 0xF0);
    if (near < 1.0f) {
        near = 1.0f;
    }
    if (far < near + 100.0f) {
        far = near + 100.0f;
    }
    diff = near - far;
    scale = ((2.0f * near * far) / diff) * 0.5f;
    if (scale > 32767.0f || scale < -32767.0f) {
        if (scale > 32767.0f) {
            scale = 32767.0f;
        } else {
            scale = -32767.0f;
        }
        scale = scale / 0.5f;
        near = (-scale * far) / (2.0f * far - scale);
        diff = near - far;
    }
    func_800F274C(arg1);
    m = (f32 *)arg1;
    sum = near + far;
    m[0] = FOFF((u8 *)arg0, 0xF4) / FOFF((u8 *)arg0, 0xE8);
    m[11] = -1.0f;
    m[5] = FOFF((u8 *)arg0, 0xF4);
    m[10] = sum / diff;
    m[15] = 0.0f;
    m[14] = ((near + near) * far) / diff;
    for (i = 0; i < 16; i++) {
        m[i] *= 0.5f;
    }
    if (sum <= 2.0f) {
        return 0xFFFF;
    }
    r = (u16)(u32)(131072.0f / sum);
    if (r == 0) {
        r = 1;
    }
    return r;
}
#endif
