#include "common.h"

extern ActorData D_808006F0_chstatuebossbits;
ActorData* chstatuebossbits_entrypoint_0()
{
    return &D_808006F0_chstatuebossbits;
}
extern ActorData D_80800738_chstatuebossbits;
ActorData* chstatuebossbits_entrypoint_1()
{
    return &D_80800738_chstatuebossbits;
}
extern ActorData D_80800780_chstatuebossbits;
ActorData* chstatuebossbits_entrypoint_2()
{
    return &D_80800780_chstatuebossbits;
}
extern ActorData D_808007C8_chstatuebossbits;
ActorData* chstatuebossbits_entrypoint_3()
{
    return &D_808007C8_chstatuebossbits;
}
void func_80800030_chstatuebossbits(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statuebossbits/func_80800038_chstatuebossbits.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statuebossbits/func_80800224_chstatuebossbits.s")
#else
// NONMATCHING: only register/slot/order differs (arg2 spill, v1 vs v0 tail)
s32 func_80800224_chstatuebossbits(s32* arg0, s32 arg1, s32 arg2) {
    s32 ret;

    ret = 0;
    if (arg1 == 0x40) {
        func_80800270_chstatuebossbits(arg0, arg1, arg2);
        func_800FFA88((Unk80132ED0*)arg0[0]);
        ret = 1;
    }
    return ret;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statuebossbits/func_80800270_chstatuebossbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statuebossbits/func_808002CC_chstatuebossbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statuebossbits/func_80800360_chstatuebossbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statuebossbits/func_8080040C_chstatuebossbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statuebossbits/func_808004D8_chstatuebossbits.s")

extern s32 D_80800864_chstatuebossbits;
void func_800EC398(s32 arg0, f32* arg1);
void func_800BBCB8(f32* arg0, f32* arg1, f32 arg2, s32 arg3, s32* arg4);

void func_80800604_chstatuebossbits(s32 arg0, s32 arg1) {
    f32 sp[3];

    func_800EC398(arg1, sp);
    func_800BBCB8(sp, sp, 1.0f, 4, &D_80800864_chstatuebossbits);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statuebossbits/func_8080064C_chstatuebossbits.s")
