#include "core2/1EA6B20.h"

extern f32 D_8012B010;

void func_800BD708(s32 *lo, s32 *hi, f32 *p0, f32 *p1, f32 radius);
s32 *func_800BDAD4(s32 *pos);
s32 *func_800BDC44(void);
s32 func_800EA628(s32 cell, s32 a1, s32 a2, s32 a3, s32 a4);
s32 func_800EAA2C(s32 cell, s32 a1, s32 a2, f32 f, s32 a3, s32 a4, s32 a5);
s32 func_800EADFC(s32 cell, s32 a1, f32 f, s32 a2, s32 a3);

void func_800CD230(f32 arg0)
{
    D_8012B010 = arg0;
}

s32 func_800CD23C(f32 *arg0, f32 *arg1, s32 arg2, s32 arg3)
{
    s32 pos[3];
    s32 lo[3];
    s32 hi[3];
    s32 hit;
    s32 ret;

    ret = 0;
    func_800BD708(lo, hi, arg0, arg1, D_8012B010);
    lo[1]--;
    for (pos[2] = lo[2]; pos[2] <= hi[2]; pos[2]++) {
        for (pos[1] = lo[1]; pos[1] <= hi[1]; pos[1]++) {
            for (pos[0] = lo[0]; pos[0] <= hi[0]; pos[0]++) {
                hit = func_800EA628((s32)func_800BDAD4(pos), (s32)arg0, (s32)arg1, arg2, arg3);
                if (hit != 0) {
                    ret = hit;
                }
            }
        }
    }
    hit = func_800EA628((s32)func_800BDC44(), (s32)arg0, (s32)arg1, arg2, arg3);
    if (hit != 0) {
        ret = hit;
    }
    return ret;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA6B20/func_800CD3A8.s")
#else
// NONMATCHING: frame 0x88 vs 0x80, stack slots 8 bytes off, s0/s1/s2 rotated
s32 func_800CD3A8(f32 *arg0, f32 *arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    s32 pos[3];
    s32 lo[3];
    s32 hi[3];
    s32 hit;
    s32 ret;

    ret = 0;
    func_800BD708(lo, hi, arg0, arg1, arg2 + D_8012B010);
    lo[1]--;
    for (pos[2] = lo[2]; pos[2] <= hi[2]; pos[2]++) {
        for (pos[1] = lo[1]; pos[1] <= hi[1]; pos[1]++) {
            for (pos[0] = lo[0]; pos[0] <= hi[0]; pos[0]++) {
                hit = func_800EAA2C((s32)func_800BDAD4(pos), (s32)arg0, (s32)arg1, arg2, arg3, arg4, arg5);
                if (hit != 0) {
                    ret = hit;
                }
            }
        }
    }
    hit = func_800EAA2C((s32)func_800BDC44(), (s32)arg0, (s32)arg1, arg2, arg3, arg4, arg5);
    if (hit != 0) {
        ret = hit;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA6B20/func_800CD544.s")
#else
// NONMATCHING: frame 0x78 vs 0x70, all stack slots 8 bytes off
s32 func_800CD544(f32 *arg0, f32 arg1, s32 arg2, s32 arg3)
{
    s32 pos[3];
    s32 lo[3];
    s32 hi[3];
    s32 hit;
    s32 ret;

    ret = 0;
    func_800BD708(lo, hi, arg0, arg0, arg1 + D_8012B010);
    lo[1]--;
    for (pos[0] = lo[0]; pos[0] <= hi[0]; pos[0]++) {
        for (pos[1] = lo[1]; pos[1] <= hi[1]; pos[1]++) {
            for (pos[2] = lo[2]; pos[2] <= hi[2]; pos[2]++) {
                hit = func_800EADFC((s32)func_800BDAD4(pos), (s32)arg0, arg1, arg2, arg3);
                if (hit != 0) {
                    ret = hit;
                }
            }
        }
    }
    hit = func_800EADFC((s32)func_800BDC44(), (s32)arg0, arg1, arg2, arg3);
    if (hit != 0) {
        ret = hit;
    }
    return ret;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA6B20/func_800CD6B4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA6B20/func_800CD820.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA6B20/func_800CDBA8.s")

extern u8 D_8012AF70[];

Unk80132ED0 *func_800CDFA8(s32 arg0, s32 *arg1)
{
    Unk80132ED0 **tab;

    tab = (Unk80132ED0 **)D_8012AF70;
    *arg1 = D_8012AF70[arg0 + 0x80];
    return tab[arg0];
}
