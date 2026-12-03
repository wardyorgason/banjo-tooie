#include "common.h"

void func_80800744_chkingjinjobits(Actor*, s32, s32);
s32 func_8080029C_chkingjinjobits(Actor*, s32, s32);
void func_80800354_chkingjinjobits(Actor*);
void chkingjinjobits_entrypoint_1(Actor*);
void _capod_entrypoint_3(u32);
void actor_mark_delete(Actor*);
void _glcutDll_entrypoint_6(u32, u32);

extern ActorData D_80800A80_chkingjinjobits;
ActorData* chkingjinjobits_entrypoint_0()
{
    return &D_80800A80_chkingjinjobits;
}
void func_8080000C_chkingjinjobits(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjobits/func_80800014_chkingjinjobits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjobits/func_8080029C_chkingjinjobits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjobits/func_80800354_chkingjinjobits.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjobits/func_80800744_chkingjinjobits.s")
#else
// NONMATCHING: register numbers only (t6/t7 vs t7/t8 in the 0x154C case)
void func_80800744_chkingjinjobits(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0x1536:
        _glcutDll_entrypoint_6(0x142, 0x66);
        break;
    case 0x154C:
        *(u8 *)((u8 *)arg0 + 0x65) |= 8;
        break;
    case 0x14D7:
        _capod_entrypoint_3(0);
        actor_mark_delete(arg0);
        break;
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjobits/chkingjinjobits_entrypoint_1.s")
