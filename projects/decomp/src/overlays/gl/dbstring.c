#include "common.h"
void *asset_load(s32 a0);
s32 func_800D6CEC(s32);
void func_800D70D0(s32);
s32 func_800D70F8(s32, s32);
void func_800D71F4(s32);
s32 func_800D721C(s32, s32);
s32 _gldialog_entrypoint_0(void);

s32 gldbstring_entrypoint_0(s32 arg0, s32 arg1)
{
    arg0 = (s32)asset_load(arg1);
    func_800D70D0(1);
    func_800D71F4(1);
    return arg0 + 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/dbstring/gldbstring_entrypoint_1.s")
#else
// NONMATCHING: register choice, bne/beql vs bnel+b return blocks, unrolled-by-4 loop peel counter
// uses $a0 instead of $a1 and adds `2(v1)` addressing (same element), 77 vs 72 instructions
char *gldbstring_entrypoint_1(u32 *arg0, s16 arg1)
{
    u8 *base;
    u8 *p;
    s32 count;
    s32 i;
    s32 n;

    base = (u8 *)arg0;
    n = _gldialog_entrypoint_0();
    p = base + (base[n * 2] + (base[n * 2 + 1] << 8));
    count = p[-1];
    for (i = 0; i < count; i++) {
        if (p[0] == arg1 + 0x80) {
            return (char *)(p + 2);
        }
        p += 2 + p[1];
    }
    return NULL;
}
#endif

void gldbstring_entrypoint_2(s32 arg0)
{
    func_800D721C(arg0, 0);
    func_800D70F8(arg0, 0);
    func_800D6CEC(arg0);
}
