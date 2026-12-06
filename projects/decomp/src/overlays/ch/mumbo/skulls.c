#include "common.h"
#include "core2/1EDCA30.h"
#include "core2/1EE27C0.h"

extern ActorData D_808000C0_chmumboskulls;
ActorData* chmumboskulls_entrypoint_0()
{
    return &D_808000C0_chmumboskulls;
}
void func_8080000C_chmumboskulls(s32 arg0)
{
    func_8010A800(arg0,1);
}

void func_8080002C_chmumboskulls(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mumbo/skulls/func_80800034_chmumboskulls.s")
#else
// NONMATCHING: unreachable tail b in the original after the else arm
void func_8080007C_chmumboskulls(Actor *this);
s32 func_80800034_chmumboskulls(Actor *this, s32 arg1, s32 arg2)
{
    if (arg1 == 0x95) {
        func_8080007C_chmumboskulls(this);
        func_8010A63C(this);
        return 1;
    }
    return 0;
}
#endif

extern u16 D_80800108_chmumboskulls[];

void func_8080007C_chmumboskulls(Actor *this)
{
    s32 idx;

    idx = this->unk74_7 - 0x32;
    func_80103140(this, D_80800108_chmumboskulls[idx], 0);
}
