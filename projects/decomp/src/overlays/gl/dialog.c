#include "common.h"

s32 gldialog_entrypoint_0(void)
{
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/dialog/gldialog_entrypoint_1.s")
#else
// NONMATCHING: result computed in v1 with a final "move v0,v1" (original keeps it in v0)
s32 gldialog_entrypoint_1(u8 *arg0)
{
    return arg0[0] == 0xFD && arg0[1] == 0x6A;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/dialog/gldialog_entrypoint_2.s")
#else
// NONMATCHING: +0x20 kept in the addiu %lo addend (addiu 32 / sw 0,0(v0)) vs folded into the store offsets
extern u32 D_801275E0[];

void gldialog_entrypoint_2(void) {
    u32 *p = D_801275E0 + 8;

    p[0] = 0;
    p[1] = -1;
}
#endif

void gldialog_entrypoint_3(void) {
}

extern u32 D_801275E0[];
extern void *asset_load(s32);
extern void func_800D70D0(s32);
extern void func_800D71F4(s32);
extern s32 func_800D721C(s32, s32);
extern s32 func_800D70F8(s32, s32);
extern s32 func_800D6CEC(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/dialog/gldialog_entrypoint_4.s")
#else
// NONMATCHING: registers (low byte in t9/a0, base in t1/t9) and instruction scheduling; same loads, stores, offsets and calls
u8 *gldialog_entrypoint_4(s32 arg0)
{
    u8 *p;
    s32 len;

    D_801275E0[8] = (u32)asset_load(arg0);
    func_800D70D0(1);
    func_800D71F4(1);
    p = (u8 *)D_801275E0[8] + 1;
    p += gldialog_entrypoint_0() * 2;
    len = p[0] + (p[1] << 8);
    p++;
    D_801275E0[9] = arg0;
    return (u8 *)D_801275E0[8] + len;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/dialog/gldialog_entrypoint_5.s")
#else
// NONMATCHING: +0x20 kept in the addiu %lo addend (addiu 32 / sw 0,0(v0)) vs folded into the store offsets
void gldialog_entrypoint_5(s32 arg0)
{
    func_800D721C(D_801275E0[9], 0);
    func_800D70F8(D_801275E0[9], 0);
    func_800D6CEC(D_801275E0[9]);
    D_801275E0[8] = 0;
    D_801275E0[9] = -1;
}
#endif
