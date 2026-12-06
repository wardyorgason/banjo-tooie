#include "common.h"
#include "core2/1ECBB80.h"

void func_80800000_dbshift(f32* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4)
{
    f32 sp24;
    f32 sp1C[2];

    sp24 = func_800F2290(arg1, arg3);
    func_800F2388(sp1C, arg2, arg0);
    arg4[0] = func_800F2290(sp1C, arg3) / sp24;
    arg4[1] = func_800F2290(sp1C, arg1) / sp24;
}

s32 dbshift_entrypoint_0(void* arg0)
{
    return *(s32*)arg0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/db/shift/dbshift_entrypoint_1.s")
#else
// NONMATCHING: frame 120 vs 112 (sp18 at +96 vs +88), addu/mul operand order, lwc1 order and f-register numbers
u8 *func_800B2190(s32);

void dbshift_entrypoint_1(s32 *arg0, s32 arg1, s32 arg2, f32 *arg3)
{
    u8 *p;
    u8 *vtx;
    u8 *e;
    s32 i;
    f32 sp18[2];

    if (arg2 < 0) {
        return;
    }
    p = (u8 *)arg0 + 4;
    if (arg2 >= *arg0) {
        return;
    }
    for (i = 0; i < arg2; i++) {
        p += *(s16 *)(p + 0x1A) * 8;
        p += 0x1C;
    }
    vtx = func_800B2190(arg1) + *(s16 *)(p + 0x18) * 0x10;
    e = p + 0x1C;
    for (i = 0; i < *(s16 *)(p + 0x1A); i++) {
        func_80800000_dbshift((f32 *)e, (f32 *)p, arg3, (f32 *)(p + 8), sp18);
        e += 8;
        *(s16 *)(vtx + 8) = (s16)((*(f32 *)(p + 0x10) * -sp18[0] - 0.5f) * 64.0f);
        *(s16 *)(vtx + 10) = (s16)((*(f32 *)(p + 0x14) * sp18[1] - 0.5f) * 64.0f);
        vtx += 0x10;
    }
}
#endif
