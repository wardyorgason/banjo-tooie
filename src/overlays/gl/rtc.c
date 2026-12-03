#include "common.h"

void glrtc_entrypoint_0(u8 *arg0, u8 *arg1);
void func_80800170_glrtc(u8 **arg0, u8 *arg1, s32 arg2);
void func_808002C8_glrtc(u16 *arg0, u16 arg1);
void func_8080031C_glrtc(u8 **arg0, u8 *arg1, s32 arg2);
void func_80800474_glrtc(u8 **arg0, u8 *arg1, s32 arg2);
void func_808005B0_glrtc(u8 *arg0, s32 arg1, s32 arg2, u8 *arg3, s32 arg4);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/rtc/glrtc_entrypoint_0.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/rtc/func_80800474_glrtc.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/rtc/func_808005B0_glrtc.s")
