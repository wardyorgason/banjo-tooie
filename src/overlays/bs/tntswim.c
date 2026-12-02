#include "bs/tntswim.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/tntswim/func_80800000_bstntswim.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/tntswim/func_808000B0_bstntswim.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/tntswim/func_80800114_bstntswim.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/tntswim/func_80800174_bstntswim.s")

void func_808001CC_bstntswim(s32 arg0) {
    func_8009BC34(arg0);
    func_800961AC(arg0, 1);
    _bstnt_entrypoint_2(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/tntswim/func_80800200_bstntswim.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/tntswim/func_808002D0_bstntswim.s")

extern s32 D_808009B0_bstntswim[];

s32 bstntswim_entrypoint_0(s32 arg0) {
    return D_808009B0_bstntswim[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/tntswim/func_8080042C_bstntswim.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/tntswim/func_8080049C_bstntswim.s")

void func_808005FC_bstntswim()
{
    func_80800174_bstntswim();
}

extern s32 D_808009C0_bstntswim[];

s32 bstntswim_entrypoint_1(s32 arg0) {
    return D_808009C0_bstntswim[arg0];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/tntswim/func_80800630_bstntswim.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/tntswim/func_808006E4_bstntswim.s")

void func_80800830_bstntswim()
{
    func_80800174_bstntswim();
}

extern s32 D_808009D0_bstntswim[];

s32 bstntswim_entrypoint_2(s32 arg0) {
    return D_808009D0_bstntswim[arg0];
}

void func_80800864_bstntswim(s32 arg0)
{
    _bsrest_entrypoint_14();
    func_80800174_bstntswim(arg0);
}

void func_8080088C_bstntswim(s32 arg0)
{
    func_80800114_bstntswim();
    _bsrest_entrypoint_16(arg0);
}

void func_808008B4_bstntswim(s32 arg0) {
    s32 sp1C;

    sp1C = 0;
    if (_bsrest_entrypoint_20(arg0)) {
        sp1C = 0x10F;
    }
    _bstnt_entrypoint_4(arg0);
    bs_setState(arg0, sp1C);
}

extern s32 D_808009E0_bstntswim[];

s32 bstntswim_entrypoint_3(s32 arg0) {
    return D_808009E0_bstntswim[arg0];
}

void func_8080090C_bstntswim(s32 arg0)
{
    func_80800114_bstntswim();
    _bsdrone_entrypoint_0(arg0);
}

void func_80800934_bstntswim(s32 arg0)
{
    _bsdrone_entrypoint_1();
    _bstnt_entrypoint_4(arg0);
}

void func_8080095C_bstntswim(s32 arg0)
{
    _bsdrone_entrypoint_2();
    func_80800174_bstntswim(arg0);
}

extern s32 D_808009F0_bstntswim[];

s32 bstntswim_entrypoint_4(s32 arg0) {
    return D_808009F0_bstntswim[arg0];
}
