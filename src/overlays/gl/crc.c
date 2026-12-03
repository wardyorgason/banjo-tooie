#include "common.h"

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/crc/func_80800000_glcrc.s")
#else
// NONMATCHING: scheduling only (original does s1 += 7/3 after the call, just before the loop branch)
s32 func_801168AC(u32 *);

void func_80800000_glcrc(u8 *arg0, u8 *arg1, u32 *arg2)
{
    u8 *p;
    u32 s1;
    s64 sum;
    u32 s3;
    u32 s4;

    s1 = 0;
    sum = 0x8F809F473108B3C1;
    s3 = 0;
    s4 = 0;
    for (p = arg0; p < arg1; p++) {
        sum += (s32)((u32)*p << (s1 & 0xF));
        s1 += 7;
        s3 ^= func_801168AC((u32 *)&sum);
    }
    for (p = arg1 - 1; p >= arg0; p--) {
        sum += (s32)((u32)*p << (s1 & 0xF));
        s1 += 3;
        s4 ^= func_801168AC((u32 *)&sum);
    }
    arg2[0] = s3;
    arg2[1] = s4;
}
#endif

s32 glcrc_entrypoint_0(u8 *, s32);
s32 glcrc_entrypoint_1(u8 *, s32);

s32 glcrc_entrypoint_0(u8 *arg0, s32 arg1)
{
    u32 *p;

    p = (u32 *)(arg0 + arg1 - 8);
    func_80800000_glcrc(arg0, (u8 *)p, p);
    return *p;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/crc/glcrc_entrypoint_1.s")
#else
// NONMATCHING: load scheduling only (original loads p[0] before sp28[1] and lw ra earlier)
s32 glcrc_entrypoint_1(u8 *arg0, s32 arg1)
{
    u32 sp28[2];
    u32 *p;
    s32 ret;

    p = (u32 *)(arg0 + arg1 - 8);
    func_80800000_glcrc(arg0, (u8 *)p, sp28);
    if (p[0] != sp28[0] || p[1] != sp28[1]) {
        ret = 0x6E382;
    } else {
        ret = 0;
    }
    return ret;
}
#endif
