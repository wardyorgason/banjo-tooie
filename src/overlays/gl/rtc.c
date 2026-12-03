#include "common.h"

void glrtc_entrypoint_0(u8 *arg0, u8 *arg1);
void func_80800170_glrtc(u8 **arg0, u8 *arg1, s32 arg2);
void func_808002C8_glrtc(u16 *arg0, u16 arg1);
void func_8080031C_glrtc(u8 **arg0, u8 *arg1, s32 arg2);
void func_80800474_glrtc(u8 **arg0, u8 *arg1, s32 arg2);
void func_808005B0_glrtc();

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/rtc/glrtc_entrypoint_0.s")
#else
// NONMATCHING: register allocation/scheduling only (temp numbers, arg0[2] outer test via s6 not s2, n built in s1 via t7)
void glrtc_entrypoint_0(u8 *arg0, u8 *arg1)
{
    u8 *hdr;
    u8 *data;
    s32 w;
    s32 n;
    s32 i;
    s32 j;
    s32 idx;
    s32 off;
    s32 pad1;
    s32 pad2;

    hdr = arg0;
    data = arg0 + 3;
    w = arg0[1];
    n = w * 4;
    for (i = 0; i < arg0[2]; i++) {
        for (j = 0; j < hdr[1]; j++) {
            switch (hdr[0]) {
            case 0:
                idx = i * 4;
                off = idx * n;
                func_80800170_glrtc(&data, off * 2 + arg1 + j * 8, n);
                break;
            case 1:
                idx = i * 4;
                off = idx * n;
                func_8080031C_glrtc(&data, off * 4 + arg1 + j * 16, n);
                break;
            case 2:
                idx = i * 4;
                off = idx * n;
                func_80800474_glrtc(&data, off * 4 + arg1 + j * 16, n);
                break;
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/rtc/func_80800170_glrtc.s")
#else
// NONMATCHING: stack slots only (frame 0x50 vs 0x48) - one local too many
void func_80800170_glrtc(u8 **arg0, u8 *arg1, s32 arg2)
{
    u16 src[2];
    u32 bits;
    u16 pal[4];
    u8 *p;
    s32 stride;
    s32 i;
    s32 k;

    p = *arg0;
    bcopy(p, src, 4);
    p += 4;
    pal[0] = src[0];
    pal[1] = 1;
    pal[2] = 1;
    pal[3] = src[1];
    func_808002C8_glrtc(pal, 0xF800);
    func_808002C8_glrtc(pal, 0x7C0);
    func_808002C8_glrtc(pal, 0x3E);
    bcopy(p, &bits, 4);
    p += 4;
    stride = arg2 << 1;
    for (i = 0; i < 4; i++) {
        for (k = 0; k < 4; k++) {
            ((u16 *)arg1)[k] = pal[bits & 3];
            bits >>= 2;
        }
        arg1 = (u8 *)arg1 + stride;
    }
    *arg0 = p;
}
#endif

void func_808002C8_glrtc(u16 *arg0, u16 arg1)
{
    u16 m0;
    u16 m1;
    u16 d;

    m0 = arg0[0] & arg1;
    m1 = arg0[3] & arg1;
    d = ((m1 - m0) / 3) & arg1;
    arg0[1] |= m0 + d;
    arg0[2] |= m1 - d;
}

void func_8080031C_glrtc(u8 **arg0, u8 *arg1, s32 arg2)
{
    u16 pix[2];
    u8 hdr[4][4];
    u8 *p;
    s32 val;
    s32 i;

    p = *arg0;
    bcopy(p, pix, 4);
    p += 4;
    hdr[0][0] = (pix[0] & 0xF800) >> 8;
    hdr[1][0] = (pix[0] & 0x7C0) >> 3;
    hdr[2][0] = (pix[0] & 0x3E) << 2;
    hdr[3][0] = 0xFF;
    hdr[0][3] = (pix[1] & 0xF800) >> 8;
    hdr[1][3] = (pix[1] & 0x7C0) >> 3;
    hdr[2][3] = (pix[1] & 0x3E) << 2;
    hdr[3][3] = 0xFF;
    for (i = 0; i < 3; i++) {
        if (hdr[i][0] == hdr[i][3]) {
            val = 0;
        } else {
            bcopy(p, &val, 4);
            p += 4;
        }
        func_808005B0_glrtc(arg1, i & 0xFF, arg2, hdr[i], val);
    }
    val = 0;
    func_808005B0_glrtc(arg1, i & 0xFF, arg2, hdr[0], val);
    *arg0 = p;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/rtc/func_80800474_glrtc.s")
#else
// NONMATCHING: register allocation only (loop values in v0/v1 + a0/a1 shifts vs a0/a1 + t6..t1)
void func_80800474_glrtc(u8 **arg0, u8 *arg1, s32 arg2)
{
    u32 d[2];
    s32 val;
    u8 quad[4];
    u8 *p;
    s32 i;
    s32 pad1;
    s32 pad2;

    p = *arg0;
    ((u8 *)d)[3] = p[0];
    ((u8 *)d)[2] = p[1];
    ((u8 *)d)[1] = p[2] & 0xF;
    ((u8 *)d)[7] = p[2];
    ((u8 *)d)[6] = p[3];
    ((u8 *)d)[5] = p[4];
    p += 5;
    d[1] >>= 4;
    for (i = 0; i < 4; i++) {
        quad[0] = d[0] << 3;
        d[0] >>= 5;
        quad[3] = d[1] << 3;
        d[1] >>= 5;
        if (quad[0] == quad[3]) {
            val = 0;
        } else {
            bcopy(p, &val, 4);
            p += 4;
        }
        func_808005B0_glrtc(arg1, i & 0xFF, arg2, quad, val);
    }
    *arg0 = p;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/rtc/func_808005B0_glrtc.s")
#else
// NONMATCHING: register allocation only (idx in v0 not s2; original recomputes arg0+idx twice per row)
void func_808005B0_glrtc(arg0, arg1, arg2, arg3, arg4)
    u8 *arg0;
    u8 arg1;
    s32 arg2;
    u8 *arg3;
    u32 arg4;
{
    s32 idx;
    s32 d;
    s32 i;
    s32 j;

    idx = arg1;
    if (arg4 != 0) {
        d = (arg3[3] - arg3[0]) / 3;
        arg3[1] = arg3[0] + d;
        arg3[2] = arg3[3] - d;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            arg0[idx + j * 4] = arg3[arg4 & 3];
            arg4 >>= 2;
        }
        arg0 += arg2 * 4;
    }
}
#endif
